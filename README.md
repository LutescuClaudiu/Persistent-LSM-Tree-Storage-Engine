# Persistent LSM-Tree Storage Engine

A lightweight, high-performance persistent key-value storage engine implemented in C++. This project demonstrates core database engineering concepts by building a storage engine from scratch, similar to LevelDB or RocksDB.

## Key Features

- **LSM-Tree Architecture**: Efficiently handles write-heavy workloads using a Log-Structured Merge-tree.
- **Write-Ahead Log (WAL)**: Ensures data durability and crash recovery by logging operations before applying them to the memory structure.
- **SSTables (Sorted String Tables)**: Persistent binary on-disk storage with efficient indexing for fast lookups.
- **Bloom Filters**: Probabilistic data structure used to minimize expensive disk I/O by checking key existence before reading from disk.
- **Compaction**: Background-ready process that merges multiple SSTables to reclaim space and optimize read performance.
- **Thread Safety**: Protected shared resources using `std::mutex` for concurrent access.
- **Binary I/O**: Manual serialization and deserialization of data structures for direct disk persistence.

## Technical Concepts

### LSM Tree
The engine uses a MemTable (in-memory) to buffer writes. When the MemTable reaches a certain size threshold, it is flushed to disk as an immutable SSTable. Reads check the MemTable first, then search through SSTables from newest to oldest.

### Write-Ahead Log (WAL)
Every `put` and `remove` operation is first appended to a Write-Ahead Log. In the event of a crash, the engine replays the WAL upon restart to restore the MemTable to its state before the crash.

### SSTable & Indexing
SSTables store key-value pairs in sorted order. Each SSTable contains a footer index that maps keys to their byte offsets within the file, allowing for `O(log N)` lookups within a single file.

### Bloom Filter
To avoid scanning every SSTable for a key that doesn't exist, each SSTable is associated with a Bloom Filter. This significantly reduces the number of disk seeks for non-existent keys.

### Compaction
As more SSTables are created, read performance can degrade. The compaction process merges multiple SSTables into a single one, removing duplicate keys and tombstoned (deleted) entries.

## Project Structure

- `include/`: Header files defining the engine's interface and components.
- `src/`: Implementation of the LSM-Tree, WAL, SSTable, MemTable, and Bloom Filter.
- `main.cpp`: Integration tests demonstrating basic functionality, persistence, recovery, and compaction.

## Getting Started

### Prerequisites
- C++20 compliant compiler (e.g., GCC 10+, Clang 10+, or MSVC 2019+)
- CMake 3.10 or higher

### Building
```powershell
mkdir build
cd build
cmake ..
cmake --build .
```

### Running Tests
The project includes a set of integration tests in `main.cpp`. After building, run the executable:
```powershell
./untitled  # or the name of the generated executable
```
