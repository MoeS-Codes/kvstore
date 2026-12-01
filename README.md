# kvstore (working name)

A crash-safe key-value database written from scratch in C++23. It speaks the Redis protocol,
so `redis-cli` and `redis-benchmark` work with it.

## Build and test

```bash
cmake --preset dev               # configure (first time, or after changing CMakeLists.txt)
cmake --build --preset dev       # build
ctest --preset dev               # run the tests
./build/dev/kvstore              # run the server
```

| Preset    | Use it for                                                   |
|-----------|--------------------------------------------------------------|
| `dev`     | Everyday work: Debug + AddressSanitizer + UBSan              |
| `debug`   | Stepping through code in gdb/lldb (sanitizers off)           |
| `tsan`    | Concurrency work: ThreadSanitizer finds data races           |
| `release` | Benchmarks: optimised, with debug info for profiling         |

## Plan

- [ ] Weeks 1–2: RESP parser, in-memory store, TCP server (`redis-cli` connects)
- [ ] Week 3: write-ahead log, crash recovery, crash-test harness
- [ ] Weeks 4–5: skip-list memtable, SSTables, sparse index, Bloom filters
- [ ] Week 6: compaction
- [ ] Week 7: concurrency, `redis-benchmark`
- [ ] Week 8: design doc
