# WilderLands I (`WLD.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + Worldgroup 3.x NT).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | WilderLands I |
| **DLL / Binary ID(s)** | `WLD.DLL` |
| **Version(s)** | MBBS 6.x (DOS) + Worldgroup 3.x NT Port |
| **DOS Platform** | Yes (BC++ 3.1 NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32, Worldgroup 3.x NT port) |
| **DOS Byte-Exact** | Tier 1 — Whole-DLL Exact (`cmp -s` exit 0, SHA-256 `08649262144cfc9a5dde555e56cea5e6a04ebfd7eadc73eb9461f4611c56dbbb`) |
| **NT Byte-Exact** | N/A (new Worldgroup 3.x NT port; exports `_init__wilder`) |
| **Humanization** | Full (Paladine-polished) |
| **Source Unification** | Unified single-source (`dos/` + `nt/` compatibility bridge via `#ifdef GCWINNT`) |
| **Support Utilities** | None |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS + NT)
python3 build.py --target dos    # DOS byte-exact build & verify only (or BUILD_TARGET=dos)
python3 build.py --target nt     # Worldgroup 3.x NT DLL build only (or BUILD_TARGET=nt)
```

For native Windows builds of the NT DLL, run `nt\BUILD.BAT` with `BC5` and `WGDEV` set to your Borland C++ 5.0 and Worldgroup 3.x SDK directories. For cross-platform Linux builds via Wine, set `RETRO_WORKSPACE` (or `BC5`, `WG3_INC`, `WG3_LIB`).

See `RELEASE_NOTES.md` for Worldgroup 3.x NT port details and drop-in installation notes. Original per-target handoff and recovery notes are preserved in `dos/`.

## Preservation & Rights Disclaimer

I claim **no ownership, copyright, or rights of any kind** over this software or this reconstructed source code. All rights remain with the original author(s) and rights holder(s).

This full decompilation is shared solely for historical preservation, education, bug fixing, and keeping decades-old software running on modern systems where the original source code is no longer publicly available. With modern LLMs, anyone can already decompile legacy binaries like this on their own—by sharing the finished reconstruction, I hope to save others from repeating the exact same compute-heavy experiments, wasting time, money, and electricity, and driving up power and GPU prices for everyone else.

- **If you are the original rights holder and lost your source code:** You are completely free to take this reconstruction and make it your own.
- **If you are the original rights holder and do not want this code hosted here:** Please contact me and I will gladly remove the reconstructed source code right away. If removed, I will replace it with a deterministic decompiler and script pipeline so that anyone who already owns an original binary can regenerate the code locally without needing an LLM—avoiding the wasted power, money, time, and hardware/energy cost of repeating the work.
