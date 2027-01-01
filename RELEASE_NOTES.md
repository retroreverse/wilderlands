# WilderLands I (`WLD.DLL`) — Worldgroup 3.x NT Port Release Notes

## Overview

This release provides a native 32-bit **Worldgroup 3.x NT** port of **WilderLands I** (`WLD.DLL`), built from the whole-DLL byte-exact DOS reconstruction using **Borland C++ 5.0** (`BCC32` + `TLINK32`) while preserving 100% byte-exact DOS builds (`cmp -s` exit `0`).

## Changelog (Worldgroup 3.x NT Port)

- **Native 32-bit NT DLL (`WLD.DLL`):** Built with Borland C++ 5.0 (`BCC32` / `TLINK32`) against Worldgroup 3.x NT SDK headers and import libraries (`wgserver.lib`, `galgsbl.lib`, `galme.lib`), exporting `_init__wilder`.
- **Exact Packed Data & Btrieve Compatibility:** Preserves exact 1-byte struct packing (`-a1`) and 16-bit integer widths for the 315-byte (`0x13B`) on-disk Btrieve player record (`WLDUSER.DAT`), 62-byte room table (`D04.C`, verified contiguous at exact original offsets), 30-byte item catalog, and monster/command tables.
- **Worldgroup 3.x NT ABI & DFA Bridge (`nt/wg3_compat.c`):**
  - Bridges the packed module descriptor into Worldgroup 3.x NT's `-a4`-aligned `struct module` with 32-bit `GBOOL` return wrappers for `lonrou` and `sttrou`.
  - Routes MajorBBS 6.x Btrieve calls (`opnbtv`, `setbtv`, `clsbtv`, `insbtv`, `updbtv`, `delbtv`, `obtbtv`, `getbtv`) through Worldgroup 3.x NT's DFA layer (`dfaOpen`, `dfaSetBlk`, `dfaClose`, `dfaInsert`, `dfaUpdate`, `dfaDelete`, `dfaAcqLock`, `dfaGetLock`) with NULL-safe scratch buffering.
  - Verifies WG3 NT `struct user` (`flags` at `+0x00`, 32-bit `substt` at `+0x1C`) and `struct usracc` (`userid` at `+0x00`, `sex` at `+0xD5`) offsets at compile time and uses `uacoff()` for account lookups.
  - Provides a MajorBBS 6.x-compatible `zonkhl()` helper for player name sanitization.
- **256-Line Safety & Flat 32-Bit Pointer Fixes:**
  - Widens online player table allocation/zeroing (`nterms * 315`) to 32-bit unsigned arithmetic so 256-line Worldgroup 3.x servers (`80,640` bytes) never truncate at 64 KB.
  - Updates room/item pointer serialization (`count_player_item_weight` / `count_location_items`), binary command search (`lookup_command`), `MK_FP`/`FP_SEG`/`FP_OFF` macros, and `capitalize_command_text` for flat 32-bit Win32 virtual addresses.
- **Fresh NT Message Catalog (`WLDMSG.MCV`):** Recompiled from `WLDMSG.MSG` using Worldgroup 3.x NT `WGSMSX.EXE`.

## Drop-In Installation (Worldgroup 3.x NT)

1. Extract all runtime files from `wilderlands-nt-port-nt.zip` into your Worldgroup 3.x NT directory (`WGSERV`).
2. Ensure `WLDUSER.DAT` is created from `WLDUSER.VIR` / `WLDUSER.BCR` if not already present.
3. Add `WLD` via Worldgroup Configuration / Menuing System (`WLD.MDF`) and restart Worldgroup.

## Asset Manifest (Built vs. Copied)

| File | Status | Source / Notes |
|---|---|---|
| `WLD.DLL` | **Built** | Freshly compiled 32-bit Worldgroup 3.x NT DLL (`BCC32 5.0` + `TLINK32`, exports `_init__wilder`) |
| `WLDMSG.MCV` | **Built** | Freshly compiled from `WLDMSG.MSG` using Worldgroup 3.x NT `WGSMSX.EXE` |
| `WLDMSG.MSG` | **Copied** | Original historical message catalog source (unaltered) |
| `WLD.MDF` | **Copied** | Original module definition file (unaltered) |
| `WLDUSER.BCR` | **Copied** | Original Btrieve database specification (unaltered) |
| `WLDUSER.VIR` | **Copied** | Original virgin Btrieve player database (unaltered) |
| `WLDREAD.ME` | **Copied** | Original WilderLands documentation (unaltered) |
| `RELEASE_NOTES.md` | **Built** | Release notes and asset manifest |
