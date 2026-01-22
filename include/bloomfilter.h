#ifndef BLOOMFILTER_H
#define BLOOMFILTER_H

#include <vector>
#include <string>
#include <cmath>

class BloomFilter {
public:
    BloomFilter(size_t size, int num_hashes);
    void add(const std::string& key);
    bool possibly_contains(const std::string& key) const;

private:
    std::vector<bool> bits;
    int num_hashes;
    size_t hash(const std::string& key, int seed) const;
};

#endif
