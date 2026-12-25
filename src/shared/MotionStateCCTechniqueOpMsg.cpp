// A technique that shows messages: one when it hits and one when it starts
// (the "operation" message), chosen by technique. Placeholder names.
#ifdef MODULE_ALONE
#include "alone/MotionStateCCTechniqueOpMsg.h"
#endif
#include "game/CCreature.h"
#include "game/StateCC.h"
#include "game/common.h"

extern "C" {
void CopyStringBounded(char* dst, const char* src, int size); // a bounded copy (main.dol)
int sprintf(char* buf, const char* format, ...);
unsigned long strlen(const char* s);
int ItemFormat(char* buf, int size, const char* fmt, ...); // Item.cpp
void FormatTechniqueMessages(MotionStateCCTechniqueOpMsg* state, int technique, const ActionTargetList* targets);
void SetTechniqueHitMessage(MotionStateCCTechniqueOpMsg* state, const char* message);
void SetTechniqueOpMessage(MotionStateCCTechniqueOpMsg* state, const char* message);
extern const u32 gFloatTextColor;
}
extern const char* gItemNames[];

MotionStateCCTechniqueOpMsg::MotionStateCCTechniqueOpMsg(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    FormatTechniqueMessages(this, technique, targets);
}

void MotionStateCCTechniqueOpMsg::Enter(CCreature* owner) {
    MotionStateCCTechnique::Enter(owner);
    ShowOpMessage(owner);
}

// The hit message shows on the hit frame (one later for technique 0x60).
void MotionStateCCTechniqueOpMsg::Update(CCreature* owner) {
    if (*(const s8*)unk3F4) {
        if (mTechnique == 0x60) {
            s16 frame = mPlayer.CurFrame();
            if (frame + 1 == mPlayer.GetFrame()) {
                FloatText* text = &owner->mFloatText;
                text->ShowParamColored((const char*)unk3F4, gFloatTextColor);
            }
        } else {
            s16 frame = mPlayer.CurFrame();
            if (frame == mPlayer.GetFrame()) {
                FloatText* text = &owner->mFloatText;
                text->ShowParamColored((const char*)unk3F4, gFloatTextColor);
            }
        }
    }
    MotionStateCCMES::Update(owner);
}

extern "C" void SetTechniqueHitMessage(MotionStateCCTechniqueOpMsg* state, const char* message) {
    CopyStringBounded((char*)state->unk3F4, message, 0x3E);
}

extern "C" void SetTechniqueOpMessage(MotionStateCCTechniqueOpMsg* state, const char* message) {
    CopyStringBounded(state->mMessage, message, 0x3E);
}

void MotionStateCCTechniqueOpMsg::ShowOpMessage(CCreature* owner) {
    if (*(const s8*)mMessage) {
        FloatText* text = &owner->mFloatText;
        text->ShowParamColored(mMessage, gFloatTextColor);
    }
}

extern const char* const lbl_3_rodata_2692C; // (placeholder)
extern const char* const lbl_3_rodata_26930; // (placeholder)
extern const char* const lbl_3_rodata_26934; // (placeholder)
extern const char* const lbl_3_rodata_26938; // (placeholder)
extern const char* const lbl_3_rodata_26954; // (placeholder)
extern const char* const lbl_3_rodata_269DC; // (placeholder)
extern const char* const lbl_3_rodata_269E0; // (placeholder)
extern const char* const lbl_3_rodata_269E4; // (placeholder)
extern const char* const lbl_3_rodata_269E8; // (placeholder)
extern const char* const lbl_3_rodata_269EC; // (placeholder)
extern const char* const lbl_3_rodata_269F0; // (placeholder)
extern const char* const lbl_3_rodata_269F4; // (placeholder)
extern const char* const lbl_3_rodata_269F8; // (placeholder)
extern const char* const lbl_3_rodata_269FC; // (placeholder)
extern const char* const lbl_3_rodata_26A00; // (placeholder)
extern const char* const lbl_3_rodata_26A04; // (placeholder)
extern const char* const lbl_3_rodata_26A08; // (placeholder)
extern const char* const lbl_3_rodata_26A14; // (placeholder)
extern const char* const lbl_3_rodata_26A18; // (placeholder)
extern const char* const lbl_3_rodata_26A1C; // (placeholder)
extern const char* const lbl_3_rodata_26A20; // (placeholder)
extern const char* const lbl_3_rodata_26A24; // (placeholder)
extern const char* const lbl_3_rodata_26A2C; // (placeholder)
extern const char* const lbl_3_rodata_26A30; // (placeholder)
extern const char* const lbl_3_rodata_26A5C; // (placeholder)
extern const char* const lbl_3_rodata_26A60; // (placeholder)
extern const char* const lbl_3_rodata_26A64; // (placeholder)
extern const char* const lbl_3_rodata_26A68; // (placeholder)
extern const char* const lbl_3_rodata_26A6C; // (placeholder)
extern const char* const lbl_3_rodata_26A70; // (placeholder)
extern const char* const lbl_3_rodata_26A74; // (placeholder)
extern const char* const lbl_3_rodata_26A78; // (placeholder)
extern const char* const lbl_3_rodata_26A7C; // (placeholder)
extern const char* const lbl_3_rodata_26A80; // (placeholder)
extern const char* const lbl_3_rodata_26A84; // (placeholder)
extern const char* const lbl_3_rodata_26A88; // (placeholder)
extern const char* const lbl_3_rodata_26A8C; // (placeholder)
extern const char* const lbl_3_rodata_26A90; // (placeholder)
extern const char* const lbl_3_rodata_26A94; // (placeholder)
extern const char* const lbl_3_rodata_26A98; // (placeholder)
extern const char* const lbl_3_rodata_26A9C; // (placeholder)
extern const char* const lbl_3_rodata_26AA0; // (placeholder)
extern const char* const lbl_3_rodata_26AA4; // (placeholder)
extern const char* const lbl_3_rodata_26AA8; // (placeholder)
extern const char* const lbl_3_rodata_26AAC; // (placeholder)
extern const char* const lbl_3_rodata_26AB0; // (placeholder)
extern const char* const lbl_3_rodata_26AB4; // (placeholder)
extern const char* const lbl_3_rodata_26AB8; // (placeholder)
extern const char* const lbl_3_rodata_26ABC; // (placeholder)
extern const char* const lbl_3_rodata_26AC4; // (placeholder)
extern const char* const lbl_3_rodata_26AC8; // (placeholder)
extern const char* const lbl_3_rodata_26AD8; // (placeholder)
extern const char* const lbl_3_rodata_26ADC; // (placeholder)
extern const char* const lbl_3_rodata_26AF8; // (placeholder)
extern const char* const lbl_3_rodata_26AFC; // (placeholder)
extern const char* const lbl_3_rodata_26B00; // (placeholder)

#define T0(T, off) (*(const T*)((const u8*)&(*targets)[0] + (off)))

// The technique's main and operation messages, by technique.
#pragma push
#pragma opt_propagation off
extern "C" void FormatTechniqueMessages(MotionStateCCTechniqueOpMsg* state, int technique, const ActionTargetList* targets) {
    char text[0x40];
    char opText[0x40];
    text[0] = 0;
    const char* message = text;
    opText[0] = 0;
    const char* op = opText;
    const char* format;
    switch (technique) {
    case 0x73:
        op = lbl_3_rodata_26AB0;
        if (targets->mCount != 1) {
            while (true) {
            }
        }
        if (T0(int, 0) != 0xD) {
            while (true) {
            }
        }
        if (T0(u8, 6) & 1) {
            break;
        }
        if (T0(u8, 6) & 4) {
            break;
        }
        switch (T0(u8, 0x10)) {
        case 0:
            ItemFormat(text, 0x3E, lbl_3_rodata_2692C, T0(int, 8));
            break;
        case 1:
            sprintf(text, lbl_3_rodata_26938);
            break;
        default:
            while (true) {
            }
        }
        break;
    case 0x1F:
        op = lbl_3_rodata_26AB4;
        if (targets->mCount != 1) {
            while (true) {
            }
        }
        if (T0(int, 0) != 0xE) {
            while (true) {
            }
        }
        if (T0(u8, 6) & 1) {
            break;
        }
        if (T0(u8, 6) & 4) {
            break;
        }
        switch (T0(u8, 0xA)) {
        case 0:
            sprintf(text, lbl_3_rodata_26930, gItemNames[T0(u16, 8)]);
            break;
        case 1:
            sprintf(text, lbl_3_rodata_26934);
            break;
        case 2:
            sprintf(text, lbl_3_rodata_26938);
            break;
        default:
            while (true) {
            }
        }
        break;
    case 0x72:
        op = lbl_3_rodata_26AB8;
        if (T0(u8, 6) & 1) {
            break;
        }
        if (T0(u8, 6) & 4) {
            break;
        }
        if (T0(u8, 9) == 1) {
            sprintf(text, lbl_3_rodata_26954);
        }
        break;
    case 0x8E:
        if (T0(u16, 8) == 0xFFFF) {
            sprintf(text, lbl_3_rodata_26AF8);
        }
        break;
    case 0x52:
        op = lbl_3_rodata_269DC;
        break;
    case 0x53:
        op = lbl_3_rodata_269E0;
        break;
    case 0x54:
        op = lbl_3_rodata_269E4;
        break;
    case 0x56:
        op = lbl_3_rodata_269E8;
        break;
    case 0x57:
        op = lbl_3_rodata_269EC;
        break;
    case 0x58:
        op = lbl_3_rodata_269F0;
        break;
    case 0x5E:
        op = lbl_3_rodata_269F4;
        break;
    case 0x5F:
        op = lbl_3_rodata_269F8;
        break;
    case 0x60:
        op = lbl_3_rodata_269FC;
        break;
    case 0x7D:
        format = lbl_3_rodata_26A00;
        goto named;
    case 0x7E:
        format = lbl_3_rodata_26A04;
        goto named;
    case 0x7F:
        format = lbl_3_rodata_26A08;
    named: {
        CCreature* target = FindCreature(T0(u16, 4));
        if (!target) {
            while (true) {
            }
        }
        sprintf(text, format, target->GetName());
        message = text;
        break;
    }
    case 0x5A:
        op = lbl_3_rodata_26A14;
        break;
    case 0x5B:
        op = lbl_3_rodata_26A18;
        break;
    case 0x5C:
        op = lbl_3_rodata_26ABC;
        break;
    case 0x65:
        op = lbl_3_rodata_26A1C;
        break;
    case 0x66:
        op = lbl_3_rodata_26A20;
        break;
    case 0x67:
        op = lbl_3_rodata_26A24;
        break;
    case 0x68:
        op = lbl_3_rodata_26A2C;
        break;
    case 0x89:
        message = lbl_3_rodata_26A30;
        break;
    case 0x74:
        op = lbl_3_rodata_26A5C;
        break;
    case 0x75:
        op = lbl_3_rodata_26A60;
        break;
    case 0x76:
        op = lbl_3_rodata_26A64;
        break;
    case 0x77:
        op = lbl_3_rodata_26A68;
        break;
    case 0x78:
        op = lbl_3_rodata_26A6C;
        break;
    case 0x79:
        op = lbl_3_rodata_26A70;
        break;
    case 0x7A:
        op = lbl_3_rodata_26A74;
        break;
    case 0x7B:
        op = lbl_3_rodata_26A78;
        break;
    case 0x48:
        op = lbl_3_rodata_26A7C;
        break;
    case 0x45:
        op = lbl_3_rodata_26A80;
        break;
    case 0x46:
        op = lbl_3_rodata_26A84;
        break;
    case 0x47:
        op = lbl_3_rodata_26A88;
        break;
    case 0x49:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
        op = lbl_3_rodata_26A8C;
        break;
    case 0x4A:
        op = lbl_3_rodata_26A90;
        break;
    case 0x4F:
        op = lbl_3_rodata_26AC4;
        break;
    case 0x50:
        op = lbl_3_rodata_26AC8;
        break;
    case 0x69:
        op = lbl_3_rodata_26A94;
        break;
    case 0x6A:
        op = lbl_3_rodata_26A98;
        break;
    case 0x6B:
        op = lbl_3_rodata_26A9C;
        break;
    case 0x6C:
        op = lbl_3_rodata_26AA0;
        break;
    case 0x6D:
        op = lbl_3_rodata_26AA4;
        break;
    case 0x6E:
        op = lbl_3_rodata_26AA8;
        break;
    case 0x6F:
        op = lbl_3_rodata_26AAC;
        break;
    case 0x27:
        if (targets->mCount != 1) {
            while (true) {
            }
        }
        if (T0(int, 0) != 0x2F) {
            while (true) {
            }
        }
        if (!(T0(u8, 6) & 1) && !(T0(u8, 6) & 4) && T0(u16, 8) == 0) {
            op = lbl_3_rodata_26B00;
            break;
        }
        sprintf(opText, lbl_3_rodata_26AFC, gItemNames[T0(u16, 8)]);
        if (strlen(opText) >= 0x3E) {
            while (true) {
            }
        }
        break;
    case 0x81:
        op = lbl_3_rodata_26AD8;
        break;
    case 0x82:
        op = lbl_3_rodata_26ADC;
        break;
    }
    SetTechniqueHitMessage(state, message);
    SetTechniqueOpMessage(state, op);
}
#pragma pop

int MotionStateCCTechniqueOpMsg::GetId() {
    return 0x2C;
}
