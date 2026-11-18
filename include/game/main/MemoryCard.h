#ifndef GAME_MAIN_MEMORYCARD_H
#define GAME_MAIN_MEMORYCARD_H

// The memory card operations of main.dol (unk_80024F80 through
// unk_80027FC0). Each operation is a MemoryCardState (class names from the
// RTTI) living in one static buffer; Update runs it a step at a time and
// deletes it once the callback has been told the result. Method and member
// names are guesses.

extern "C" {
// unk_80024F80: the card driver.
extern s8 lbl_804D798C;  // a card is in use
extern s32 lbl_804D79B8; // its channel
void fn_80025650(int chan);
int fn_80025660(void); // -1 while busy, else the result
int fn_80025834(const char* fileName);
}

class MemoryCardState {
public:
    // The result: 0 or a CARD error code (negative).
    typedef void (*Callback)(int result);

    // The state buffer (unk_800265A4).
    static void* operator new(unsigned long size);
    static void operator delete(void* p);

    virtual ~MemoryCardState() {}
    virtual void Update() = 0;

    /* 0x04 */ int mStep; // 0: waiting for the card
    /* 0x08 */ char mFileName[0x20];
    /* 0x28 */ Callback mCallback;
};

// Deletes a file (unk_80026FA8).
class MemoryCardStateRemove : public MemoryCardState {
public:
    MemoryCardStateRemove(int chan, const char* fileName, Callback callback);
    virtual void Update();

    void Remove();
};

#endif
