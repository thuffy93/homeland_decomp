// main.dol 0x80047BB0-0x80047CBC: four virtuals of a class whose vtable sits
// in the .data split of unk_80049620. The class is not identified, so they are
// written as free functions with their address names.

struct Unk80047BB0Inner {
    /* 0x0 */ u32 m0;
    /* 0x4 */ u32 m4;
};

struct Unk80047BB0 {
    /* 0x00 */ u8 _00[0xC];
    /* 0x0C */ u8 mC[4];
    /* 0x10 */ u8 m10;
    /* 0x14 */ Unk80047BB0Inner* m14;
};

extern "C" {
void fn_800387AC(void* p, u8 v);

int fn_80047BB0(Unk80047BB0* self) {
    fn_800387AC(&self->mC, self->m10);
    return 0;
}

void fn_80047BDC() {
    while (true) {}
}

u32 fn_80047BE0(Unk80047BB0* self) {
    return self->m14->m4;
}

void fn_80047BEC() {}
}
