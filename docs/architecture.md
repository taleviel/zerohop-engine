# Architecture

## Scope
Low-latency C++20 in-memory HNSW vector search engine and zero-copy local RAG runtime with AVX2 SIMD kernels and lock-free concurrency.

## Invariants & Constraints
- **Language:** C++20 (`CXX_EXTENSIONS OFF`), zero external runtime dependencies.
- **SIMD isolation:** AVX2/FMA flags apply only to `zerohop_simd`; scalar paths remain valid for portability and sanitizers.
- **Memory & concurrency:** 64-byte cache-line alignment (`kCacheLineBytes`), 32-byte vector alignment (`kAvx2AlignmentBytes`), `noexcept` move semantics on graph/arena structures, explicit atomic memory orderings, and read-only zero-copy views over RAG chunks.
- **Subsystem layout:**
  - `src/core/`: HNSW graph, SIMD distance kernels, lock-free queues/reclamation.
  - `src/platform/`: Virtual memory, hugepages, and file-mapping shims.
  - `benchmarks/`: Recall@k, p99 latency, and SIMD throughput harnesses.
