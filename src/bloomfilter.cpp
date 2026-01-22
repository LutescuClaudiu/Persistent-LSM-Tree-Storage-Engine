#include "bloomfilter.h"
#include <functional>

BloomFilter::BloomFilter(size_t size, int num_hashes) : bits(size, false), num_hashes(num_hashes) {}

void BloomFilter::add(const std::string& key) {
    for (int i = 0; i < num_hashes; ++i) {
        bits[hash(key, i) % bits.size()] = true;
    }
}

bool BloomFilter::possibly_contains(const std::string& key) const {
    for (int i = 0; i < num_hashes; ++i) {
        if (!bits[hash(key, i) % bits.size()]) {
            return false;
        }
    }
    return true;
}

size_t BloomFilter::hash(const std::string& key, int seed) const {
    std::hash<std::string> hasher;
    return hasher(key + std::to_string(seed));
}
