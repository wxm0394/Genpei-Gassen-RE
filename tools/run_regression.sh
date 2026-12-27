#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# Headless regression suite for the 源平合戦 Linux engine.
#
# Runs the engine through its CLI-only ("jump") paths with the SDL dummy video
# driver and asserts the key log lines for every implemented sub-task:
#   1  input/map      2  message     3  turn      4  gp probe
#   5  click/gallery  6  kassen      7  ai/event  8  save/opening
#   9  road network + 家宝 (Mainitem.gp)   12  encoding   13  assets
#
# Usage:  tools/run_regression.sh          (expects ./bin/yphz_engine built)
# Exit:   0 = all pass, 1 = at least one failure.
# ---------------------------------------------------------------------------
set -u

cd "$(dirname "$0")/.." || exit 2
BIN="./bin/yphz_engine"
export SDL_VIDEODRIVER=dummy

if [ ! -x "$BIN" ]; then
    echo "build first: cmake -S . -B build && cmake --build build -j" >&2
    exit 2
fi

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

pass=0
fail=0

check() { # <name> <regex> <args...>
    local name="$1" pat="$2"; shift 2
    local out
    local has_frames=0
    for a in "$@"; do [ "$a" = "--frames" ] && has_frames=1; done
    if [ "$has_frames" -eq 1 ]; then
        out="$("$BIN" "$@" 2>&1)"
    else
        out="$("$BIN" "$@" --frames 1 2>&1)"
    fi
    if printf '%s' "$out" | grep -qE "$pat"; then
        printf 'PASS  %s\n' "$name"; pass=$((pass + 1))
    else
        printf 'FAIL  %s  (want /%s/)\n' "$name" "$pat"; fail=$((fail + 1))
        printf '%s\n' "$out" | tail -4 | sed 's/^/      /'
    fi
}

check_not() { # <name> <regex> <args...>
    local name="$1" pat="$2"; shift 2
    local out
    local has_frames=0
    for a in "$@"; do [ "$a" = "--frames" ] && has_frames=1; done
    if [ "$has_frames" -eq 1 ]; then
        out="$("$BIN" "$@" 2>&1)"
    else
        out="$("$BIN" "$@" --frames 1 2>&1)"
    fi
    if printf '%s' "$out" | grep -qE "$pat"; then
        printf 'FAIL  %s  (unexpected /%s/)\n' "$name" "$pat"; fail=$((fail + 1))
    else
        printf 'PASS  %s\n' "$name"; pass=$((pass + 1))
    fi
}

echo "== sub-task 1-6: map / domestic / battle =="
check "map turn-state"          "Turn state: faction 0" --map -c 30
check "faction override"        "Turn state: faction 1" --map -c 16 --faction 1
check "select-castle"           "Turn state: faction 0" --select-castle 16
check "develop"                 "DEVELOP castle=30 officer=0 ok=1" --do-cmd develop -c 30 --faction 0
check "recruit"                 "RECRUIT castle=30 .* ok=1" --do-cmd recruit -c 30 --faction 0
check "tax"                     "TAX castle=30 .* ok=1" --do-cmd tax -c 30 --faction 0
check "end turn"                "END -> 1180/10" --end-turn 1 -c 30 --faction 0
check "move adjacent"           "MOVE castle=30 -> 31 officer=0 ok=1" --do-cmd move -c 30 --faction 0 --move-to 31
check "move non-adjacent reject" "MOVE castle=30 -> 0 officer=-1 ok=0" --do-cmd move -c 30 --faction 0 --move-to 0
check "officer roster"          "roster castle=30 officers=25" --do-cmd officers -c 30 --faction 0
check "attack capture"          "end to=29 victory=1 .*new_faction=0" --attack 30,29 \
      --battle-plan charge,charge,charge,charge,charge,charge --frames 12
check "attack non-adjacent"     "not adjacent" --attack 30,0
check "defend"                  "Defence: AI castle 29 -> player castle 30" --defend 29,30 --frames 3
check "defend non-adjacent"     "not adjacent" --defend 16,30
check "battle retreat"          "retreated=1" --attack 30,29 --battle-plan retreat --frames 8

echo "== sub-task 7: AI / events =="
check "ai-step"                 "date=1180/10 domestic=62 attacks=5 captures=4 pending=1" --ai-step
check "trigger-event"           "EVENT\] index=0 .*MINAMOTO-UPRISING" --trigger-event 0
check "unified ending"          "forced unification" --unified

echo "== sub-task 5/2: gallery / message =="
check "gallery"                 "Loaded Mainitem.gp|HAL_VIDEO" --gallery 2
check "preview-npk"             "Preview Mainitem.gp block 0/19: 64x64" --preview-npk Mainitem.gp 0
check "test-msg"                "Loaded Message.gp: 5 LS11 entries" --test-msg 0

echo "== sub-task 8: save / load / opening =="
check "save size"               "SAVE\] wrote $TMP/x.sav \(72076 bytes\)" --do-cmd develop -c 30 --faction 0 --save "$TMP/x.sav"
check "opening flow"            "enter map: faction=0 castle=30 officer=0" \
      --click 320,200@2 --click 60,110@4 --click 60,74@6 --frames 10
check_not "opening not leaked"  "enter map" --map -c 30

# save -> load round-trip must reproduce the identical state digest.
"$BIN" --do-cmd develop --end-turn 2 -c 30 --faction 0 --save "$TMP/rt.sav" --frames 1 >/dev/null 2>&1
h1="$("$BIN" --load "$TMP/rt.sav" --dump-state --frames 1 2>&1 | grep -oE 'hash=0x[0-9a-f]+' | head -1)"
h2="$("$BIN" --do-cmd develop --end-turn 2 -c 30 --faction 0 --dump-state --frames 1 2>&1 | grep -oE 'hash=0x[0-9a-f]+' | head -1)"
if [ -n "$h1" ] && [ "$h1" = "$h2" ]; then
    printf 'PASS  save/load round-trip (%s)\n' "$h1"; pass=$((pass + 1))
else
    printf 'FAIL  save/load round-trip (%s vs %s)\n' "$h1" "$h2"; fail=$((fail + 1))
fi

echo "== sub-task 9: road network + 家宝 =="
check "show-roads"              "ROADS\] castles=39 edges=72" --show-roads
check "show-item 0"             "ITEM\] id=0 owner=0 lead\+8 war\+0 intel\+0 pol\+8" --show-item 0
check "show-item 5"             "ITEM\] id=5 owner=5" --show-item 5
check "grant-item"              "ITEM\] grant item=0 officer=0 lead\+8 war\+0 intel\+0 pol\+8" --grant-item 0
check "grant-item foreign fails" "grant failed item=5" --grant-item 5
check "seize heirloom"          "seized item=14 faction 14 -> 0" --attack 30,29 \
      --battle-plan charge,charge,charge,charge,charge,charge --frames 12

# The road graph must be symmetric, connected and free of self/duplicate edges.
if "$BIN" --show-roads --frames 1 2>&1 | grep '^\[ROADS\] [0-9]' > "$TMP/roads.txt" && \
   python3 - "$TMP/roads.txt" <<'PY'
import sys
adj = {}
for line in open(sys.argv[1]):
    parts = line.split()
    cid = int(parts[1]); adj[cid] = [int(x) for x in parts[2:]]
assert len(adj) == 39, "expected 39 castles"
for a, ns in adj.items():
    assert len(ns) == len(set(ns)), f"duplicate edge at {a}"
    for b in ns:
        assert b != a, f"self edge at {a}"
        assert a in adj[b], f"asymmetric edge {a}-{b}"
seen, stack = set(), [0]
while stack:
    v = stack.pop()
    if v in seen: continue
    seen.add(v); stack += adj[v]
assert len(seen) == 39, "graph is not connected"
PY
then
    printf 'PASS  road graph symmetric + connected\n'; pass=$((pass + 1))
else
    printf 'FAIL  road graph validation\n'; fail=$((fail + 1))
fi

echo "== sub-task 10: DOS save slots + raw 4-plane sprites =="
# 原版 Savedata.gp 槽 0：导入 → 导出到槽 4 → 再导入，状态哈希必须一致
if [ -f games/yphz/Savedata.gp ]; then
    cp games/yphz/Savedata.gp "$TMP/dos.gp"
    h0=$("$BIN" --import-dos-save 0 --dos-save-path "$TMP/dos.gp" --dump-state --frames 1 2>&1 | grep -oE 'hash=0x[0-9a-f]+')
    "$BIN" --import-dos-save 0 --export-dos-save 4 --dos-save-path "$TMP/dos.gp" --frames 1 >/dev/null 2>&1
    h1=$("$BIN" --import-dos-save 4 --dos-save-path "$TMP/dos.gp" --dump-state --frames 1 2>&1 | grep -oE 'hash=0x[0-9a-f]+')
    if [ -n "$h0" ] && [ "$h0" = "$h1" ]; then
        printf 'PASS  DOS save slot round-trip (%s)\n' "$h0"; pass=$((pass + 1))
    else
        printf 'FAIL  DOS save slot round-trip (%s vs %s)\n' "$h0" "$h1"; fail=$((fail + 1))
    fi
else
    printf 'SKIP  DOS save slot round-trip (no Savedata.gp)\n'
fi

# 裸 4 位平面精灵：24 px 扫描线（12 B 步长），单位精灵 24x32，36 行间距
check "raw 4-plane unit bank"  "Unit patterns: 12661 rows of 24 px, sprites 24x32" --attack 30,29 --frames 2
check "raw 4-plane preview"   "Raw Hunitpat.gp: 24x32 \(4-plane" --preview-raw Hunitpat.gp 3 --frames 2
check "raw 4-plane sheet"     "Raw Mainobj.gp: 24x2045 \(4-plane" --preview-raw Mainobj.gp --frames 2

# 布局求解器必须复现已解出的几何（24 px 步长 / chunk8 平面序）
if python3 tools/solve_raw_layout.py --files Hunitpat.gp 2>&1 | grep -q "s=12:"; then
    printf 'PASS  raw layout solver finds 12-byte stride\n'; pass=$((pass + 1))
else
    printf 'FAIL  raw layout solver stride\n'; fail=$((fail + 1))
fi
if python3 tools/decode_raw_sprites.py --out "$TMP/sprites" 2>&1 | grep -q "24 px wide, 12661 rows"; then
    printf 'PASS  raw sprite decoder geometry\n'; pass=$((pass + 1))
else
    printf 'FAIL  raw sprite decoder geometry\n'; fail=$((fail + 1))
fi

echo "== sub-task 12: encoding / localization =="
check "SJIS->UTF-8 officer dump"   "name=源頼朝"            --dump-officers
check "zh-Hans officer dump"       "name=源赖朝"            --dump-officers --lang zh
check "zh-Hans castle dump"        "name=镰仓"              --dump-officers --lang zh
check "Message.gp UTF-8 dump"      "武将ｦ選択"             --dump-messages
check "Message.gp zh-Hans dump"    "武将ｦ选择"             --dump-messages --lang zh
check "encoding backend banner"    "Encoding: iconv:.* lang=zh tables: koei=13212" --dump-officers --lang zh
check "KOEI legacy code table"     "name=koei .*entries=13212"  --dump-code-table koei
check "KOEI probe is not cp932"    "probe=0xD19F cp=U.938C"     --dump-code-table koei
check "GBK table (UTF-8 BOM)"      "name=gbk .*source=utf-8 .*entries=24096" --dump-code-table gbk
check "Big5 table"                 "name=big5 .*entries=13912"  --dump-code-table big5

if python3 tools/gen_zh_hans_table.py --check 2>&1 | grep -q "zh-Hans table is current"; then
    printf 'PASS  zh-Hans table matches generator\n'; pass=$((pass + 1))
else
    printf 'FAIL  zh-Hans table regeneration\n'; fail=$((fail + 1))
fi

echo "== sub-task 13: multi-pack NPK, palette banks, disk labels, raw inspector =="
check "Opendat multi-pack"      "file=Opendat.gp .*blocks=52"  --dump-packs Opendat.gp
check "Enddat multi-pack"       "file=Enddat.gp .*blocks=84"   --dump-packs Enddat.gp
check "Opendat block geometry"  "000 off=0x0007b0 size=42163 dims=640x200" --dump-packs Opendat.gp
check "palette main bank 2"     "Palette: source=main bank=2"  --palette main --palette-bank 2 --dump-packs Opendat.gp
check "palette lose bank 3"     "Palette: source=lose bank=3"  --palette lose --palette-bank 3 --dump-packs Enddat.gp
check "Opendat palette preview" "Preview Opendat.gp block 10/52: 640x200 \(palette=lose#0\)" --preview-npk Opendat.gp 10 --palette lose --palette-bank 0 --frames 2
check "disk volume labels"      'label="源平合戦 DISK-1"'      --dump-disk-labels
check "chikei 100x100 grid"     "grid=100x100 formation=60B ids=13" --dump-chikei
check "chikei terrain ids"      "0=4279 1=1886 2=1284"         --dump-chikei
check "raw width inspector"     "Raw Maincmd.gp: 96x1275 \(4-plane, width=96, stride=48\)" --preview-raw Maincmd.gp --raw-width 96 --frames 2
check "raw tile bank inspector" "Raw Montage.gp: 96x96 \(4-plane, width=96" --preview-raw Montage.gp --raw-width 96 --raw-height 96 --frames 2

echo "== sub-task 14: HUD toolbar, onboarding, testbench =="
check "HUD council button"       "\[HUD\] button=council" --map -c 30 --click 40,368@1 --frames 2
check "council chamber opens"    "\[COUNCIL\] open castle=30" --map -c 30 --click 40,368@1 --frames 2
check "onboarding guide"         "\[GUIDE\] open step=0" --guide --map -c 30
check "testbench opens"          "\[TESTBENCH\] open tab=0" --testbench --map -c 30 --frames 2
check "testbench max cheat"      "\[TESTBENCH\] MAX castle=30 gold=99999 rice=99999 troops=2000" --testbench-action max -c 30
check "testbench action reset"   "\[TESTBENCH\] RESET actions=0" --testbench-action reset -c 30
check "testbench historical event" "\[TESTBENCH\] EVENT index=0" --testbench-action event0
check "testbench Opendat player" "\[MOVIE\] start file=Opendat.gp blocks=52 loop=1" --testbench-action movie-open --frames 2
check "testbench scenario switch" "\[TESTBENCH\] SCENARIO 2 castles=39" --testbench-action scenario2
check "testbench faction switch" "\[TESTBENCH\] FACTION 1 castle=0 officer=45" --testbench-action faction1

echo "== sub-task 15: council chamber, diplomacy/espionage, animation =="
check "council click develop"   "\[COUNCIL\] cmd=DEVELOP .*ok=1" --map -c 30 --click 40,368@1 --click 200,92@2 --frames 4
check "do-cmd charity"          "\[TURN\] CHARITY castle=30 officer=0 ok=1" --do-cmd charity -c 30 --faction 0
check "do-cmd appoint"          "\[TURN\] APPOINT castle=30 officer=0 ok=1" --do-cmd appoint -c 30 --faction 0
check "do-cmd reward"           "\[TURN\] REWARD castle=30 officer=0 ok=1" --do-cmd reward -c 30 --faction 0
check "do-cmd diplomacy"        "\[TURN\] DIPLOMACY castle=30 officer=0 ok=1" --do-cmd diplomacy -c 30 --faction 0
check "do-cmd court"            "\[TURN\] COURT castle=30 officer=0 ok=1" --do-cmd court -c 30 --faction 0
check "do-cmd entice"           "\[TURN\] ENTICE castle=30 officer=0 ok=1" --do-cmd entice -c 30 --faction 0
check "do-cmd rumor"            "\[TURN\] RUMOR castle=30 officer=0 ok=1" --do-cmd rumor -c 30 --faction 0
check "Enddat animation player" "\[MOVIE\] block=2/84 frame=16 palette=1" --movie end --frames 20
check "unification plays Enddat" "\[ENDING\] play Enddat.gp blocks=84 frames=672" --unified

echo "== sub-task 16 (V9): original castle / battle rules =="
check "V9 gold set cap"        "\[V9\] gold_set=500" --v9-selftest
check "V9 gold subtract floor" "\[V9\] gold_sub=300" --v9-selftest
check "V9 53c4 formula"        "\[V9\] rule53c4=750" --v9-selftest
check "V9 53c4 branch guard"   "\[V9\] rule53c4_low=100" --v9-selftest
check "V9 troops max 999"      "\[V9\] troops_set=999" --v9-selftest
check "V9 training max 100"    "\[V9\] training_set=100" --v9-selftest
check "V9 morale def cap"      "\[V9\] morale_defcap=300" --v9-selftest
check "V9 officer 1887"        "\[V9\] officer1887=1" --v9-selftest
check "V9 officer status bits" "\[V9\] status_bits=0x0018 test=1 clear=0x0008 test2=0" --v9-selftest
check "V9 5f81 templates"      "\[V9\] templates count=81 size=22 first=ffff0000" --v9-selftest
check "V9 8eba decay"          "\[V9\] decay0=90 decay5=98 decay10=100" --v9-selftest
check "V9 c07e side average"   "\[V9\] side_avg=20 reserve_hp=33" --v9-selftest
check "V9 8c70 target gate"    "\[V9\] target_choice=1" --v9-selftest

echo "== sub-task 17 (V10): strategic distance / adjacent-target selector =="
check "V10 distance basics"     "\[V10\] dist same=0 adj=1 chain=4 unreachable=255 rev=4" --v10-selftest
check "V10 matrix bytes"        "\[V10\] matrix ok=1 0_2=2 5_0=255 4_3=1" --v10-selftest
check "V10 matrix invariants"   "\[V10\] matrix sym=1 diag=1 max=5 unreachable_pairs=1282" --v10-selftest
check "V10 nearest friendly"    "\[V10\] friend tie=0 f1=1 unreachable=-1 badsrc=-1" --v10-selftest
check "V10 nearest enemy"       "\[V10\] enemy from0=1 from6=8 unowned_src=8 badfac=-1" --v10-selftest
check "V10 selector accepts own" "\[V10\] select basic=11 ref=11 dist=0 officers=2" --v10-selftest
check "V10 selector score tie"  "\[V10\] select score_tie=17 ratio=5" --v10-selftest
check "V10 selector unowned"    "\[V10\] select unowned=22 ref=25 dist=1" --v10-selftest
check "V10 selector rejects negative own faction" "\\[V10\\] select ownneg=-1" --v10-selftest
check "V10 selector stays put"  "\[V10\] select stay=-1" --v10-selftest
check "V10 selector guards"  "\[V10\] select no_officers=-1 guards=-1,-1,-1,-1,-1,-1,-1" --v10-selftest
check "V10 real scenario check" "\[V10\] real d30_29=1 d30_0=13 friend30=30 enemy30=27" --v10-selftest

echo "== sub-task 18 (V13): original 0x22D82 army dispatch & 0x2303C 6-branch domestic =="
check "V13 5BC8 ratio formula"       "\\[V10\\] real .*ratio5bc8=50" --v10-selftest
check "V13 0x22D82 daimyo safety guard" "\\[V13\\] dispatch30_29=0" --v10-selftest
check "V13 0x2303C domestic branch"   "\\[V13\\].*domestic30=1" --v10-selftest
check "V13 original AI turn execution" "\\[AI\\] date=1180/10 domestic=.*attacks=.*captures=.*" --scenario 0 --castle 30 --ai-step --ai-original --frames 1

echo "== sub-task 19 (V17): VM native dispatch & 6-action original AI =="
check "V17 0x226E0 context builder"    "\[V17\] ctx30 ok=1 faction=0 refA=27 refB=30 roi=[0-9]+ stance=4" --v17-selftest
check "V17 Action 3 drill cap 100"     "\[V17\] action3_drill ret=3 training_before=95 training_after=100" --v17-selftest
check "V17 6-way action dispatch 0..5" "\[V17\] actions0_5=0,1,2,3,4,5" --v17-selftest
check "V17 original AI turn attacks"   "\[V17\] original_turn domestic=[1-9][0-9]* attacks=[1-9][0-9]* captures=[0-9]+ pending=[0-9]+" --v17-selftest
check "V17 CLI --ai-original attacks"  "\[AI\] date=1180/10 domestic=[1-9][0-9]* attacks=[1-9][0-9]* captures=[0-9]+ pending=[0-9]+" --scenario 0 --castle 30 --ai-step --ai-original --frames 1

echo "== sub-task 20 (V18): Fmdrv.com OPL2 FM audio & Music/Opmusic/Edmusic =="
check "V18 OPL2 FM synth"           "\[V18\] opl2_synth peak=[1-9][0-9]*" --v18-selftest
check "V18 load 26 music tracks"    "\[V18\] bank_load ok=1 tracks=26" --v18-selftest
check "V18 render Music/Op/Ed PCM"  "\[V18\] render_1s music0_peak=[1-9][0-9]* op0_peak=[1-9][0-9]* ed0_peak=[1-9][0-9]*" --v18-selftest
check "V18 dump-music 26 tracks"    "\[FMDRV\] loaded tracks=26" --dump-music
check "V18 WAV offline export"      "\[FMDRV\] render_wav track=0 path=.* ok=1 peak=[1-9][0-9]*" --render-wav 0 "$TMP/t0.wav"
SDL_AUDIODRIVER=dummy check "V18 SDL2 audio playback" "\[FMDRV\] playing track=00 .* audio_open=1" --play-music 0 --map -c 30 --frames 2

echo "== sub-task 21 (V19): Hchikei.gp 100x100 tactical terrain in kassen =="
check "V19 Hchikei 100x100 + 60B form" "\[V19\] chikei_load ok=1 form_slots=12 slot0=3,0,2" --v19-selftest
check "V19 battle sector terrain"      "\[V19\] sector30_29 pos=[0-9]+,[0-9]+ tile=[0-9]+ bonus=[0-9]+%" --v19-selftest
check "V19 terrain siege outcome"      "\[V19\] battle_30_29 finished=1 victory=1" --v19-selftest
check "V19 attack with terrain UI"     "end to=29 victory=1 .*new_faction=0" --attack 30,29 --battle-plan charge,charge,charge,charge,charge,charge --frames 12

echo "== sub-task 22 (V20): Kisetsu.gp / Maincmd.gp / Montage.gp seasonal & map HUD =="
check "V20 Kisetsu 11x 160x128 decode"  "\[V20\] kisetsu ok=1 frames=11 dims160x128=1 month_map=1" --v20-selftest
check "V20 Maincmd 96x1275 raw decode"  "\[V20\] maincmd ok=1 size=96x1275 non_zero=[1-9][0-9]*" --v20-selftest
check "V20 Montage 51x 96x96 bank"      "\[V20\] montage ok=1 tiles=51 tile0=96x96 non_zero=[1-9][0-9]*" --v20-selftest
check "V20 GUI map loads V20 bitmaps"   "\[\+\] Loaded Kisetsu\.gp \(11 seasonal 160x128 frames\)" --map -c 30 --frames 2

echo "== sub-task 23 (V21): Mainanm / Hground / Hikuchi / Hkei bitmaps =="
check "V21 Hground 99x 48x48 4-plane"   "\[V21\] hground ok=1 tiles=99 size=48x48 non_zero=[1-9][0-9]*" --v21-selftest
check "V21 Hikuchi 36x 80x48 3-plane"   "\[V21\] hikuchi ok=1 frames=36 size=80x48 non_zero=[1-9][0-9]*" --v21-selftest
check "V21 Hkei 192x96 3-plane"         "\[V21\] hkei ok=1 size=192x96 non_zero=[1-9][0-9]*" --v21-selftest
check "V21 Mainanm 320x1833 3-plane"    "\[V21\] mainanm ok=1 size=320x1833 non_zero=[1-9][0-9]*" --v21-selftest
check "V21 GUI map loads V21 assets"    "\[\+\] Loaded Hground\.gp \(99 tiles 48x48\)" --map -c 30 --frames 2

echo "== sub-task 24 (V22): Haikei.gp 100% asset coverage & dynamic scene BGM =="
check "V22 Haikei 10x 128x96 3-plane"   "\[V22\] haikei ok=1 scenes=10 size=128x96 non_zero=[1-9][0-9]*" --v22-selftest
check "V22 dynamic scene BGM routing"   "\[V22\] bgm_scenes ok=1 count=10 switches=6 dedup=1 battle_peak=[1-9][0-9]*" --v22-selftest
check "V22 GUI map loads Haikei.gp"     "\[\+\] Loaded Haikei\.gp \(10 scenes 128x96 3-plane\)" --map -c 30 --frames 2

echo "== sub-task 25 (V23): 100x100 tactical grid movement & formation combat =="
check "V23 grid init & move & form"    "\[V23\] grid_init ok=1 units=12 conserve=1 move=1 dx=1 ap=4->[0-3] form=GYORIN->KAKUYOKU" --v23-selftest
check "V23 grid combat & flanks"       "\[V23\] grid_combat rounds=[1-9][0-9]* engagements=[1-9][0-9]* flanks=[0-9]+ att=[0-9]+ def=[0-9]+ finished=1" --v23-selftest
check "V23 selftest summary"           "\[V23-SELFTEST\] ALL PASS" --v23-selftest

echo "== sub-task 26 (V24): Real-time textured grid, naval, skills & Main.exe court/diplomacy =="
check "V24 RT grid 12-tick & textures"   "\[V24\] rt_grid ticks=12 stepped=1 round=1 hground=99 hunitpat=12661" --v24-selftest
check "V24 battlefield skills"           "\[V24\] skills fire=1 feint=1 agitate=1 uses=3 confused=1 def=200->143" --v24-selftest
check "V24 naval water move cost"        "\[V24\] naval water_cost=3->1 squad2_naval=1" --v24-selftest
check "V24 Main.exe court & diplomacy"   "\[V24\] court_diplo ranks=8 r0=Dainagon r7=Seii Taishogun rel=50->74 prest=750->822\(rank=7\)" --v24-selftest
check "V24 selftest summary"             "\[V24-SELFTEST\] ALL PASS" --v24-selftest

echo "== sub-task 27 (V25): Main.exe historical events, duel branches & multi-stage siege =="
check "V25 Main.exe 12 events & effects" "\[V25\] events count=12 edict=8 kichi=10 prestige=100->135 gold\+400 castles=[1-9][0-9]*" --v25-selftest
check "V25 4-branch duel & Hikuchi"      "\[V25\] duel_branches slices=0,9,18,27 exchanges=[1-3] winner=[01] hp=[0-9]+:[0-9]+" --v25-selftest
check "V25 multi-stage siege defense"    "\[V25\] siege_stages OUTER-WALL->CASTLE-GATE->INNER-KEEP transitions=2 rally_morale=[0-9]+->[0-9]+" --v25-selftest
check "V25 selftest summary"             "\[V25-SELFTEST\] ALL PASS" --v25-selftest

echo "== sub-task 28 (V26): Main.exe 4-way domestic, rice market, training & POW =="
check "V26 4-way domestic dev"         "\[V26\] dom_4way ok=1 farm_rice\+[1-9][0-9]* sec_def\+[1-9][0-9]* mine_net\+[1-9][0-9]*" --v26-selftest
check "V26 rice market rate & trade"   "\[V26\] rice_market rate_4=120 rate_9=80 buy\+200 sell\+[1-9][0-9]*G" --v26-selftest
check "V26 troop training & yabusame"  "\[V26\] train yabusame=1 training=50->[1-9][0-9]* morale\+[0-9]+" --v26-selftest
check "V26 post-battle POW actions"    "\[V26\] pow recruit=1 release=1 execute=1 prestige=100->95 active=0" --v26-selftest
check "V26 selftest summary"           "\[V26-SELFTEST\] ALL PASS" --v26-selftest

echo "== sub-task 29 (V27): Main.exe disasters, harvest years & covert ops =="
check "V27 harvest projection & years"  "\[V27\] harvest proj=[0-9]+/[0-9]+/[0-9]+ bumper_rice\+[1-9][0-9]* poor_rice-[1-9][0-9]*" --v27-selftest
check "V27 regional typhoon & plague"   "\[V27\] disasters circuit=6 typhoon_def-[1-9][0-9]* plague_troops-[1-9][0-9]* castles=[1-9][0-9]*" --v27-selftest
check "V27 covert kamuro/spy/arson/raid" "\[V27\] covert kamuro=1 spy=1 arson_rice-[1-9][0-9]*/def-[1-9][0-9]* raid\+[1-9][0-9]*" --v27-selftest
check "V27 selftest summary"            "\[V27-SELFTEST\] ALL PASS" --v27-selftest

echo "== sub-task 30 (V29): Main.exe transport, waka, pilgrimage, merchant & personnel =="
check "V29 logistics transport"         "\[V29\] transport ok=1 rice\+500 troops\+150" --v29-selftest
check "V29 waka poetry banquet"         "\[V29\] waka_banquet ok=1 prestige=0->[1-9][0-9]*" --v29-selftest
check "V29 shrine pilgrimage"           "\[V29\] pilgrimage ok=1 blessing=3 morale\+[0-9]+" --v29-selftest
check "V29 merchant treasure cycle"     "\[V29\] merchant item=[0-9]+ price=[1-9][0-9]* buy=1 conf=1 sell\+[1-9][0-9]*G" --v29-selftest
check "V29 personnel appoint/dismiss"   "\[V29\] personnel appoint=1 dismiss=1 new_lord=[0-9]+" --v29-selftest
check "V29 selftest summary"            "\[V29-SELFTEST\] ALL PASS" --v29-selftest

echo "== sub-task 31 (V30): Remaining Main.exe menu commands (100% menu parity) =="
check "V30 coercion diplomacy"          "\[V30\] coerce ok=1 target_faction=0" --v30-selftest
check "V30 delegate/inspect/reorg"      "\[V30\] admin delegate=1 inspect_rice\+60 org\+120" --v30-selftest
check "V30 NPC shira/masako/hunt"       "\[V30\] npc shira=1 masako=1 hunt=1 prest=300->320" --v30-selftest
check "V30 skills scatter/lure/hunt"    "\[V30\] skills2 scatter=1 lure=1 hunt=1 u1=[0-9]+->[0-9]+ def=[0-9]+->[0-9]+" --v30-selftest
check "V30 mirumiru & 2P hotseat"       "\[V30\] modes mirumiru=1 p2_faction=1" --v30-selftest
check "V30 selftest summary"            "\[V30-SELFTEST\] ALL PASS" --v30-selftest

echo "== sub-task 32 (V31): GUI Council Chamber wiring for V24-V30 subsystems =="
check "V31 council 29 btns & ext exec"  "\[V31\] council_gui btns=29 hit5=5 exec=1,1,1,1,1,1" --v31-selftest
check "V31 selftest summary"            "\[V31-SELFTEST\] ALL PASS" --v31-selftest

echo "== sub-task 33 (V33): Exact Main.exe 38CD P-Code formulas synced to C engine =="
check "V33 P-Code 9-bit events"         "\[V33\] events strat=0x0F battle=0x180 ichi_drop=-(4[0-9]|50) yashima_atk=\+30" --v33-selftest
check "V33 P-Code domestic/court costs" "\[V33\] domestic waka_p=90 pilg_p=60 yabu_cost=50 pilg_cost=100" --v33-selftest
check "V33 P-Code battle formulas"      "\[V33\] battle agitate_p=54 recruit_m=[1-9][0-9]* recruit_t=[1-9][0-9]* desert_m=[1-9][0-9]* desert_t=[1-9][0-9]*" --v33-selftest
check "V33 selftest summary"            "\[V33-SELFTEST\] ALL PASS" --v33-selftest


echo "== sub-task 34 (V35): Native 8086 battle, duel & AI/BFS formulas =="
check "V35 native 8086 duel/math"          "\[V35\] duel muldiv=180 wavg=60 dmg=[1-9][0-9]* miss=0 ai_act=4" --v35-selftest
check "V35 native battle skill damage"     "\[V35\] skills fire=750/1500/220/9 feint=320/12 scat=465 lure=300 disc=73" --v35-selftest
check "V35 native AI strength & BFS hop"   "\[V35\] ai def16=[1-9][0-9]* r_eq=50 r_hi=90 atk=1/0 hop=[0-9]+ dist=[0-9]+" --v35-selftest
check "V35 selftest summary"               "\[V35-SELFTEST\] ALL PASS" --v35-selftest


echo "== sub-task 35 (V36): March Phase field commands & Officer 8-skill/lifecycle =="
check "V36 Sndata 8-skill & status"        "\[V36\] skills yoichi_bow=1 yoichi_status=Free yoritomo_eleg=95" --v36-selftest
check "V36 March Phase field commands"     "\[V36\] march dep=1 eaten=100 scout=1 kangen_m=[1-9][0-9]* heishi_f=[1-9][0-9]* proc=1 healed=1 ret=1" --v36-selftest
check "V36 Officer lifecycle & promo"      "\[V36\] lifecycle recruit=1 promo=General aged=[34][0-9][0-9]" --v36-selftest
check "V36 selftest summary"               "\[V36-SELFTEST\] ALL PASS" --v36-selftest


echo "== sub-task 36 (V37): March GUI, Settings, OPL2 SE, Endings & Debug Menu =="
check "V37A 8-skill badges & March GUI"    "\[V37\] skills_march yoichi=Ky hit0=0 hit6=6 upkeep=100" --v37-selftest
check "V37B Settings & difficulty scale"   "\[V37\] settings easy=115/85 hard=90/120 speed=Normal" --v37-selftest
check "V37B OPL2 hardware SE synth (5)"    "\[V37\] opl2_se count=5 frames=[0-9]+/[0-9]+/[0-9]+/[0-9]+/[0-9]+ nz=5" --v37-selftest
check "V37C 5 Ending variants & chronicle" "\[V37\] endings v0=Kamakura v1=Heike v2=Asahi v3=Oshu grade=S chron=2" --v37-selftest
check "V37C Debug menu & ABI + summary"    "\[V37-SELFTEST\] ALL PASS" --v37-selftest


echo "== sub-task 37 (V38): End-to-End March/Settings/SE/Chronicle Integration =="
check "V38A March 7-btn action dispatch"   "\[V38\] march_exec deploy=1 scout=1 kangen=1 heishi=1 proc=1 rest=1 ret=1" --v38-selftest
check "V38B Difficulty income & upkeep"    "\[V38\] turn_diff easy_g=[1-9][0-9]* hard_g=[1-9][0-9]* march_eaten=100" --v38-selftest
check "V38B Live Fmdrv OPL2 SE mixer"      "\[V38\] fmdrv_se played=1 mix_peak=[1-9][0-9]* muted_se=0" --v38-selftest
check "V38C Settings toggle & INI round"   "\[V38\] settings_ini save=1 load=1 diff=Hard speed=Slow anim=0 se=0 spec=1 toggle_ok=1" --v38-selftest
check "V38 selftest summary"               "\[V38-SELFTEST\] ALL PASS" --v38-selftest


echo "== sub-task 38 (V39): Full 12-Month Campaign Cycle, Battle SE & Chronicle IO =="
check "V39A Battle command -> OPL2 SE"     "\[V39\] battle_se chg=2 vol=3 duel=2 ret=1 hold=0" --v39-selftest
check "V39B 12-month sim aging+upkeep+evt" "\[V39\] sim12m end=1181/09 aged=[34][0-9][0-9] eaten=1200 evts=0x000[1-9A-F] ai_dom=[0-9]+ ai_atk=[0-9]+ chron=[3-9]" --v39-selftest
check "V39B Chronicle save/load roundtrip" "\[V39\] chronicle_io save=1 load=1 count=[3-9] match=1" --v39-selftest
check "V39C Post-sim ending & ABI"         "\[V39\] ending var=Kamakura score=[0-9]+ grade=[SABC] months=12 sc_size=71274" --v39-selftest
check "V39 selftest summary"               "\[V39-SELFTEST\] ALL PASS" --v39-selftest


echo "== sub-task 39 (V40): PC-98 Pixel UI Frame & Complete Message.gp Story Player =="
check "V40A Message.gp clean & token fmt"  "\[V40\] msg_clean entries=5 e4=138 no_wait=1 tok_ok=1" --v40-selftest
check "V40B All 23 Entry-4 scenes & pace"  "\[V40\] story_scenes total=23 valid=23 pace=[1-9][0-9]*/[1-9][0-9]*/[1-9][0-9]*" --v40-selftest
check "V40B Interactive Y/N branch split"  "\[V40\] story_branch choice=1 yes_idx=131 no_idx=135" --v40-selftest
check "V40C PC-98 640x400 UI frame & ABI"  "\[V40\] pc98_ui ok=1 story=24,272,592x104 sc_size=71274" --v40-selftest
check "V40 selftest summary"               "\[V40-SELFTEST\] ALL PASS" --v40-selftest


echo "== sub-task 40 (VM38CD): Native 38CD P-Code Virtual Machine for Main.exe =="
check "VM38CD Main.exe unpack & 27/2118"   "\[VM38CD\] unpack status=OK mods=27 funcs=2118" --vm38cd-selftest
check "VM38CD pure P-Code identity 18A8E"  "\[VM38CD\] pure_id status=OK ret=0x1337" --vm38cd-selftest
check "VM38CD P-Code loop/DGROUP 18E42"    "\[VM38CD\] loop_idx len5=5 len8=8" --vm38cd-selftest
check "VM38CD native 8086 thunk bridge"    "\[VM38CD\] thunk_bridge r0=0 r1=1 native_calls=2" --vm38cd-selftest
check "VM38CD battle 26FEE & ALL PASS"     "\[VM38CD-SELFTEST\] ALL PASS" --vm38cd-selftest


echo "== sub-task 41 (VM38CD-HAL): Sndata DGROUP Map, 43B3 R/W & PC-98 HAL Thunks =="
check "VM38CD-HAL Sndata -> 556F/DGROUP"    "\[VM38CD-HAL\] sndata_map date=1180/9 yoichi_skl=0x10 lead=[1-9][0-9]*" --vm38cd-hal-selftest
check "VM38CD-HAL 43B3 castle R/W & sync"  "\[VM38CD-HAL\] castle_rw adj=1/0 gold=[1-9][0-9]* trn=100 mor=999" --vm38cd-hal-selftest
check "VM38CD-HAL live 26FEE off Sndata"   "\[VM38CD-HAL\] live_26fee st=OK/OK low=0 hi=[01]" --vm38cd-hal-selftest
check "VM38CD-HAL video/input/OPL2 SE"     "\[VM38CD-HAL\] pc98_hal vid=3 inp=2 aud=2 keys=0x0D/0x1B bgm=5 peak=[1-9][0-9]*" --vm38cd-hal-selftest
check "VM38CD-HAL selftest summary"        "\[VM38CD-HAL-SELFTEST\] ALL PASS" --vm38cd-hal-selftest


echo "== sub-task 42 (VM38CD-RUN): Live Main.exe Turn/Events & Battle Runners =="
check "VM38CD-RUN 50/50 turn/strat/AI OK (0 unhand)" "\[VM38CD-TURN\] summary ran=50 ok=50 total_steps=[1-9][0-9]* native_calls=[1-9][0-9]* unhandled=0" --run-vm38cd-turn
check "VM38CD-RUN turn 0 unhandled CS:IP"          "\[VM38CD\] Unhandled native CS:IP: 0 \(all calls resolved\)" --run-vm38cd-turn
check "VM38CD-RUN 30/30 battle/AI P-Code OK (0 unh)" "\[VM38CD-BATTLE\] summary ran=30 ok=30 total_steps=[1-9][0-9]* native_calls=[1-9][0-9]* unhandled=0" --run-vm38cd-battle
check "VM38CD-RUN battle 0 unhandled CS:IP"        "\[VM38CD\] Unhandled native CS:IP: 0 \(all calls resolved\)" --run-vm38cd-battle


echo "== sub-task 43 (VM38CD-SDL): Interactive SDL2 Window Mode (3B1A:* UI & 0EFC Input) =="
check "VM38CD-SDL 3B1A CRect/CBox -> hal_video"  "\[VM38CD-SDL\] ui_3b1a ok=1 boxes=[1-9][0-9]* texts=[1-9][0-9]* fb_px=[1-9][0-9]*" --vm38cd-sdl-selftest
check "VM38CD-SDL 0EFC -> InputState keys/xy"    "\[VM38CD-SDL\] input_0efc ok=1 cr=0x0D esc=0x1B up=0x0B xy=320,200" --vm38cd-sdl-selftest
check "VM38CD-SDL live P-Code 3/3 (0 unhandled)" "\[VM38CD-SDL\] live_pcode ok=3/3 vid=[1-9][0-9]* inp=[1-9][0-9]* boxes=[1-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Mainmap.gp 1696x360 & 39 castles" "\[VM38CD-SDL\] japan_map ok=1 size=1696x360 castles=39 drawn=[1-9][0-9]* map_px=[1-9][0-9]*" --vm38cd-sdl-selftest
check "VM38CD-SDL Castle Domestic/March menu 6/6"    "\[VM38CD-SDL\] castle_cmd ok=6/6 cid=0 tgt=[0-9]+ steps=[1-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Target cycle & Battle modal/siege" "\[VM38CD-SDL\] battle_modal ok=1 tgts=[1-9][0-9]* turns=[1-9][0-9]* finished=1 res=(WIN|LOSE|RET) steps=[1-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Formation counter & Fire/Agitate"  "\[VM38CD-SDL\] battle_tactics ok=1 form_adv=1 fire_dmg=[1-9][0-9]* agit_drop=[1-9][0-9]* skills=[2-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Main.exe P-Code casualty takeover" "\[VM38CD-SDL\] battle_vm_takeover ok=1 takeovers=[1-9][0-9]* vm_loss=[1-9][0-9]* vm_mor=[1-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Officer Personnel/Reward 3/3"    "\[VM38CD-SDL\] officer_panel ok=3/3 cid=0 noff=[1-9][0-9]* steps=[1-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 72076B VM Save/Load round-trip"  "\[VM38CD-SDL\] vm_saveload ok=1 bytes=72076 hash=0x[0-9A-F]{8} match=1" --vm38cd-sdl-selftest
check "VM38CD-SDL Kaodata.gp 128x160 portrait"     "\[VM38CD-SDL\] kao_portrait ok=1 oid=[0-9]+ size=128x160 px=[1-9][0-9]*" --vm38cd-sdl-selftest
check "VM38CD-SDL 4-Scenario & OPL2 BGM routing"   "\[VM38CD-SDL\] sc_bgm_switch ok=1 scenarios=4/4 bgm_tracks=26 scenes=3/3" --vm38cd-sdl-selftest
check "VM38CD-SDL 0xDE SWITCH_W & CFile::Open"   "\[VM38CD-SDL\] title_savedata_switch ok=1 switch_hits=[1-9][0-9]* used_slots=[1-9][0-9]* loaded=1183/01 steps=[1-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL DOS Savedata.gp slot import"   "\[DOS\] import slot=1 date=1183/1 scenario=0 leader=0 faction=0 castle=30" --vm38cd-sdl-selftest
check "VM38CD-SDL 18A6:* New Game & Player Clan" "\[VM38CD-SDL\] newgame_18a6_faction ok=1 pcode=4/4 sc=2 yr=1183 fid=2 home=[0-9]+ plyr=1 steps=[1-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL User Savedata.gp disk write"   "\[VM38CD-SDL\] user_savedata_write ok=1 slot=4 used=4/10 reload=1183/06 cfile_hdr=1183/06 steps=[1-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL AI monthly turn (player skip)" "\[VM38CD-SDL\] ai_turn_player_skip ok=1 fid=2 ai_clans=[2-9][0-9]* ai_acts=[2-9][0-9]* dom=[1-9][0-9]* atk=[0-9]+ cap=[0-9]+ date=1183/07 steps=[1-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Historical Event Mainevt.gp CG" "\[VM38CD-SDL\] event_cg_pcode ok=1 ev=0 blk=0 cg=160x128 eff_p=[0-9]+ steps=[1-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Imperial Court & Diplomacy 4/4" "\[VM38CD-SDL\] court_diplo_pcode ok=1 actions=4/4 prest=[1-9][0-9]* rank=[1-9][0-9]* rel=([6-9][0-9]|100) steps=[1-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Resident Main.exe loop (3B1A:0EFC yield + 0xDE SWITCH_W)" "\[VM38CD-SDL\] resident_0efc_switch ok=1 entry=0x1E070 depth=[4-9] yields=[5-9][0-9]* resumes=4 idle_d=0 sw=[5-9][0-9]* steps=[1-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Native JIS.FNT + zh_hans_table bilingual UI" "\[VM38CD-SDL\] bilingual_jis_zh ok=1 enc=6/6 zh_map=[0-9]* zh_tbl=2097" --vm38cd-sdl-selftest
check "VM38CD-SDL Resident 0x1E0B5 0xDE SWITCH_W real branches & 3B1A VRAM replay" "\[VM38CD-SDL\] resident_real_branch_ui ok=1 choices=3/3 st=YIELD/OK/YIELD steps=[1-9][0-9]*/[1-9][0-9]*/[1-9][0-9]* ui_ops=[1-9][0-9]* replay=[1-9][0-9]* unhandled=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x1E070 2nd-level submenu chains to OK & Map Sync" "\[VM38CD-SDL\] resident_submenu_chains ok=1 ng=OK\(4,[1-9][0-9]*st,ui=[1-9][0-9]*,unh=0\) sync=sc2/1184/f[0-9]+/c[0-9]+ ld=OK\([1-9][0-9]*st,ui=[1-9][0-9]*,unh=0\)" --vm38cd-sdl-selftest
check "VM38CD-SDL Seamless 0x1E070 -> 0x1EF7C Player Command Loop (18A6:616C -> 1055:5DF8)" "\[VM38CD-SDL\] resident_mainmap_handoff ok=1 chain=0x1E070->0x1EF7C sc=2 st=YIELD efc=1 idle_d=0 depth=[3-9] res=2 mouse=320,200->160,120 steps=[1-9][0-9]* ui=([6-9]|[1-9][0-9]+) unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x1EF7C Mouse Click Coordinate Routing (DS:08AC/08AE)" "\[VM38CD-SDL\] resident_mainmap_handoff ok=1 .*mouse=320,200->160,120.*unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 18A6:616C Direct Map-Click Castle Select & Domestic/Military Submenu" "\[VM38CD-SDL\] resident_strat_click_submenu ok=1 hit=c0@[0-9]+,[0-9]+ ds91ae=0 sub=4/4 parked=1 end_st=YIELD steps=[1-9][0-9]* unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Authentic Message.gp LS11 Stream Decode (28FD:3A80/3950/3CF2 -> DS:158A)" "\[VM38CD-SDL\] message_gp_stream_decode ok=1 st=OK/OK ret=0x158A/0x158A len=[1-9][0-9]*/[1-9][0-9]* bytes=[1-9][0-9]* total_rd=[1-9][0-9]* unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x1EF7C Military Sortie -> 0x214E8 Battle Resident Loop & Return" "\[VM38CD-SDL\] resident_strat_battle_handoff ok=1 src=c[0-9]+ tgt=c[0-9]+ phase=0x214E8:OK turns=[1-9][0-9]* res=(WIN|LOSE|RET) ret_st=YIELD efc=1 steps=[1-9][0-9]* unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 28FD:3C7C Dynamic Control-Code Formatting (Castle/Officer/Num)" "\[VM38CD-SDL\] message_gp_dynamic_fmt ok=1 cas=1 off=1 num=1 clean=1 subs=[7-9][0-9]* lens=[1-9][0-9]*/[1-9][0-9]*/[1-9][0-9]*/[1-9][0-9]* unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL AI Monthly Invasion -> 0x214E8 Battle Loop & Message.gp Report" "\[VM38CD-SDL\] ai_invasion_battle_handoff ok=1 src=c[0-9]+ tgt=c[0-9]+ def=1 phase=0x214E8:OK clash=1 rep=1 turns=[1-9][0-9]* res=(FALL|HELD) ret_st=YIELD efc=1 steps=[1-9][0-9]* unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x1EF7C Historical Event (Mainevt.gp + Message.gp) & Savedata.gp Round-Trip" "\[VM38CD-SDL\] resident_event_savedata_loop ok=1 ev=1 cg=1 msg=1 sv=1 ld=1 ret_st=YIELD efc=1 ds91ae=[0-9]+ unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x1EF7C Officer Personnel & Imperial Court/Diplomacy Submenu Round-Trip" "\[VM38CD-SDL\] resident_court_officer_loop ok=1 off=1 crt=1 dip=1 msg=1 ret_st=YIELD efc=1 ds91ae=0 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Resident Loop OPL2 BGM Routing (Seasons/Event/Court/Battle/Win/Lose)" "\[VM38CD-SDL\] resident_bgm_routing ok=1 seasons=4/4 ev=6 crt=4 bat=8 win=12 lose=13 dedup=1 se=1 peak=[1-9][0-9]*" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x1EF7C Campaign Ending (Unification/Defeat) -> Edmusic.gp T24/T25 -> 0x1E070" "\[VM38CD-SDL\] resident_ending_loop ok=1 unif=1 var=[A-Za-z_]+ trk_u=24 def=1 trk_d=25 cg=128x128 peak=[1-9][0-9]* ret_0x1e070=YIELD unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 9-bit P-Code Strategic/Battle Events & CampaignChronicle in 0x1EF7C" "\[VM38CD-SDL\] resident_pcode_events_chronicle ok=1 strat_bit=0x0001 bat_bit=0x0100 mor=70->100 msg=1 entries=3 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL CampaignChronicle Sidecar Sync with saves/Savedata.gp" "\[VM38CD-SDL\] resident_chronicle_savedata_sync ok=1 sv=1 ld=1 match=3/3 fb=1 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x1EF7C Officer Personnel Treasure/Heirloom Bestowal & Confiscation" "\[VM38CD-SDL\] resident_officer_treasure ok=1 item=[0-9]+ oid=[0-9]+ bonus=[1-9][0-9]* conf=1 msg=1 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL TreasureState Persistence, Clan-Elimination Seizure & Mainitem.gp 64x64" "\[VM38CD-SDL\] resident_treasure_seize_persist ok=1 seized=[1-9][0-9]* sv=1 ld=1 match=19/19 fb=1 icon=64x64 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x214E8 Treasure/Famous Horse Battle, Duel & Safe Retreat Modifiers" "\[VM38CD-SDL\] resident_treasure_battle_duel_mod ok=1 chg=[1-9][0-9]*>[1-9][0-9]* duel_w=\+[1-9][0-9]* duel_d=[1-9][0-9]*>[1-9][0-9]* ret=[1-9][0-9]*->0 war_rest=1 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x214E8 Interactive Duel Close-Up (Hkumi/Hikback/Hikuchi 4-Branch + BGM T10->T8)" "\[VM38CD-SDL\] resident_duel_closeup_branches ok=1 hkumi=[1-9][0-9]*x[1-9][0-9]* hikback=[1-9][0-9]*x[1-9][0-9]* frames=[3-9][0-9]*\([0-9]+,[0-9]+,[0-9]+,[0-9]+\) ex=[2-3] win=[01] war_rest=1 bgm=10->8 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x214E8 Post-Siege Prisoner Disposition (Recruit/Release/Execute + Chronicle)" "\[VM38CD-SDL\] resident_prisoner_disposition ok=1 ref=1 rec=1 prest=110->95 chron=3 msg=1 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x214E8 Three-Stage Siege Progression (Outer/Gate/Keep SE, Message.gp & Gauge)" "\[VM38CD-SDL\] resident_siege_three_stage_hud ok=1 trans=2 se=1->4 mor=\+10 msg=1 chron=2 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x1EF7C Real-Time Army March & Naval Route Visualization on Mainmap.gp" "\[VM38CD-SDL\] resident_map_march_naval_routes ok=1 land=[1-9][0-9]* naval=[1-9][0-9]* drawn=[3-9][0-9]* moved=1 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x214E8 Naval Route Sea-Battle Terrain, Taira Suigun +20% & Fire-Ship HUD" "\[VM38CD-SDL\] resident_naval_battle_handoff ok=1 bg=3 units=12 mor=70->80 chg=[1-9][0-9]*>[1-9][0-9]* fship=[1-9][0-9]* ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x214E8 Naval Fleet Composition (Sekibune/Atakebune/Kohaya) & Tidal Cycle" "\[VM38CD-SDL\] resident_naval_fleet_tide_mod ok=1 tri=3/3 flt_chg=[1-9][0-9]*>[1-9][0-9]* koh_fs=[1-9][0-9]*>[1-9][0-9]* tide_chg=[1-9][0-9]*>[1-9][0-9]* tide_aloss=[0-9]+<[1-9][0-9]* shifts=2 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL 0x214E8 Historical Naval Battles (Dan-no-ura/Yashima/Mizushima) & OPL2 BGM T9/T11" "\[VM38CD-SDL\] resident_hist_naval_events_bgm ok=1 dan=T9 sea=T11 land=T8 evts=3 mor=[0-9]+->[0-9]+ cg=128x128 peak=[1-9][0-9]* chron=3 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Decompiled Open.exe (4-Act) & End.exe (6-Act/3-Variant/Logo.gp) Storyboard" "\[VM38CD-SDL\] resident_open_end_storyboard ok=1 open=41p/4a/nz=[1-9][0-9]* end=14p/6a/logo=1/var=1/lnz=[1-9][0-9]* ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Decompiled Fmdrv.com OPL2 Driver (0xF0 Atten, 5-Wave LFO, 0xF7 Porta, Fade)" "\[VM38CD-SDL\] resident_fmdrv_lfo_porta_fade ok=1 lfo=[1-9][0-9]* porta=[1-9][0-9]* peak=[1-9][0-9]* fade=1\(127\) ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Decompiled Genpei.com Shell & Grpdrv.exe INT 18h Parity" "\[VM38CD-SDL\] resident_genpei_shell_grpdrv ok=1 paths=3/3 toggle=2 remap=16/16 clip=0,0,639,479 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL Wave 20 All 29 Former th_ui_noop_void HAL Thunks Replaced" "\[VM38CD-SDL\] resident_hal_real_thunks ok=1 sorted=1 scroll=18,6 loads=7/7 ui_ops=[1-9][0-9]* ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL V40 Bit-Exact Main.exe mod07..mod10 AI & Diplomacy/Raid Formulas" "\[VM38CD-SDL\] resident_mod07_10_pcode_formulas ok=1 comp=1 ap=9/6 war_rel=50 inh=100 raid_g=(7[0-9]{2}|8[0-5][0-9]) raid_rel=40 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL V41 Mainobj.gp (63x 24x32) & Mainstl.gp (13-blk) Resident Render" "\[VM38CD-SDL\] resident_mainobj_mainstl_render ok=1 obj_tiles=63 obj_drawn=[3-9][0-9]* obj_px=[1-9][0-9]* stl_blks=13 pillar=64x152 banner=520x168 stl_px=[1-9][0-9]* ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL V42 Bit-Exact Main.exe mod11..mod15 Battle & Domestic Formulas" "\[VM38CD-SDL\] resident_mod11_15_pcode_formulas ok=1 strat=38 ret=1/0 avg=131 pow=120 aslt=42 eleg=2 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL V43 Bit-Exact Main.exe mod16..mod20 Economy, Dev & Officer Formulas" "\[VM38CD-SDL\] resident_mod16_20_pcode_formulas ok=1 quota=8 g2r=300 r2g=150 dev=9 qual=3/3 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL V44 Bit-Exact Main.exe mod21..mod26 Final Module Formulas" "\[VM38CD-SDL\] resident_mod21_26_pcode_formulas ok=1 tiles=42\(7x6\) fmt=1185 sub=[1-5] rout=1 allow=4 dma=16 ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL V45 Live V40-V44 Formula Integration in AI/Turn/Kassen Loops" "\[VM38CD-SDL\] resident_v40_44_live_integration ok=1 dom75=[1-9][0-9]* cmdq=[0-9]+ wardip=[0-9]+ cyc=[1-9][0-9]* kcmd=[1-9][0-9]* gstep=[1-9][0-9]* ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL V88 1:1 Pure-C Decomp Batch 1-43 (2118/2118 VM Oracle Bit-Exact, 100.00%, ALL 27/27 at 100%)" "\[VM38CD-SDL\] resident_v46_pcode_1to1_oracle ok=1 pass=2118/2118 fail=0 inst=2118 first_fail=none\(vm=0,c=0\) ret_st=YIELD efc=1 unh=0" --vm38cd-sdl-selftest
check "VM38CD-SDL selftest summary"              "\[VM38CD-SDL-SELFTEST\] ALL PASS" --vm38cd-sdl-selftest


echo "== sub-task 44 (VM38CD-CAMPAIGN): Top-Level 6-Phase Main.exe Campaign Loop =="
check "VM38CD-CAMPAIGN 6-month 180/180 OK (0 unh)" "\[VM38CD-CAMPAIGN\] summary months=6/6 end_date=1181/3 pcode_ok=180/180 total_steps=[1-9][0-9]* native_calls=[1-9][0-9]* sc_sync=1 unhandled=0" --run-vm38cd-campaign 6
check "VM38CD-CAMPAIGN live Sndata army census"   "\[VM38CD-CAMPAIGN\] Starting 6-month Main\.exe 38CD campaign \(1180/9, clans=15, troops=196500\)" --run-vm38cd-campaign 6
check "VM38CD-CAMPAIGN 0 unhandled CS:IP"        "\[VM38CD\] Unhandled native CS:IP: 0 \(all calls resolved\)" --run-vm38cd-campaign 6

echo "== sub-task 45 (VM38CD-NATIVE): Pure Native C Default Mode & Standalone Verification Guard =="
check "VM38CD-NATIVE pure-C default smoke (0 interp)" "\[VM38CD-NATIVE-SMOKE\] ok=1 mode=NATIVE_ONLY interp_compiled=[01] guard=1 inst=2118 ran=10/10 native_hits=[1-9][0-9]* interp_hits=0 unh=0" --vm38cd-native-smoke
check "VM38CD-TURN default pure-C (0 interp)"        "\[VM38CD-TURN\] summary ran=50 ok=50 total_steps=[1-9][0-9]* native_calls=[1-9][0-9]* unhandled=0 mode=NATIVE_ONLY interp_hits=0" --run-vm38cd-turn
check "VM38CD-BATTLE default pure-C (0 interp)"      "\[VM38CD-BATTLE\] summary ran=30 ok=30 total_steps=[1-9][0-9]* native_calls=[1-9][0-9]* unhandled=0 mode=NATIVE_ONLY interp_hits=0" --run-vm38cd-battle
check "VM38CD-TURN standalone --vm38cd-verify mode"  "\[VM38CD-TURN\] summary ran=50 ok=50 total_steps=[1-9][0-9]* native_calls=[1-9][0-9]* unhandled=0 mode=VERIFY_INTERP interp_hits=[1-9][0-9]*" --run-vm38cd-turn --vm38cd-verify

echo "-------------------------------------------------------------------"
printf 'TOTAL %d checks: %d passed, %d failed\n' "$((pass + fail))" "$pass" "$fail"
[ "$fail" -eq 0 ]
