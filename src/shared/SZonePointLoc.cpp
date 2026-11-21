// SZonePointLoc (alone and server SZonePointLoc.cpp): a map and a
// position, saved and loaded through its virtual Write/Read; and a zone
// entry (a map, a point and a name). Names other than SZonePointLoc are
// placeholders.
#include "types.h"
#include "game/common.h"

extern "C" char* strcpy(char* dst, const char* src);

class mpsStream {
public:
    void ReadU16(u16* out);
    void ReadU32(u32* out);
    void WriteS16(s16 value);
    void WriteFloat(f32 value);
};

class SZonePointLoc {
public:
    SZonePointLoc();
    void Set(int map, const Vec2* pos);

    /* 0x0 */ s16 mMap;
    /* 0x4 */ Vec2 mPos;
    /* 0xC */ // vtable

    virtual void Write(mpsStream* s);
    virtual void Read(mpsStream* s);
};

SZonePointLoc::SZonePointLoc() {
    mMap = -1;
    mPos = VEC2_ZERO;
}

void SZonePointLoc::Set(int map, const Vec2* pos) {
    mMap = map;
    mPos = *pos;
}

void SZonePointLoc::Write(mpsStream* s) {
    s->WriteS16(mMap);
    s->WriteFloat(mPos.x);
    s->WriteFloat(mPos.y);
}

void SZonePointLoc::Read(mpsStream* s) {
    s->ReadU16((u16*)&mMap);
    s->ReadU32((u32*)&mPos.x);
    s->ReadU32((u32*)&mPos.y);
}

// Where a zone entry comes from (a script record).
struct ZoneEntrySource {
    int mMap;
    u16 mPoint;
    char mName[1];
};

// A zone to enter: the map, the point and a name.
struct ZoneEntry {
    ZoneEntry();
    ZoneEntry(const ZoneEntrySource* src);
    void Set(int map, u16 point, const char* name);

    s16 mMap;
    u16 mPoint;
    char mName[0x41];
};

ZoneEntry::ZoneEntry() {
    mMap = -1;
    mPoint = 0xFFFF;
    mName[0] = 0;
}

ZoneEntry::ZoneEntry(const ZoneEntrySource* src) {
    Set(src->mMap, src->mPoint, src->mName);
}

void ZoneEntry::Set(int map, u16 point, const char* name) {
    mMap = map;
    mPoint = point;
    strcpy(mName, name);
}
