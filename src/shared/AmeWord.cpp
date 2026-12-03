// A word script object (server and alone AmeWord; RTTI "AmeWord"): an
// AmeInstance of owner kind 2 and class "Word" with one slot and its text
// (up to 0x28 characters). Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/Ame.h"
#endif
#include "game/AmeInstance.h"

#define HANG() while (true) {}

struct HostWorld1426;

extern u8 gScriptClasses[];
ScriptClass* FindScriptClass(void* registry, const char* name);
extern "C" {
char* strcpy(char* dst, const char* src);
int strcmp(const char* a, const char* b);
int strlen(const char* s);
void fn_8001B77C(char* dst, const char* src, int size); // a bounded copy
}

class AmeWord : public AmeInstance {
public:
    AmeWord(AmeInstanceArray* array);
    void Init(const char* text);
    virtual void GetClassName(char* out);
    virtual void V0C() = 0; // (an empty slot in the vtable)

    /* 0x18 */ ScriptValue mSlotBuf[1];
    /* 0x1C */ char mText[0x29];
};

AmeWord* AsWord(AmeInstance* obj);

AmeWord::AmeWord(AmeInstanceArray* array) : AmeInstance(2, array, mSlotBuf, 1) {}

void AmeWord::Init(const char* text) {
    ScriptClass* cls = FindScriptClass(gScriptClasses, "Word");
    if (cls == NULL) {
        HANG();
    }
    SetScriptClass((ScriptObject*)this, cls);
    fn_8001B77C(mText, text, 0x29);
}

// The word equals text (an empty word equals nothing).
bool HostWorld1426Test(HostWorld1426* world, void* text) {
    AmeWord* w = (AmeWord*)world;
    if (strlen(w->mText) > 0) {
        return strcmp(w->mText, (const char*)text) == 0;
    }
    return false;
}

AmeWord* AsWord(AmeInstance* obj) {
    if (!obj->IsClass("Word")) {
        HANG();
    }
    return (AmeWord*)obj;
}

void AmeWord::GetClassName(char* out) {
    strcpy(out, mText);
}
