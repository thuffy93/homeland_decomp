// main.dol 0x800081BC-0x800082B4. Two helpers for a 0x80-byte settings block
// (settings_block.cpp embeds one at offset 0 and serializes all 0x80 bytes). The
// server REL resets one with ResetWorldRecord (SModeStateServerWorldCreate) and
// reads WorldStartDelayFrames on the global copy at 0x8017C690 (SModeGame).

struct UnkSettings800081BC {
    u16 location;
    u8 password;
    u8 _03[0x13 - 0x03];
    u8 comment;
    u8 _14[0x78 - 0x14];
    s32 startDelay;
    u8 repeat;
    u8 _7D[0x80 - 0x7D];
};

extern "C" void ResetWorldRecord(UnkSettings800081BC* s) {
    s->location = 5000;
    s->password = 0;
    s->comment = 0;
    s->startDelay = 0;
    s->repeat = 0;
}

extern "C" s32 WorldStartDelayFrames(UnkSettings800081BC* s) {
    return s->startDelay * 18000;
}
