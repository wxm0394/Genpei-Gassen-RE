# V28: Linux One-Click Release Packager & Japanese `README.md` Refresh

## 1. Deliverables

1. **Linux Portable Release Packager (`tools/package_linux_release.sh` & `make dist`)**:
   - Compiles `bin/yphz_engine` cleanly (`make clean && make -j$(nproc)`, `-Wall -Wextra -O2`, 0 warnings).
   - Runs the full headless regression suite (`tools/run_regression.sh`, 157/157 PASS) by default (can be skipped with `--skip-tests`).
   - Stages a self-contained portable Linux directory bundling:
     - `bin/yphz_engine`
     - `third_party/lib/libSDL2.so` (matches `$ORIGIN/../third_party/lib` rpath)
     - `run_genpei.sh` (launcher wrapper validating `games/yphz/Sndata.gp`)
     - `genpei-gassen.desktop` (Freedesktop desktop entry)
     - `README.md`, `docs/README_zh.md`, and `games/yphz/README_ASSETS.txt` (excludes copyrighted original game data by default; `--include-assets` available for personal backup).
   - Outputs `dist/genpei-gassen-linux-<arch>-<version>.tar.gz` and `dist/genpei-gassen-linux-<arch>-<version>.sha256`.
   - Added `dist/` to `.gitignore` and `dist` target to `Makefile`.

2. **Japanese `README.md` Refresh**:
   - Brought `README.md` fully up to date from V16 to **V28**: 34/34 (100%) asset coverage, 22 C11 source files with 0 warnings, 157/157 regression checks, FM audio CLI options, 100×100 real-time tactical grid controls, V16–V28 milestone table, and Linux release packaging instructions.
