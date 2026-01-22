#ifndef LSMTREE_H
#define LSMTREE_H

#include "memtable.h"
#include "wal.h"
#include "sstable.h"
#include "bloomfilter.h"
#include <string>
#include <vector>
#include <memory>
#include <mutex>

class LSMTree {
public:
    LSMTree(const std::string& dir, size_t memtable_threshold = 4096);
    ~LSMTree() = default;
    void put(const std::string& key, const std::string& value);
    void remove(const std::string& key);
    std::optional<std::string> get(const std::string& key);
    void compact();

private:
    std::string data_dir;
    size_t memtable_threshold;
    MemTable memtable;
    WAL wal;
    std::vector<std::unique_ptr<SSTable>> sstables;
    std::vector<std::unique_ptr<BloomFilter>> bloom_filters;
    std::mutex mtx;

    void flush_memtable();
    void load_sstables();
    void recover_wal();
};

#endif
