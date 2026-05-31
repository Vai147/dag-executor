# Real-Time DAG Executor

A C++20 library that runs a directed acyclic graph of processing nodes in
dependency order with bounded latency. Nodes exchange data over **lock-free
channels** (in-process now, POSIX shared-memory rings for cross-process edges
later). Ships with structured logging, live per-node stats, benchmarks, and a
sanitizer-backed CI matrix.

> Status: **Phase 0 complete** (scaffold). See [`plan.md`](plan.md) for the
> full roadmap and [`CLAUDE.md`](CLAUDE.md) for build rules.

## Architecture

```
Graph (nodes + edges, validated acyclic)
   │
   ▼
Scheduler  ── topological order, ready-set
   │
   ▼
Executor   ── thread pool, runs ready nodes
   │
   ▼
Channels   ── lock-free queues between nodes (intra-proc)
   │            + shm ring for inter-proc edges
   ▼
Observability ── structured JSON log + per-node stats + CLI
```

## Quick start

Requirements: CMake ≥ 3.20, Ninja, a C++20 compiler (gcc or clang).

```bash
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

### Sanitizer builds

```bash
cmake --preset asan && cmake --build --preset asan && ctest --preset asan
cmake --preset tsan && cmake --build --preset tsan && ctest --preset tsan
```

### Docker

```bash
docker build -f docker/Dockerfile -t dag-dev .
docker run --rm -v "$PWD":/workspace dag-dev
```

## Layout

| Path | Contents |
|------|----------|
| `include/dag/` | Public headers |
| `src/` | Library implementation |
| `tests/` | GoogleTest unit tests |
| `bench/` | Google Benchmark (phase 7) |
| `examples/` | Demo DAGs (sensor-fusion) |
| `tools/` | `dag_top` live-stats CLI (phase 6) |


## License

MIT (see `LICENSE`).
