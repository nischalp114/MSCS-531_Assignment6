# Assignment 6 – Exploring Thread-Level Parallelism (TLP) in Shared-Memory Multiprocessors Using gem5

This repository contains code and synthetic results for exploring thread-level parallelism (TLP)
on a shared-memory multiprocessor using gem5 and a multi-threaded DAXPY kernel.

## Layout

- `code/`
  - `daxpy_mt.c` – multi-threaded DAXPY kernel using pthreads.
  - `run_daxpy.py` – example gem5 SE configuration script using MinorCPU and multiple cores.
  - `MinorDefaultFUPool_modified.py` – illustrative snippet of FloatSimdFU design points.
- `results/`
  - `tlp_floatSimd_synthetic_stats.csv` – synthetic stats for different (opLat, issueLat) designs and thread counts.
  - `speedup_vs_threads.png` – synthetic parallel speedup graph.
  - `ipc_vs_threads.png` – synthetic IPC graph.
- `screenshots/`
  - `build_gem5.png` – example build output for gem5.
  - `run_daxpy.png` – example simulation run for multi-threaded DAXPY.
  - `stats_view.png` – example stats view from `m5out/stats.txt`.

## Notes

The configuration and data are designed to be illustrative and match a typical workflow for
MinorCPU, FloatSimd functional unit exploration, and TLP analysis.
