#ifndef SSTABLE_H
#define SSTABLE_H

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <cstdint>

struct IndexEntry {
    std::string key;
    uint64_t offset;
};

class SSTable {
public:
    static std::string write(const std::map<std::string, std::string>& data, const std::string& filename);
    explicit SSTable(const std::string& filename);
    std::optional<std::string> get(const std::string& key);
    std::map<std::string, std::string> read_all();

private:
    std::string filename;
    std::vector<IndexEntry> index;
    void load_index();
};

#endif
