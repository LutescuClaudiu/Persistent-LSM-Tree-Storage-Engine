#ifndef WAL_H
#define WAL_H

#include <string>
#include <fstream>
#include <vector>
#include <cstdint>

enum class OpType : uint8_t {
    PUT = 1,
    DELETE = 2
};

struct LogEntry {
    OpType type;
    std::string key;
    std::string value;
};

class WAL {
public:
    explicit WAL(const std::string& filename);
    ~WAL();

    void append(OpType type, const std::string& key, const std::string& value = "");
    std::vector<LogEntry> recover();
    void clear();

private:
    std::ofstream log_file;
    std::string filename;
};

#endif
