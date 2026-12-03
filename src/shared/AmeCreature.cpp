// A creature's script object (server and alone AmeCreature; RTTI
// "AmeCreature"): an AmeInstance of owner kind 4 with 32 slots and its
// creature's object ID; its class name is the creature's name. (SCreature.h
// keeps a sized placeholder of it.) Placeholder names.
// NONMATCHING: ScriptNameId (75%) ends in a blr after its hang loop that
// the original lacks.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/Ame.h"
#endif
#include "game/AmeInstance.h"

#define HANG() while (true) {}

class SCreature;

// A world object as seen here: its ID and its name (vtable at 0x54).
class NamedObject {
public:
    /* 0x00 */ u16 mId;
    /* 0x02 */ u8 unk2[0x52];
    /* 0x54 */ // vtable
    virtual void V08();
    virtual void V0C();
    virtual const char* GetName();
};

extern u8 gNetObjects[];
extern "C" {
char* strcpy(char* dst, const char* src);
NamedObject* fn_8001983C(void* array, u16 id); // ObjArray: the object with an ID
}

class AmeCreature : public AmeInstance {
public:
    AmeCreature();
    virtual void GetClassName(char* out);
    static void Nop();

    /* 0x18 */ ScriptValue mSlotBuf[0x20];
    /* 0x98 */ u16 mObjectId;
};

AmeCreature::AmeCreature() : AmeInstance(4, 0, mSlotBuf, 0x20) {
    mObjectId = 0xFFFF;
}

void ScriptInit(void* obj, void* cls, SCreature* creature) {
    SetScriptClass((ScriptObject*)obj, (ScriptClass*)cls);
    if (creature != NULL) {
        ((AmeCreature*)obj)->mObjectId = ((NamedObject*)creature)->mId;
    } else {
        ((AmeCreature*)obj)->mObjectId = 0xFFFF;
    }
}

// The creature of a script object.
void* WorldLookup(void* obj) {
    NamedObject* o = fn_8001983C(gNetObjects, ((AmeCreature*)obj)->mObjectId);
    if (o == NULL) {
        HANG();
    }
    return o;
}

// (Checks the object is a creature's.)
void ScriptNameId(const char* obj) {
    if (((AmeInstance*)obj)->mOwner != 4) {
        HANG();
    }
}

void AmeCreature::Nop() {}

void AmeCreature::GetClassName(char* out) {
    strcpy(out, ((NamedObject*)WorldLookup(this))->GetName());
}
