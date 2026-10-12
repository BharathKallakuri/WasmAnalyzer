# WASI preview1 samples for NotDec

Small C programs that call WASI (`wasi_snapshot_preview1`) functions directly, with no libc.
Each one imports only the functions it actually calls.

| Program | WASI calls | What it exercises |
|---|---|---|
| 01_hello | fd_write | struct (iovec) on the stack passed to an import |
| 02_args | args_sizes_get, args_get | global buffers, `char**` array |
| 03_environ | environ_sizes_get, environ_get | same, for the environment |
| 04_clock | clock_time_get, clock_res_get | struct of u64 filled by imports |
| 05_random | random_get | struct with an array member, loop |
| 06_preopen | fd_prestat_get, fd_prestat_dir_name | out-struct with a padding gap |
| 07_file_write | path_open, fd_write, fd_close | 64-bit args mixed with 32-bit args |
| 08_file_rw | + fd_seek, fd_read | struct written, read back, compared |
| 09_fdstat | fd_fdstat_get, fd_filestat_get | 24-byte and 64-byte out-structs |
| 10_dir_ops | path_create_directory, path_unlink_file, path_remove_directory | several path calls |
| 11_readdir | fd_readdir | variable-length records parsed from a buffer |
| 13_struct_shared | fd_write | one struct, fields used across functions (inter-procedural recovery) |
| tricky_12_exit | sched_yield, proc_exit | `_start` that never returns |
| tricky_14_early_return | fd_write | `return` inside a loop (known to upset the structuring step) |

Programs 01-13 are written with single-exit control flow on purpose. The `tricky_*` ones are
expected to fail or misbehave; they are there to find the limits of the tool.

## Run

```bash
cd ~/NotDecAnalysis/exp1/wasi_samples
./run_all.sh                 # everything
./run_all.sh hello rw        # only names containing "hello" or "rw"
```

Settings (environment variables): `WASI_SDK`, `NOTDEC`, `OPT` (default `-O0`), `TR_LEVEL` (default 3),
`TIMEOUT` (seconds), `FALLBACK` (retry with inter-procedural analysis off).

Example: `OPT=-O2 TR_LEVEL=3 ./run_all.sh`.

## Output

`out/<name>/` contains `<name>.wasm`, `<name>.opt.ll` (tr-level 1), `<name>.ll` and `<name>.c`
(tr-level 3), `notdec_*.log`, and `original_run.txt` (if wasmtime is installed).
Failed steps leave no output file, only the log. `out/results.txt` summarises everything.

Programs that use files need a preopened directory. The script runs them under wasmtime
with `--dir=.` inside `out/<name>/sandbox/`.
