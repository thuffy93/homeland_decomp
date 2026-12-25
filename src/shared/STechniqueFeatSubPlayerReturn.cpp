// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/HostMsg.h"

// A sub-player returning to its master: it sinks out of the zone.
class STechniqueFeatSubPlayerReturn : public STechnique {
public:
    STechniqueFeatSubPlayerReturn(TechniqueParam& param) : STechnique(param) {}
    virtual void Execute(SCreature* owner, s16* time);
    virtual void V18(SCreature* owner);
    // Undoes the sinking (StateSCreatureUseTechnique Exit).
    void Cancel(SCreature* owner);
};

void STechniqueFeatSubPlayerReturn::Execute(SCreature* owner, s16* time) {
    owner->SetDisplace(0x3C, 0, 0, -12.0f, 0.0f, 0.0f);
    owner->mZone->Touch();
    u16 id = owner->mId;
    if (BeginHostMsg(0x1F6)) {
        HostWriteU16(id);
        EndHostMsg();
    }
    *time = 0x3C;
}

void STechniqueFeatSubPlayerReturn::V18(SCreature* owner) {
    owner->LeaveZone();
}

void STechniqueFeatSubPlayerReturn::Cancel(SCreature* owner) {
    if (!(owner->mAbsentFlags & 8)) {
        owner->SetDisplace(0, 0, 0, 0.0f, 0.0f, 0.0f);
        owner->mZone->Touch();
        u16 id = owner->mId;
        if (BeginHostMsg(0x1F7)) {
            HostWriteU16(id);
            EndHostMsg();
        }
    }
}
