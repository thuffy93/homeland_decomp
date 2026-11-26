// Sends money or an item to another account player (the tele-transport
// feat). The target is the giver; mPlayer receives. Result mSuccess: 0 the
// item vanished, 1 sent, 2 failed (no room, not enough money), 3 the item
// cannot be sent, 4 the receiver is offline. Placeholder names.
// NONMATCHING: Apply (99.4%): the original's switch has one more `b` after
// the compare tree (an extra empty case?).
#include "game/Phenomenon.h"
#include "game/HostMsg.h"
#include "game/StateS.h"
#include "game/SItem.h"

extern "C" int sprintf(char* out, const char* fmt, ...);
extern "C" u32 strlen(const char* s);
u8 BagAdd(SBag* bag, SItem* item, int a);  // SItemManager.cpp
u8 BagTake(SBag* bag, SItem* item);        // SItemManager.cpp

extern "C" {
extern const char* lbl_804D96F0; // "the item vanished"
extern const char* lbl_804D96F4; // "%s's bag is full"
extern const char* lbl_804D96F8; // "this item cannot be sent"
extern const char* lbl_804D96FC; // "%s is offline"
}

static inline int ActionId(SCreature* c) {
    return c->mActionStates.Cur() ? c->mActionStates.Cur()->GetId() : 0;
}

// Tells the addressed player a line of text.
#define SAY_TEXT(text)                     \
    do {                                   \
        u32 len = strlen(text) + 1;        \
        if (BeginHostMsg(0x171)) {         \
            HostWriteSize(len);            \
            HostWriteData((void*)(text), len); \
            HostWriteU16(0);               \
            EndHostMsg();                  \
        }                                  \
    } while (0)

PhenomenonTeleTransport::PhenomenonTeleTransport(int a, int b, SAccountPlayer* player)
    : Phenomenon(0x5A, 0x21), mA(a), mB(b), mPlayer(player) {}

void PhenomenonTeleTransport::Apply(PhenomenonResult* out) {
    Send(out);
    switch (out->mSuccess) {
    case 0:
        HostSendEscaped(WorldKeyB(mTarget));
        SAY_TEXT(lbl_804D96F0);
        break;
    case 1:
        break;
    case 2: {
        char buf[100];
        sprintf(buf, lbl_804D96F4, mPlayer->GetName());
        if (strlen(buf) >= 100) {
            HANG();
        }
        HostSendEscaped(WorldKeyB(mTarget));
        SAY_TEXT(buf);
        break;
    }
    case 3:
        HostSendEscaped(WorldKeyB(mTarget));
        SAY_TEXT(lbl_804D96F8);
        break;
    case 4:
        HostSendEscaped(WorldKeyB(mTarget));
        SAY_TEXT(lbl_804D96FC);
        break;
    default:
        return;
    }
}

void PhenomenonTeleTransport::Send(PhenomenonResult* out) {
    if (!mTarget) {
        HANG();
    }
    SAccountPlayer* from = ToAccountPlayer(mTarget);
    Phenomenon::Apply(out);
    out->mSuccess = 0;
    SItem* item = (SItem*)mA;
    if (!item) {
        return;
    }
    SAccountPlayer* to = AsAccountPlayer(mPlayer);
    if (!to) {
        return;
    }
    if (ActionId(to) == 2) {
        return;
    }
    if (to->m4EC == 0) {
        out->mSuccess = 4;
        return;
    }
    char buf[0x78];
    if (item->mKind == 1) {
        if (to->GetMoney() >= 99999 || from->GetMoney() < mB) {
            goto fail;
        }
        int left = to->AddMoney(mB, 1);
        from->AddMoney(left - mB, 1);
        sprintf(buf, "%s\x82\xB3\x82\xF1\x82\xA9\x82\xE7\x83{\x83\x8B\x82\xAA \x82\xA8\x82\xAD\x82\xE7\x82\xEA\x82\xDC\x82\xB5\x82\xBD\x81\x42", from->GetName());
        if (strlen(buf) >= 0x78) {
            HANG();
        }
        out->mSuccess = 1;
        HostSendEscaped((SPlayer*)to);
        SAY_TEXT(buf);
        return;
    }
    if (!(item->mFlags & 0x10)) {
        out->mSuccess = 3;
        return;
    }
    if (BagTake(from->GetBag(), item)) {
        if (BagAdd(to->GetBag(), item, 1)) {
            out->mSuccess = 1;
            sprintf(buf, "%s\x82\xB3\x82\xF1\x82\xA9\x82\xE7 \x82\xD4\x82\xC1\x82\xB5\x82\xC2\x82\xC4\x82\xF1\x82\xBB\x82\xA4\x82\xC5\n%s\x82\xAA \x82\xC6\x82\xC7\x82\xAF\x82\xE7\x82\xEA\x82\xDC\x82\xB5\x82\xBD\x81\x42", from->GetName(), item->GetName());
            if (strlen(buf) >= 0x78) {
                HANG();
            }
            HostSendEscaped((SPlayer*)to);
            SAY_TEXT(buf);
            if (item->mFlags & 0x80) {
                to->ShowGift();
            }
            return;
        }
        BagAdd(from->GetBag(), item, 1);
    }
fail:
    out->mSuccess = 2;
}

PHENOMENON_DEFINE(PhenomenonTeleTransport, 0x3A)
