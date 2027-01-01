// Tools: items used up on the user or another creature (herbs, seeds,
// wings...). Placeholder names.
#include "game/SCreature.h"
#include "game/STechnique.h"
#include "game/HostMsg.h"

extern "C" int sprintf(char* buf, const char* format, ...);

void BagDuplicate(SBag* bag, int item);  // alone 0x110710 (placeholder)
void BagTake(SBag* bag, SItem* item);    // alone 0x110894 (placeholder)

// The "you got %s" notice (main.dol).
extern "C" const char* gMsgItWasItem;

static char sText[0x104];

SToolItem::SToolItem(int id) : SItem(2, id) {}

SToolItem::~SToolItem() {}

bool SToolItem::Use(SCreature* user, int* arg, u16 target, s16* time) {
    m10 = 0xFFFF;
    SCreature* to = user->mZone->Find(target);
    user->Base()->AddPower(-(s16)V20());
    UseAndSend(user, arg, target, 0);
    switch (mId) {
    case 0xB7:
        user->GetBag();
        user->SetItemEffect(!(user->mFlags22 & 0x40), 1);
        break;
    case 0x15A: {
        SBag* bag = user->GetBag();
        int roll = fn_8001A938(&gRandom, 1, 100);
        int item;
        if (roll <= 5) {
            item = 0x15B;
        } else if (roll <= 10) {
            item = 0x15C;
        } else if (roll <= 15) {
            item = 0x15D;
        } else if (roll <= 20) {
            item = 0x15E;
        } else if (roll <= 25) {
            item = 0x15F;
        } else if (roll <= 30) {
            item = 0x160;
        } else if (roll <= 35) {
            item = 0x161;
        } else if (roll <= 40) {
            item = 0x162;
        } else if (roll <= 45) {
            item = 0x163;
        } else if (roll <= 50) {
            item = 0x164;
        } else if (roll <= 55) {
            item = 0x165;
        } else if (roll <= 60) {
            item = 0x166;
        } else if (roll <= 64) {
            item = 0x167;
        } else if (roll <= 69) {
            item = 0x168;
        } else if (roll <= 74) {
            item = 0x169;
        } else if (roll <= 79) {
            item = 0x16A;
        } else if (roll <= 84) {
            item = 0x16B;
        } else if (roll <= 89) {
            item = 0x16C;
        } else if (roll <= 98) {
            item = 0x16D;
        } else {
            item = 0x16E;
        }
        BagTake(bag, this);
        BagDuplicate(bag, item);
        sprintf(sText, gMsgItWasItem, gItemNames[item]);
        user->Run2((s8*)sText);
        break;
    }
    }
    *time = VariantB(UseMotion(user == to), user->mModelId);
    return !(mFlags & 2);
}

bool SItem::UseSpecial(SCreature* user, u16 arg, s16* time) {
    ((SToolItem*)this)->m10 = arg;
    *time = 0;
    return !(mFlags & 2);
}

// A revival's power when used on another creature.
static inline s16 RevivalPower(int kind, int targetKind) {
    return VariantA(0x94, kind) + VariantB(0xCE, targetKind);
}

Phenomenon* SToolItem::MakePhenomenon(SCreature* user, SCreature* target) {
#ifdef MODULE_SERVER
    // Declared first, the message's ID is allocated before p in the server
    // (where the stream calls are virtual), which takes p off r28 there.
    u16 id;
#endif
    Phenomenon* p = 0;
    switch (mId) {
    case 0x7A:
        p = new PhenomenonHealHp(0x46, VariantB(UseMotion(user == target), user->mModelId));
        break;
    case 0x7B:
        p = new PhenomenonHealHp(0x96, VariantB(UseMotion(user == target), user->mModelId));
        break;
    case 0x7C:
        p = new PhenomenonHealHp(0x12C, VariantB(UseMotion(user == target), user->mModelId));
        break;
    case 0x7D:
        p = new PhenomenonHealHpComplete(VariantB(UseMotion(user == target), user->mModelId));
        break;
    case 0x7E:
        p = new PhenomenonHealHp(0x96, VariantB(UseMotion(user == target), user->mModelId));
        break;
    case 0x83:
        p = new PhenomenonHealHpPowComplete(VariantB(UseMotion(user == target), user->mModelId));
        break;
    case 0x80:
        p = new PhenomenonHealPow(0x32);
        break;
    case 0x81:
        p = new PhenomenonHealPow(0x96);
        break;
    case 0x82:
        p = new PhenomenonHealPowComplete();
        break;
    case 0x79:
        if (user != target) {
            p = new PhenomenonRevivalAbsolute(RevivalPower(user->mModelId, target->mModelId));
        } else {
            p = new PhenomenonRevivalAbsolute(VariantB(0xCE, target->mModelId));
        }
        break;
    case 0x8B:
        p = new PhenomenonCondition(0xB, 3);
        break;
    case 0x8C:
        p = new PhenomenonCondition(0x1D, 3);
        break;
    case 0x98:
        if (target->Base()->IsUndead()) {
            p = new PhenomenonHealHp(999, VariantB(UseMotion(user == target), user->mModelId));
        } else {
            p = new PhenomenonHealHp(100, VariantB(UseMotion(user == target), user->mModelId));
        }
        break;
    case 0x7F:
        if (target->Base()->IsUndead()) {
            PhenomenonHealHp* heal = new PhenomenonHealHp(0x32, VariantB(UseMotion(user == target), user->mModelId));
            heal->mNoHarm = 1;
            p = heal;
        } else {
            p = new PhenomenonHealHp(0x32, VariantB(UseMotion(user == target), user->mModelId));
        }
        break;
    case 0x92: {
        p = new PhenomenonCallEnemy(user, target->mId, 0);
        target->mZone->Touch();
#ifdef MODULE_SERVER
        id = target->mId;
#else
        u16 id = target->mId;
#endif
        if (BeginHostMsg(0x1F3)) {
            HostWriteU16(id);
            HostWriteSize(0x1F2);
            HostWriteU8(0x64);
            HostWriteS16(0);
            EndHostMsg();
        }
        break;
    }
    case 0xB7:
    case 0x15A:
        break;
    }
    return p;
}

u8 SToolItem::Finish(SCreature* user, int arg) {
    return 0;
}

void SToolItem::V2C(SBackpack* bag) {}

void SToolItem::V30(SBackpack* bag) {
    switch (mId) {
    case 0xB7:
        bag->mOwner->SetItemEffect(0, 0);
        break;
    }
}

int SToolItem::UseMotion(bool onSelf) {
    switch (mId) {
    case 0x7A:
    case 0x7B:
    case 0x7D:
    case 0x7F:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x8B:
    case 0x8C:
    case 0x98:
        int motion = 0x8E;
        if (onSelf) {
            motion = 0x8D;
        }
        return motion;
    }
    return 0x8D;
}
