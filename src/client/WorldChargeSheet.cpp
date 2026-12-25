// The world charge sheet (client): the lines of the world's notices, up to
// 500 of 0x3B bytes, each with a tag. While it is shown from the newest
// line, line 0 is a header.
#include "game/main/Sheet.h"

extern "C" {
void ClearChargeSheet(ChargeSheet* sheet);                  // rewraps the sheet (main.dol)
void CopyStringBounded(char* dst, const char* src, int size); // a bounded copy (main.dol)
}
extern const char* const gMsgWorldSheetHeader; // placeholder name

class WorldChargeSheet : public ChargeSheet {
public:
    virtual const char* GetLine(int i);
    virtual u16 GetLine2(int i);
    virtual char* GetEntry(int i);
    virtual int GetCapacity();
    virtual void SetTag(int i, u16 tag);
    virtual u16 GetTag(int i);

    void AddLine(int len, const char* text);
    void Reset();
    void SetState(s8 active, s16 count);
    u8 IsDone();

    /* 0x0008 */ char mEntries[500][0x3B];
    /* 0x7344 */ u16 mTags[500];
    /* 0x772C */ s8 mActive;
    /* 0x772D */ s8 mDone;
};

WorldChargeSheet gWorldChargeSheet;

void WorldChargeSheet::AddLine(int len, const char* text) {
    char* entry = GetEntry(mCount);
    if (len < 0x3A) {
        CopyStringBounded(entry, text, len + 1);
        mCount++;
        if (mCount >= GetCapacity()) {
            mCount = 0;
        }
        if (mHead >= GetCapacity()) {
            mHead = GetCapacity();
        } else {
            mHead++;
        }
    }
}

int WorldChargeSheet::GetCapacity() {
    return 500;
}

char* WorldChargeSheet::GetEntry(int i) {
    return mEntries[i];
}

const char* WorldChargeSheet::GetLine(int i) {
    if (mActive && i != -1) {
        return ChargeSheet::GetLine(mHead - i - 1);
    }
    if (i == 0) {
        return gMsgWorldSheetHeader;
    }
    return "";
}

void WorldChargeSheet::Reset() {
    mActive = 0;
    mDone = 0;
    ClearChargeSheet(this);
}

void WorldChargeSheet::SetState(s8 active, s16 count) {
    if (active) {
        mCount = count;
        mActive = 1;
    } else {
        mDone = 1;
    }
}

u8 WorldChargeSheet::IsDone() {
    return mDone != 0;
}

u16 WorldChargeSheet::GetLine2(int i) {
    return ChargeSheet::GetLine2(i);
}

void WorldChargeSheet::SetTag(int i, u16 tag) {
    mTags[i] = tag;
}

u16 WorldChargeSheet::GetTag(int i) {
    return mTags[i];
}
