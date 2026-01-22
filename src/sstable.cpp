#include "sstable.h"
#include <fstream>
#include <algorithm>
#include <cstdint>

std::string SSTable::write(const std::map<std::string, std::string>& data, const std::string& filename) {
    std::ofstream out(filename, std::ios::binary);
    std::vector<IndexEntry> index;

    for (const auto& [key, value] : data) {
        uint64_t offset = out.tellp();
        index.push_back({key, offset});

        uint32_t key_len = key.size();
        uint32_t val_len = value.size();
        out.write(reinterpret_cast<const char*>(&key_len), sizeof(key_len));
        out.write(key.data(), key_len);
        out.write(reinterpret_cast<const char*>(&val_len), sizeof(val_len));
        out.write(value.data(), val_len);
    }

    uint64_t index_offset = out.tellp();
    uint32_t index_size = index.size();
    for (const auto& entry : index) {
        uint32_t key_len = entry.key.size();
        out.write(reinterpret_cast<const char*>(&key_len), sizeof(key_len));
        out.write(entry.key.data(), key_len);
        out.write(reinterpret_cast<const char*>(&entry.offset), sizeof(entry.offset));
    }
    out.write(reinterpret_cast<const char*>(&index_offset), sizeof(index_offset));
    out.write(reinterpret_cast<const char*>(&index_size), sizeof(index_size));

    return filename;
}

SSTable::SSTable(const std::string& filename) : filename(filename) {
    load_index();
}

void SSTable::load_index() {
    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open()) return;

    in.seekg(-12, std::ios::end);
    uint64_t index_offset;
    uint32_t index_size;
    in.read(reinterpret_cast<char*>(&index_offset), sizeof(index_offset));
    in.read(reinterpret_cast<char*>(&index_size), sizeof(index_size));

    in.seekg(index_offset);
    for (uint32_t i = 0; i < index_size; ++i) {
        uint32_t key_len;
        in.read(reinterpret_cast<char*>(&key_len), sizeof(key_len));
        std::string key(key_len, '\0');
        in.read(&key[0], key_len);
        uint64_t offset;
        in.read(reinterpret_cast<char*>(&offset), sizeof(offset));
        index.push_back({key, offset});
    }
}

std::optional<std::string> SSTable::get(const std::string& key) {
    auto it = std::lower_bound(index.begin(), index.end(), key, [](const IndexEntry& entry, const std::string& k) {
        return entry.key < k;
    });

    if (it != index.end() && it->key == key) {
        std::ifstream in(filename, std::ios::binary);
        in.seekg(it->offset);
        uint32_t k_len, v_len;
        in.read(reinterpret_cast<char*>(&k_len), sizeof(k_len));
        in.seekg(k_len, std::ios::cur);
        in.read(reinterpret_cast<char*>(&v_len), sizeof(v_len));
        std::string value(v_len, '\0');
        in.read(&value[0], v_len);
        return value;
    }
    return std::nullopt;
}

std::map<std::string, std::string> SSTable::read_all() {
    std::map<std::string, std::string> data;
    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open()) return data;

    for (const auto& entry : index) {
        in.seekg(entry.offset);
        uint32_t k_len, v_len;
        in.read(reinterpret_cast<char*>(&k_len), sizeof(k_len));
        in.seekg(k_len, std::ios::cur);
        in.read(reinterpret_cast<char*>(&v_len), sizeof(v_len));
        std::string value(v_len, '\0');
        in.read(&value[0], v_len);
        data[entry.key] = value;
    }
    return data;
}
