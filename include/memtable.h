#ifndef MEMTABLE_H
#define MEMTABLE_H

#include <map>
#include <string>
#include <optional>

class MemTable {
public:
    void put(const std::string& key, const std::string& value);
    void remove(const std::string& key);
    std::optional<std::string> get(const std::string& key) const;
    size_t size() const;
    void clear();
    const std::map<std::string, std::string>& get_data() const;

private:
    std::map<std::string, std::string> table;
    size_t byte_size = 0;
};

#endif
