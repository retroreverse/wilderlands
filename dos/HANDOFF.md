# WilderLands whole-DLL humanization

All changes are confined to `reconstructions/wilderlands-decomp/build/whole-dll`.
No upstream sources, reference assets, registration material, or Git history were changed.

## Build and verification

Run from this directory:

```sh
python3 build.py
python3 verify.py
```

`verify.py` deletes generated `Wnn.C`, `Dnn.C`, `Dnn.H`, OBJ, DLL, and MAP files,
runs the seven regression tests, invokes `python3 build.py`, audits active sources,
runs `compare.py` and `fdiff.py`, and finally runs `cmp -s` against the reference.
`build.py` now fails if the linked whole DLL differs from the reference.

Reference (read only):
`/home/retroreverse/agent/dedos/rmbbs/oracle/byo-modules/wilderlands/dos/WLDRLNDS/wld.dll`

Output:
`/home/retroreverse/agent/dedos/reconstructions/wilderlands-decomp/build/whole-dll/WLD.DLL`

Both baseline and final full clean builds:

- Build exit: **0**; DOSBox exit: **0**; TLINK exit: **0**.
- Compiler warnings: **0**; compiler/linker errors: **0**.
- Whole-DLL `cmp -s` exit: **0**.
- Size: **192154 bytes**.
- SHA-256: **08649262144cfc9a5dde555e56cea5e6a04ebfd7eadc73eb9461f4611c56dbbb**.
- `fdiff.py`: **0 of 271 functions differ in size or bytes**.
- `compare.py`: all seven segments, relocation sets, header, names, imports, and entries match.

The final reproducible clean-run transcript is `FINAL-VERIFY.txt`.

## Persistent presentation changes

`prepare.py` invokes `humanize.py` after generation and export-definition creation.
`names.json` supplies 1884 explicit identifier mappings, including 1123 distinct
previously address-named data/type identifiers, all 271 functions, and their typed
shard views. Command, item, monster, and location catalog relationships and runtime
consumers ground the names. Embedded catalog strings supply readable text labels;
address suffixes distinguish duplicate strings without merging their storage.
`function_names.json` records the reviewed runtime helper names.

Every function has an author-voice block ending in `Original address: SS:OOOO.`.
The repeated state test and constant-false cleanup loop carry `(sic)` explanations.
Every field of every structure in `D03.H` has its measured 16-bit `+0xNN` offset.
There were no `unk_0xNN` members to refine. Inferred `fNN` fields retain their
measured types and positions where individual gameplay meanings remain unestablished.

The pass preserves literals, character constants, operations, control flow, compiler
options, declaration order, storage, and linker ordering. A token-level assertion on
each generation rejects changes beyond identifier substitution and comments.
Names fit within 30 characters and are checked for collisions under Borland's
identifier significance limit. Export aliases are renamed with DOS CRLF preserved.

For intentional manifest regeneration after changing catalog inference rules:

```sh
python3 prepare.py --raw
python3 make_names.py
python3 prepare.py
python3 verify.py
```

`--raw` is an analysis input for manifest regeneration; normal builds always apply
and audit the humanized names.

## Placeholder counts

Counts cover active built sources and their generated declarations, including
struct tags and repeated references. `baseline-counts.json` preserves baseline counts.

| File | Before occurrences | After occurrences |
| --- | ---: | ---: |
| W02.C | 1915 | 0 |
| D03.C | 1163 | 0 |
| D03.H | 682 | 0 |
| D04.C | 1724 | 0 |
| Total | **5484** | **0** |

The baseline count differs from the approximate task estimate. These are measured
`dNN_*` occurrences; `s_*`, `g_*`, `sub_*`, `loc_*`, `arg1`, `arg2`, and `goto`
already had zero occurrences and remain zero in active built sources.
No inline assembly, `__emit__`, post-link patching, or runs of three hex bytes were
introduced. The active-source audit checks these conditions without displaying data.

## Verification gaps closed

The original build checked linker success without requiring whole-file identity;
it now rejects a mismatching DLL. `fdiff.py` previously printed discrepancies but
returned success; it now returns nonzero for mismatching or missing functions.
Regression tests cover matching, mismatching, and missing functions, identifier
collisions, lexical boundaries, preservation of literals inside preprocessor lines,
and the distinction between comment edits and operation edits.

`verify_sources.py` audits the complete active source set for placeholders,
forbidden constructs, function-comment coverage, header field offsets, and Borland
identifier limits. This prevents a clean rebuild from silently restoring placeholders.

## Pruning

No pre-existing stale backup or snapshot files were present, so none were pruned.
An exploratory report created during this work was removed after checking that
build/verification scripts contained no references to it. All generator and binary
comparison utilities remain available.
