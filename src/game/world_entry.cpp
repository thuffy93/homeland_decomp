// main.dol 0x8000713C-0x80007390: a world entry (two 13-byte names, two
// words, a short and a byte) with its serialization, and the "name：suffix"
// formatting of names. Names are guesses.
#include "game/main/mpsStream.h"

extern "C" {
void StreamReadRaw(mpsStream* stream, char* out, u32 size); // reads a fixed-size string
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
unsigned long strlen(const char* s);
}

static const char sSeparator[] = "\201F";

class WorldEntry {
public:
    void Write(mpsStream* stream);
    void Read(mpsStream* stream);
    static void FormatName(char* dst, const char* name, const char* suffix);

    /* 0x00 */ char mName[0x10];
    /* 0x10 */ u32 mWorld;
    /* 0x14 */ char mOwner[0x10];
    /* 0x24 */ u32 mServer;
    /* 0x28 */ u8 _28[4];
    /* 0x2C */ u16 mToken;
    /* 0x2E */ u8 mFigure;
    /* 0x2F */ u8 mUnsaved;
};

void WorldEntry::Write(mpsStream* stream) {
    stream->WriteData(mName, 13);
    stream->WriteU32(mWorld);
    stream->WriteData(mOwner, 13);
    stream->WriteU32(mServer);
    stream->WriteS16(mToken);
    stream->WriteU8(mFigure);
}

void WorldEntry::Read(mpsStream* stream) {
    StreamReadRaw(stream, mName, 13);
    stream->ReadU32(&mWorld);
    StreamReadRaw(stream, mOwner, 13);
    stream->ReadU32(&mServer);
    stream->ReadU16(&mToken);
    stream->ReadU8(&mFigure);
    mUnsaved = 0;
}

void WorldEntry::FormatName(char* dst, const char* name, const char* suffix) {
    strcpy(dst, name);
    if (*suffix != 0) {
        if (strlen(dst) > 8) {
            dst[8] = 0;
        }
        strcat(dst, sSeparator);
        strcat(dst, suffix);
    }
}
