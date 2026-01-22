#include "wal.h"
#include <iostream>
#include <cstdint>
#include <filesystem>

WAL::WAL(const std::string& filename) : filename(filename) {
    std::string dir = filename.substr(0, filename.find_last_of("\\/"));
    if (!dir.empty() && dir != filename && !std::filesystem::exists(dir)) {
        std::filesystem::create_directories(dir);
    }
    log_file.open(filename, std::ios::binary | std::ios::app);
}

WAL::~WAL() {
    if (log_file.is_open()) {
        log_file.close();
    }
}

void WAL::append(OpType type, const std::string& key, const std::string& value) {
    if (!log_file.is_open()) return;

    uint8_t op = static_cast<uint8_t>(type);
    uint32_t key_len = key.size();
    uint32_t val_len = value.size();

    log_file.write(reinterpret_cast<const char*>(&op), sizeof(op));
    log_file.write(reinterpret_cast<const char*>(&key_len), sizeof(key_len));
    log_file.write(key.data(), key_len);
    log_file.write(reinterpret_cast<const char*>(&val_len), sizeof(val_len));
    log_file.write(value.data(), val_len);
    log_file.flush();
}

std::vector<LogEntry> WAL::recover() {
    std::vector<LogEntry> entries;
    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open()) return entries;

    while (in.peek() != EOF) {
        LogEntry entry;
        uint8_t op;
        uint32_t key_len, val_len;

        if (!in.read(reinterpret_cast<char*>(&op), sizeof(op))) break;
        entry.type = static_cast<OpType>(op);

        if (!in.read(reinterpret_cast<char*>(&key_len), sizeof(key_len))) break;
        entry.key.resize(key_len);
        if (!in.read(&entry.key[0], key_len)) break;

        if (!in.read(reinterpret_cast<char*>(&val_len), sizeof(val_len))) break;
        entry.value.resize(val_len);
        if (!in.read(&entry.value[0], val_len)) break;

        entries.push_back(entry);
    }
    return entries;
}

void WAL::clear() {
    if (log_file.is_open()) log_file.close();
    log_file.open(filename, std::ios::binary | std::ios::trunc);
}
