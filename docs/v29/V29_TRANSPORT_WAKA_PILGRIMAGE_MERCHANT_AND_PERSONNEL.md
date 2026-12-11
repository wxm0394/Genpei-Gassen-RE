# V29: `Main.exe` 1:1 Subsystem Verification — Transport, Waka Banquet, Pilgrimage, Merchant Treasure & Personnel

## 1. Overview

V29 verifies and integrates five additional strategic/court subsystems from `games/yphz/Main.exe` (`0x51563..0x51f90`) into `treasure.h/.c`, `turn.h/.c`, and `main.c`:

1. **Logistics Transport (`輸送`, `Main.exe @ 0x51a8f`)**:
   - `turn_transport_supplies()` transfers gold, rice, and/or troops across adjacent friendly castles (`conns[]`), enforcing source stock bounds and destination treasury caps (`castle_set_gold_bounded()`).
2. **Waka Poetry Banquet (`歌会を開く`, `Main.exe @ 0x51b01`, `0x51f90`, `優雅`/`和歌` `0x5140d..0x51417`)**:
   - `turn_hold_waka_banquet()` spends `200G`, uses acting officer's elegance (`(charm + intel) / 2`) to raise loyalty of all stationed friendly officers, improves adjacent clan relations (`+4`), and raises court prestige/rank.
3. **Shrine Pilgrimage (`参拝`, `Main.exe @ 0x51ad4`, `菩提`/`加護` `0x4ee74..0x4ee79`)**:
   - `turn_shrine_pilgrimage()` spends `150G`, boosts castle morale (`+6`), adds `+3` turns to `TurnState::blessing_turns` (capped at 12), and grants `+15` court prestige.
4. **Merchant Treasure Trade & Confiscation (`商人`/`珍宝`/`宝物没収`, `Main.exe @ 0x5156c`, `0x51a71..0x51a7b`, `0x51ba3..0x51bb0`)**:
   - Added `treasure_price(item)` and `treasure_confiscate(tr, sc, item, faction)` (`宝物没収`, returns heirloom to vault and deducts `-12` officer loyalty).
   - Added `turn_merchant_treasure()` supporting buying unowned/foreign market heirlooms at `treasure_price()` and selling ungranted vault heirlooms at `70%` market value.
5. **Personnel Management (`任命` / `解雇`, `Main.exe @ 0x51ac0`, `0x51aca`, `0x51b52..0x51b5c`)**:
   - Added `turn_appoint_lord()` (reassigns `lord_officer_id` to a stationed friendly officer, `+10` loyalty) and `turn_dismiss_officer()` (dismisses a non-lord officer to ronin `faction_id = -1`).

## 2. Verification

- Build: `make clean && make -j$(nproc)` (`-Wall -Wextra -O2`, **0 warnings** across all 22 `.c` files).
- `./bin/yphz_engine --v29-selftest`:
  - `[V29] transport ok=1 rice+500 troops+150`
  - `[V29] waka_banquet ok=1 prestige=0->20`
  - `[V29] pilgrimage ok=1 blessing=3 morale+6`
  - `[V29] merchant item=1 price=860 buy=1 conf=1 sell+602G`
  - `[V29] personnel appoint=1 dismiss=1 new_lord=14`
  - `[V29-SELFTEST] ALL PASS`
- Full regression suite (`tools/run_regression.sh`): **163/163 PASS**.
