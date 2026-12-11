#!/usr/bin/env bash
# ===========================================================================
# Genpei Kassen (源平合戦) — Linux Portable Release Packager (V28)
#
# Builds a self-contained Linux x86_64/arm64 release tarball under dist/
# bundling bin/yphz_engine + vendored third_party/lib/libSDL2.so + launcher.
#
# Usage:
#   bash tools/package_linux_release.sh [options]
#
# Options:
#   --version <tag>     Release version tag (default: v28-<git-short-sha>)
#   --include-assets    Also bundle local games/yphz/ assets (personal backup only;
#                       do NOT redistribute copyrighted KOEI game files)
#   --skip-tests        Skip running tools/run_regression.sh before packaging
#   --out-dir <dir>     Output directory (default: dist)
#   -h, --help          Show this help message
# ===========================================================================
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT_DIR"

SHORT_SHA="$(git rev-parse --short HEAD 2>/dev/null || echo 'nogit')"
ARCH="$(uname -m)"
VERSION="v28-${SHORT_SHA}"
INCLUDE_ASSETS=0
SKIP_TESTS=0
OUT_DIR="dist"

while [[ $# -gt 0 ]]; do
    case "$1" in
        --version)
            VERSION="$2"
            shift 2
            ;;
        --include-assets)
            INCLUDE_ASSETS=1
            shift
            ;;
        --skip-tests)
            SKIP_TESTS=1
            shift
            ;;
        --out-dir)
            OUT_DIR="$2"
            shift 2
            ;;
        -h|--help)
            sed -n '2,18p' "$0"
            exit 0
            ;;
        *)
            echo "[!] Unknown option: $1" >&2
            exit 1
            ;;
    esac
done

PKG_NAME="genpei-gassen-linux-${ARCH}-${VERSION}"
STAGE_DIR="${OUT_DIR}/${PKG_NAME}"
TARBALL="${OUT_DIR}/${PKG_NAME}.tar.gz"

echo "== [V28] Building native Linux binary (-Wall -Wextra -O2) =="
make clean
make -j"$(nproc)"

if [[ "$SKIP_TESTS" -eq 0 ]]; then
    echo "== [V28] Running full headless regression suite =="
    bash --norc --noprofile "${ROOT_DIR}/tools/run_regression.sh"
fi

echo "== [V28] Staging portable bundle at ${STAGE_DIR} =="
rm -rf "$STAGE_DIR"
mkdir -p "${STAGE_DIR}/bin" \
         "${STAGE_DIR}/third_party/lib" \
         "${STAGE_DIR}/docs" \
         "${STAGE_DIR}/games/yphz"

cp -a bin/yphz_engine "${STAGE_DIR}/bin/yphz_engine"
chmod 755 "${STAGE_DIR}/bin/yphz_engine"

if [[ -f third_party/lib/libSDL2.so ]]; then
    cp -a third_party/lib/libSDL2.so "${STAGE_DIR}/third_party/lib/"
fi

cp -a README.md "${STAGE_DIR}/README.md"
[[ -f docs/README_zh.md ]] && cp -a docs/README_zh.md "${STAGE_DIR}/docs/README_zh.md"
[[ -f LICENSE ]] && cp -a LICENSE "${STAGE_DIR}/LICENSE"

if [[ "$INCLUDE_ASSETS" -eq 1 ]]; then
    echo "== [V28] Bundling local games/yphz assets (personal backup mode) =="
    cp -a games/yphz/. "${STAGE_DIR}/games/yphz/"
else
    cat > "${STAGE_DIR}/games/yphz/README_ASSETS.txt" <<'EOF'
Place your legal PC-98 / DOS original KOEI "Genpei Kassen" (源平合戦, 1994)
game data files (*.gp, FONT.CHR, Fmdrv.com, etc.) in this directory:

    games/yphz/Sndata.gp
    games/yphz/Music.gp
    games/yphz/Hchikei.gp
    ...

Original game assets are copyrighted by KOEI TECMO GAMES CO., LTD. and are
not redistributed in the public engine release archive.
EOF
fi

cat > "${STAGE_DIR}/run_genpei.sh" <<'EOF'
#!/usr/bin/env bash
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$HERE"

if [[ ! -f "games/yphz/Sndata.gp" ]]; then
    echo "[!] Missing games/yphz/Sndata.gp"
    echo "    Copy your legal original Genpei Kassen data files into: ${HERE}/games/yphz/"
    exit 1
fi

export LD_LIBRARY_PATH="${HERE}/third_party/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec "${HERE}/bin/yphz_engine" "$@"
EOF
chmod 755 "${STAGE_DIR}/run_genpei.sh"

cat > "${STAGE_DIR}/genpei-gassen.desktop" <<'EOF'
[Desktop Entry]
Type=Application
Name=Genpei Kassen (源平合戦)
Comment=KOEI Genpei Kassen (1994) Linux/SDL2 Native Engine
Exec=./run_genpei.sh
Terminal=false
Categories=Game;StrategyGame;
EOF

echo "== [V28] Creating tarball ${TARBALL} =="
mkdir -p "$OUT_DIR"
tar -czf "$TARBALL" -C "$OUT_DIR" "$PKG_NAME"
(cd "$OUT_DIR" && sha256sum "${PKG_NAME}.tar.gz" > "${PKG_NAME}.sha256")

SIZE_H="$(du -h "$TARBALL" | awk '{print $1}')"
echo "[+] Release package ready: ${TARBALL} (${SIZE_H})"
echo "[+] SHA256 checksum:       ${OUT_DIR}/${PKG_NAME}.sha256"
cat "${OUT_DIR}/${PKG_NAME}.sha256"
