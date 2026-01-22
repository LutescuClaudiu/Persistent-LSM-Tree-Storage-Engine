#include <iostream>
#include <cassert>
#include "lsmtree.h"
#include <filesystem>

void test_basic_put_get() {
    LSMTree db("test_db", 100);
    db.put("key1", "value1");
    db.put("key2", "value2");

    auto val1 = db.get("key1");
    assert(val1.has_value() && val1.value() == "value1");

    auto val2 = db.get("key2");
    assert(val2.has_value() && val2.value() == "value2");
    
    auto val3 = db.get("key3");
    assert(!val3.has_value());
    std::cout << "test_basic_put_get passed" << std::endl;
}

void test_persistence() {
    std::filesystem::remove_all("test_db_persist");
    {
        LSMTree db("test_db_persist", 100);
        db.put("persist1", "val1");
    } 
    
    {
        LSMTree db("test_db_persist", 100);
        auto val = db.get("persist1");
        assert(val.has_value() && val.value() == "val1");
    }
    std::cout << "test_persistence passed" << std::endl;
}

void test_recovery() {
    std::filesystem::remove_all("test_db_recovery");
    {
        LSMTree db("test_db_recovery", 10000); 
        db.put("rec1", "val1");
        db.put("rec2", "val2");
    }
    
    {
        LSMTree db("test_db_recovery", 10000);
        auto val1 = db.get("rec1");
        assert(val1.has_value() && val1.value() == "val1");
        auto val2 = db.get("rec2");
        assert(val2.has_value() && val2.value() == "val2");
    }
    std::cout << "test_recovery passed" << std::endl;
}

void test_compaction() {
    std::filesystem::remove_all("test_db_compact");
    LSMTree db("test_db_compact", 10); 
    db.put("k1", "v1");
    db.put("k2", "v2"); 
    db.put("k3", "v3"); 
    db.put("k4", "v4"); 
    
    db.compact();
    
    assert(db.get("k1") == "v1");
    assert(db.get("k4") == "v4");
    std::cout << "test_compaction passed" << std::endl;
}

int main() {
    try {
        test_basic_put_get();
        test_persistence();
        test_recovery();
        test_compaction();
        std::cout << "All tests passed!" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
