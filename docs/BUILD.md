# im gonna build this by executing different phases.

### phase 1: in-memory representation

you need an abstraction that allows you to store different data types contiguously while maintaining a single "Table" interface.

  - start by building a generic Column class. Under the hood, this should wrap tightly packed arrays (like ```std::vector``` initially, migrating to custom-aligned memory allocations later for SIMD compatibility).
  
  - since a table has columns of different types (```int```, ```string```, ```float```), you'll need type erasure. You can use an interface ```IColumn``` with templated derived classes ```Column<T>```, or leverage ```std::variant``` if your type system is closed and known at compile-time.
  
  - variable-length strings are the enemy of contiguous storage. Implement a dictionary encoding mechanism or an offset array: one contiguous buffer of raw string bytes, and a separate uint32_t array of offsets pointing to where each string starts.

#### phase 2: MemTable

columnar formats are terrible for high-throughput inserts. if you insert one row, you have to write to N different locations in memory (one for each column).

  - build an in-memory "MemTable". This can be a fast, concurrent data structure (like a SkipList or a B-Tree) that accepts incoming writes in a standard row format.

  - to handle high ingestion rates, utilize lock-free structures and std::atomic where possible to manage thread access to the MemTable without heavy mutex contention.

### more phase will come..
