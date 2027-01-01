// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateS.h"
#include "game/HostMsg.h"

// Leaves the world: the clients are told the player escaped.
class STechniqueFeatLeaveWorld : public STechnique {
public:
    STechniqueFeatLeaveWorld(TechniqueParam& param) : STechnique(param) {}
    virtual void Execute(SCreature* owner, s16* time);
};

void STechniqueFeatLeaveWorld::Execute(SCreature* owner, s16* time) {
    SPlayer* player = ToPlayer(owner);
    HostSendEscaped(player);
    u16 id = player->mId;
    if (BeginHostMsg(0x24A)) {
        HostWriteU16(id);
        EndHostMsg();
    }
    *time = 0x3C;
}
