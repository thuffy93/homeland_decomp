#ifndef GAME_MAIN_MPSSTREAM_H
#define GAME_MAIN_MPSSTREAM_H

// Big-endian field reader/writer in main.dol (0x800186D4-0x80018BB8). The
// name and method names are the ones already in symbols.txt; the REL sources
// declare their own partial copies of this class.
class mpsStream {
public:
    void ReadS8(s8* out);
    void ReadU8(u8* out);
    void ReadU16(u16* out);
    void ReadU32(u32* out);
    void ReadU16s(u16* out, u32 count);
    void ReadU32s(u32* out, u32 count);
    void ReadVec2(f32* v);
    void ReadAngle(f32* out); // normalized to the angle range
    void WriteS8(s8 value);
    void WriteU8(u8 value);
    void WriteS16(s16 value);
    void WriteU32(u32 value);
    void WriteFloat(f32 value);
    void WriteData(void* data, u32 size);
    void WriteVec2(const f32* v);
    void WriteF32(const f32* v);

    // The same cursor as MemReader/MsgWriter (ManualMsgRecver.h,
    // ManualMsgSender.h).
    /* 0x0 */ u8* mBegin;
    /* 0x4 */ u8* mCur;
    /* 0x8 */ u32 mSize;
};

#endif
