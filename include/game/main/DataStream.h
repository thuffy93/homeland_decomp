#ifndef GAME_MAIN_DATASTREAM_H
#define GAME_MAIN_DATASTREAM_H

// The input stream the TFH model/f-curve loaders read from. Placeholder name:
// the real class is not identified yet. Its vptr is at +4, so one data
// member comes first. Only the slots the decompiled code calls are named.
class DataStream {
public:
    /* 0x0 */ u32 m0;
    /* 0x4 */ // vtable
    virtual void Vfunc08();
    virtual void Read(void* dst, u32 size);    // vtable +0x0C
    virtual void Vfunc10();
    virtual void Vfunc14();
    virtual void Seek(s32 offset, int origin); // vtable +0x18; (n, 0) skips n bytes
};

#endif
