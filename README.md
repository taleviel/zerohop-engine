# zerohop-engine

Low-latency C++20 in-memory HNSW vector search engine & zero-copy local RAG runtime with AVX2 SIMD kernels and lock-free concurrency.

## Build & Test

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DZEROHOP_ENABLE_AVX2=ON
cmake --build build
ctest --test-dir build --output-on-failure
```
