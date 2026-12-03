// m2c drafts for this unit (tools/codegen/m2cdrive.py); only functions
// that match are kept. Placeholder names (alone address).
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#endif
#ifndef M2C_BITWISE
#define M2C_BITWISE(type, expr) ((type)(expr))
#endif
#ifndef M2C_UNK
#define M2C_UNK int
#endif
#ifndef NULL
#define NULL 0
#endif

#include "game/AmeInstance.h"
#include "game/BitArray.h"
#include "game/main/CellArray.h"

#define HANG() while (true) {}

extern "C" int lbl_804D6DA4;
void* FirstAccountPlayer();
struct SZone {
    void SetFlag538();

    u8 unk0[0xC0];
    int mKind;
};

// NONMATCHING (alone only): ScriptVarSet (99.1%): the original tests
// gZonesActive with "bne; b" around the refresh; the server copy matches.
// The script's saved variables: bytes, flags and words.
struct ScriptFlags : public BitArray<0x1B8> {
    ScriptFlags() { Clear(); }
};
static u8 sBytes[0xAA];
static ScriptFlags sFlags;
static int sWords[0x50];

void Host147250() {
    SBC_147270();
}

// Clears the variables.
void SBC_147270() {
    int i;
    for (i = 0; i < 0xAA; i++) {
        sBytes[i] = 0;
    }
    sFlags.Clear();
    for (i = 0; i < 0x50; i++) {
        sWords[i] = 0;
    }
}

// Sets variable `index` of a kind (0 byte, 1 flag, 2 word); in alone a
// change marks every zone but the hub (kind 0x12B) for a refresh.
void ScriptVarSet(u32 kind, u32 index, ScriptValue* value) {
#ifndef MODULE_SERVER
    u8 changed = 0;
#endif
    int v = value->ToInt();
    if (kind >= 3) {
        HANG();
    }
    switch (kind) {
    case 0:
        if (index >= 0xAA) {
            HANG();
        }
        if (sBytes[index] != v) {
            sBytes[index] = v;
#ifndef MODULE_SERVER
            changed = 1;
#endif
        }
        break;
    case 1: {
        if (index >= 0x1B8) {
            HANG();
        }
        bool on = v != 0;
        bool cur = sFlags.Get(index);
        if (on != cur) {
            sFlags.Set(index, on);
#ifndef MODULE_SERVER
            changed = 1;
#endif
        }
        break;
    }
    default:
        if (index >= 0x50) {
            HANG();
        }
        if (v != sWords[index]) {
            sWords[index] = v;
#ifndef MODULE_SERVER
            changed = 1;
#endif
        }
        break;
    }
#ifndef MODULE_SERVER
    if (lbl_804D6DA4 == 0 && *(s8*)&SBD_49A3A && changed) {
        FirstAccountPlayer();
        CellArrayIterator3 it = CellArrayIterator3((CellArray*)&SBD_57B00);
        for (; !it.IsEnd(); it.Next()) {
            SZone* zone = (SZone*)it.Get();
            if (zone->mKind != 0x12B) {
                zone->SetFlag538();
            }
        }
    }
#endif
}

ScriptValue ScriptVarGet(u32 kind, u32 index) {
    if (kind >= 3) {
        HANG();
    }
    switch (kind) {
    case 0:
        if (index >= 0xAA) {
            HANG();
        }
        return ScriptValue::Make(sBytes[index] << 2 | 1);
    case 1:
        if (index >= 0x1B8) {
            HANG();
        }
        return sFlags.Get(index) ? *(ScriptValue*)&SBD_A9414 : *(ScriptValue*)&SBD_A9418;
    default:
        if (index >= 0x50) {
            HANG();
        }
        return ScriptValue::Make(sWords[index] << 2 | 1);
    }
}

void SBC_1475A0(void* s) {
    SBC_800187B8(s, sBytes, 0xAA);
    SBC_800187B8(s, &sFlags, 0x37);
    SBC_800187B8(s, sWords, 0x140);
}

void SBC_147604(void* s) {
    SBC_80018B8C(s, sBytes, 0xAA);
    SBC_80018B8C(s, &sFlags, 0x37);
    SBC_80018B8C(s, sWords, 0x140);
}
