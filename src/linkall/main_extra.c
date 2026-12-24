/* Link-all only (docs/full_source_build.md): main.dol constants that REL
   sources reference by name but whose main.dol source only pools them. */
const unsigned int lbl_804D91A8 = 0x00080008; /* game/MenuFrame.cpp */
/* One bit per flag; read by SAccountPlayer. No main.dol source owns it yet. */
const unsigned int lbl_800E2808[32] = {
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};
