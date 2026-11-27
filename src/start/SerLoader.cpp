// The REL's copy of the serial loader base (main.dol's SerLoader, see
// game/main/SerLoader.h): its weak destructor, RTTI and vtable, which the
// play-data creation mode's inline loaders use. The loader that emitted them
// was unreferenced and dropped at link. Names are placeholders.
#include "types.h"
#include "game/main/SerLoader.h"

// Unreferenced (dropped at link); it makes this unit emit SerLoader's weak
// destructor and vtable.
class SerLoaderStub : public SerLoader {
public:
    SerLoaderStub(u32 arg);
    virtual void Read(void* dst, u32 size) {}
    virtual bool IsEnd() { return true; }
    virtual u32 Tell() { return 0; }
    virtual void Seek(int offset, int whence) {}
};

SerLoaderStub::SerLoaderStub(u32 arg) : SerLoader(arg) {}
