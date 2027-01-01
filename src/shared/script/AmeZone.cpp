// A zone's script object (server and alone AmeInstance_2; RTTI "AmeZone"):
// an AmeInstance of owner kind 5 with 32 slots and its zone. (SCreature.h
// keeps a sized placeholder of it.) Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/Ame.h"
#endif
#include "game/AmeInstance.h"

class SZone;

class AmeZone : public AmeInstance {
public:
    AmeZone();
    void Init(ScriptClass* cls, SZone* zone);
    virtual void V0C() = 0; // (an empty slot in the vtable)

    /* 0x18 */ ScriptValue mSlotBuf[0x20];
    /* 0x98 */ SZone* mZone;
};

AmeZone::AmeZone() : AmeInstance(5, 0, mSlotBuf, 0x20) {
    mZone = 0;
}

void AmeZone::Init(ScriptClass* cls, SZone* zone) {
    SetScriptClass((ScriptObject*)this, cls);
    mZone = zone;
}
