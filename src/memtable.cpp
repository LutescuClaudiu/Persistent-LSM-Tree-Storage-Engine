#include "memtable.h"

void MemTable::put(const std::string& key, const std::string& value) {
    if (auto it = table.find(key); it != table.end()) {
        byte_size -= it->first.size() + it->second.size();
    }
    table[key] = value;
    byte_size += key.size() + value.size();
}

void MemTable::remove(const std::string& key) {
    put(key, ""); 
}

std::optional<std::string> MemTable::get(const std::string& key) const {
    auto it = table.find(key);
    if (it != table.end()) {
        return it->second;
    }
    return std::nullopt;
}

size_t MemTable::size() const {
    return byte_size;
}

void MemTable::clear() {
    table.clear();
    byte_size = 0;
}

const std::map<std::string, std::string>& MemTable::get_data() const {
    return table;
}
