// The zone jump-out tools (wings, bonds...): the user jumps out of the zone
// when the use finishes. Placeholder names.
#include "game/StateS.h"
#include "game/STechnique.h"

SToolZoneJumpOut::SToolZoneJumpOut(int id) : SToolItem(id) {}

SToolZoneJumpOut::~SToolZoneJumpOut() {}

bool SToolZoneJumpOut::Use(SCreature* user, int* arg, u16 target, s16* time) {
    m10 = 0xFFFF;
    mTarget = target;
    SCreature* to = user->mZone->Find(target);
    UseAndSend(user, arg, target, 0);
    *time = VariantB(UseMotion(user == to), user->unk2);
    return 0;
}

Phenomenon* SToolZoneJumpOut::MakePhenomenon(SCreature* user, SCreature* target) {
    return 0;
}

u8 SToolZoneJumpOut::Finish(SCreature* user, int arg) {
    SAccountPlayer* player = ToAccountPlayer(user);
    TechniqueMsg msg;
    SCreature* to = 0;
    if (mTarget != 0xFFFF) {
        to = user->mZone->Find(mTarget);
        if (!to || (to->mActionStates.mCurrent ? to->mActionStates.mCurrent->GetId() : 0) == 2) {
            return 0;
        }
    }
    switch (mId) {
    case 0x8F: {
        Phenomenon* p = new PhenomenonZoneJumpOut(0, this, 0);
        PhenomenonResult result;
        result.mFlags = 0;
        result.mDamageResult = 0;
        user->OnTechniqueTarget(to);
        to->Receive(p, &result, user);
        delete p;
        if (result.mSuccess) {
            user->ReportFailure(&result);
            return 0;
        }
        player->SetJumpItem(mNetId);
        return 0;
    }
    case 0x8D: {
        Phenomenon* p = new PhenomenonZoneJumpOut(5, this, arg);
        PhenomenonResult result;
        result.mFlags = 0;
        result.mDamageResult = 0;
        user->OnTechniqueTarget(to);
        to->Receive(p, &result, user);
        delete p;
        if (result.mSuccess) {
            user->ReportFailure(&result);
            return 0;
        }
        return 1;
    }
    case 0x91: {
        PhenomenonResult result;
        result.mFlags = 0;
        result.mDamageResult = 0;
        Phenomenon* p = new PhenomenonZoneJumpOut(4, this, arg);
        user->OnTechniqueTarget(to);
        to->Receive(p, &result, user);
        delete p;
        if (result.mSuccess) {
            user->ReportFailure(&result);
            return 0;
        }
        return 0;
    }
    case 0x8E: {
        Phenomenon* p = new PhenomenonZoneJumpOut(2, this, 0);
        PhenomenonResult result;
        result.mFlags = 0;
        result.mDamageResult = 0;
        user->OnTechniqueTarget(to);
        to->Receive(p, &result, user);
        delete p;
        if (result.mSuccess) {
            user->ReportFailure(&result);
            return 0;
        }
        player->SetJumpItem(mNetId);
        return 0;
    }
    case 0x90: {
        Phenomenon* p = new PhenomenonZoneJumpOut(6, this, 0);
        PhenomenonResult result;
        result.mFlags = 0;
        result.mDamageResult = 0;
        user->OnTechniqueTarget(to);
        to->Receive(p, &result, user);
        delete p;
        if (result.mSuccess) {
            user->ReportFailure(&result);
        }
        return 0;
    }
    }
    return 0;
}

int SToolZoneJumpOut::UseMotion(bool onSelf) {
    switch (mId) {
    case 0x8D:
    case 0x8E:
    case 0x8F:
    case 0x90:
        return 0x93;
    }
    return 0x8D;
}
