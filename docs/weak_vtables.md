# Weak vtables, RTTI and the REL link

Many units had every function at 100% but still failed the checksum. The suspected
cause was the duplicate weak vtables (and RTTI) our objects emit. This page records
what mwld and MWCC actually do with them (batch 50, 2026-12-03), so nobody has to
test it again.

## How mwld treats weak data

mwld **does** drop a duplicate weak data object, as long as both of these hold:

1. **Another object defines the same name.** The original split objects define their
   symbols under the names in `symbols.txt`. A weak `__vt__X` copy in our object is
   dropped only if some other linked object defines `__vt__X`, whether strong or weak,
   and whether it comes earlier or later in the link. If the original copy is still an
   `lbl_*` label, ours stays in the REL and the checksum fails.
2. **Our object doesn't pool its .data.** GC/1.3 objects address their local .data
   through a `...data.0` section symbol (`pool_data` is on by default), and mwld never
   removes anything from such a section. The duplicate's name goes, but its bytes stay.
   GC/1.3.2, 2.0 and 2.6 objects don't pool their .data, so the duplicate is removed
   cleanly. For GC/1.3, `#pragma pool_data off`, even placed at the end of the TU,
   also lets the duplicate be removed.

Weak functions are dropped the same way. RTTI (`__RTTI__X`, the name strings and the
base lists) is local, so every TU keeps its own copy, and the original objects have
those copies too.

Test harnesses:

- `build/scratch/lk_weakdata/run2.sh` (`CV=` compiler, `RTTI=on|off`): two compiled
  objects.
- `build/scratch/lk_weakdata/run3.sh` (`CV=`, `ORDER=ba`): an assembled strong copy
  (like a NonMatching unit's split object) plus a compiled weak copy.

Batch 43's conclusion that mwld keeps duplicate weak data came from the GC/1.3 case
alone.

**Checking a unit:** `build/scratch/weakdata.py <mod/Unit>...` lists the weak data
symbols our object defines and whether `symbols.txt` names them. When a copy is
unnamed, find the original by its contents (for a vtable, grep the split asm for
`.4byte __dt__X`) and rename the label in `symbols.txt`.

## Where MWCC emits a vtable

The **key function** is the first virtual function declared *without* `inline` that
isn't pure. Pure virtuals never count, even when they come first.

- **When a TU defines the key function out of line**, the vtable is strong in that TU.
  A weak copy of the class's inline dtor goes with it.
- **When the class has no key function**, the vtable is weak in every TU that needs
  its address (a ctor, or an inlined dtor). The first copy in link order survives.
- **A key function that is only ever defined `inline`** (declared without `inline` in
  the class, then defined with `inline` after it in the header) has no out-of-line
  definition anywhere. So no TU gets the vtable strong: it's weak wherever it's used.
  The other virtuals can still be defined out of line in some TU without pulling the
  vtable or the dtor into that TU. Derived dtors still inline it.

Test TUs are in `build/scratch/vt/`. `gen.py` writes h1–h14 (key-function placement)
and `gen2.py` writes r1–r11 (RTTI order). `run.sh` prints each object's symbols and
their bindings, and `dord.sh` prints the .data order.

| test | shape | vtable in this TU |
|---|---|---|
| h1 | inline dtor, `V0C` declared plainly, defined here | strong, plus a weak dtor |
| h2, h11 | `V0C` inline | none (only a weak `V0C` if it's called) |
| **h3** | **dtor declared plainly, defined `inline` after the class; `V0C` defined here** | **none; `V0C` global** |
| h4, h5, h12 | `V0C` defined after its use, after a pure virtual, or const | strong |
| h7 | a later non-inline virtual left undefined | strong (the first one is the key) |
| h10 | `#pragma always_import` around the class | strong (no effect) |
| h13 | h3 shape, a derived class constructed here | weak |
| h14 | h3 shape, a derived dtor defined here | weak vtable and weak dtor (inlined into the derived dtor) |
| r10 | pure `GetId` first, `Apply` defined here | strong: pure virtuals are never the key |

## What this fixed (batch 50)

- **Server MenuGodGame:** it never needed a vtable fix. The weak MenuRing and
  MenuItemRing vtables are dropped, because the originals are named, in
  server/MenuRing and GodCmiRingChase. The real blockers were two stale callee names
  (`fn_4_A0FB8`, `fn_4_A4438`) that broke `dtk rel make`.
- **Client symbols.txt:** `lbl_3_data_1F774` is now `__vt__15mtObject_static` (in
  mpsClientCipherManager), and `lbl_3_data_4A08` is now `__vt__15ManualMsgRecver` (in
  ManualMsgSender). That made client mtCipherModule and client unk_00396C Matching.
- **Server mtCipherModule:** it already linked byte-identical.
- **Server mpsMultiCipherManager:** `-inline deferred` emits a TU's functions in
  reverse, so `mpsServer2.inc` is now written in reverse.
- **EventSCreature (SCreature.h):** it uses the h3 shape. SCreature's object no longer
  has the vtable or the weak dtor, and SPlayer_2 emits the vtable weak, where the
  original has it. `V0C` stays out of line in SCreature.cpp.
- **Alone unk_10711C and server unk_05DEA0:** these "initializer-only" units define a
  referenced global (SZone's qsort order) after the common statics. Once that global
  is defined, the object is no longer dead-stripped.

## Not weak-vtable problems

These units have every function at 100% but are still NonMatching, for other reasons:

- **Initializer-only units** (only `__sinit` and the common statics; their .bss is
  0x58): the REL link strips them. They can't be Matching unless they own a
  referenced global.
- **PhenomenonGeneric (alone and server):** the original builds the `Phenomenon` type
  name and RTTI before the `PhenomenonGeneric` name. Ours puts the derived name first.
  None of r1–r11 reproduces the base-first order: a weak base vtable, `dynamic_cast`,
  and earlier virtual calls all failed. Still open.
- **CellArray, ManualMsgSender, SNetStartupTask, MenuTechniqueSub, unk_09EEF8 and the
  other table units, FramePlayDataInfo_2:** the .data or .rodata content or order
  differs (`build/scratch/secdiff.py <mod/Unit>` shows the first difference).
- **Client ManualMsgSender:** the original holds the weak `__vt__15ManualMsgRecver`
  copy, which our ManualMsgSender doesn't emit.
