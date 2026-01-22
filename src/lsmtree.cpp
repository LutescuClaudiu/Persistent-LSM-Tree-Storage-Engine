#include "lsmtree.h"
#include <filesystem>
#include <iostream>
#include <algorithm>
#include <cstdint>
#include <ctime>
#include <fstream>

namespace fs = std::filesystem;

LSMTree::LSMTree(const std::string& dir, size_t memtable_threshold)
    : data_dir(dir), memtable_threshold(memtable_threshold), wal(dir + "/wal.log") {
    load_sstables();
    recover_wal();
}

void LSMTree::put(const std::string& key, const std::string& value) {
    std::lock_guard<std::mutex> lock(mtx);
    wal.append(OpType::PUT, key, value);
    memtable.put(key, value);
    if (memtable.size() >= memtable_threshold) {
        flush_memtable();
    }
}

void LSMTree::remove(const std::string& key) {
    std::lock_guard<std::mutex> lock(mtx);
    wal.append(OpType::DELETE, key);
    memtable.remove(key);
    if (memtable.size() >= memtable_threshold) {
        flush_memtable();
    }
}

std::optional<std::string> LSMTree::get(const std::string& key) {
    std::lock_guard<std::mutex> lock(mtx);
    auto val = memtable.get(key);
    if (val) {
        return (val->empty()) ? std::nullopt : val;
    }

    for (int i = sstables.size() - 1; i >= 0; --i) {
        if (bloom_filters[i]->possibly_contains(key)) {
            auto sst_val = sstables[i]->get(key);
            if (sst_val) {
                return (sst_val->empty()) ? std::nullopt : sst_val;
            }
        }
    }
    return std::nullopt;
}

void LSMTree::flush_memtable() {
    if (memtable.size() == 0) return;

    std::string filename = data_dir + "/sst_" + std::to_string(std::time(nullptr)) + "_" + std::to_string(sstables.size()) + ".dat";
    SSTable::write(memtable.get_data(), filename);
    
    auto sst = std::make_unique<SSTable>(filename);
    auto bf = std::make_unique<BloomFilter>(1000, 3);
    for (const auto& [k, v] : memtable.get_data()) {
        bf->add(k);
    }

    sstables.push_back(std::move(sst));
    bloom_filters.push_back(std::move(bf));

    memtable.clear();
    wal.clear();
    
    // Debug
    // std::cout << "Flushed to " << filename << std::endl;
}

void LSMTree::load_sstables() {
    std::vector<std::string> files;
    for (const auto& entry : fs::directory_iterator(data_dir)) {
        if (entry.path().extension() == ".dat") {
            files.push_back(entry.path().string());
        }
    }
    std::sort(files.begin(), files.end());

    for (const auto& f : files) {
        auto sst = std::make_unique<SSTable>(f);
        auto bf = std::make_unique<BloomFilter>(1000, 3);
        
        std::ifstream in(f, std::ios::binary);
        uint64_t index_offset;
        uint32_t index_size;
        in.seekg(-12, std::ios::end);
        in.read(reinterpret_cast<char*>(&index_offset), sizeof(index_offset));
        in.read(reinterpret_cast<char*>(&index_size), sizeof(index_size));
        in.seekg(index_offset);
        for(uint32_t i=0; i<index_size; ++i) {
            uint32_t k_len;
            in.read(reinterpret_cast<char*>(&k_len), sizeof(k_len));
            std::string key(k_len, '\0');
            in.read(&key[0], k_len);
            in.seekg(8, std::ios::cur);
            bf->add(key);
        }

        sstables.push_back(std::move(sst));
        bloom_filters.push_back(std::move(bf));
    }
}

void LSMTree::recover_wal() {
    auto entries = wal.recover();
    for (const auto& entry : entries) {
        if (entry.type == OpType::PUT) {
            memtable.put(entry.key, entry.value);
        } else {
            memtable.remove(entry.key);
        }
    }
    if (memtable.size() >= memtable_threshold) {
        flush_memtable();
    }
}

void LSMTree::compact() {
    std::lock_guard<std::mutex> lock(mtx);
    if (sstables.size() < 2) return;

    std::map<std::string, std::string> merged_data;
    for (auto& sst : sstables) {
        auto data = sst->read_all();
        for (auto const& [k, v] : data) {
            merged_data[k] = v;
        }
    }

    std::string new_filename = data_dir + "/compacted_" + std::to_string(std::time(nullptr)) + ".dat";
    SSTable::write(merged_data, new_filename);

    for (const auto& entry : fs::directory_iterator(data_dir)) {
        if (entry.path().extension() == ".dat" && entry.path().string() != new_filename) {
            fs::remove(entry.path());
        }
    }

    sstables.clear();
    bloom_filters.clear();
    load_sstables();
}
