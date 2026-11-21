#ifndef GAME_CONDITION_H
#define GAME_CONDITION_H

#include "types.h"

// A creature's status conditions (unk_010BF8.cpp; RTTI "Condition"): one
// slot per kind of condition, each holding the condition in it (0x21:
// none), the letters a seal blocks, and the STR/AGI/INT changes. The
// client's CCondition and the host's SCondition derive from it. Placeholder
// names.
//
// The data is in a non-polymorphic base so that the vtable pointer lands
// after it (+0x28), as in the original.
struct ConditionData {
    /* 0x00 */ u8 mSlots[0x11];  // the condition in each slot (0x21: none)
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u16 mLetters[8];  // the sealed letters (Shift-JIS; 0: free)
    /* 0x22 */ s8 mParams[3];    // the STR, AGI and INT changes (slots 8-10)
    /* 0x25 */ u8 unk25[3];
};

#define CONDITION_NONE 0x21
#define CONDITION_COUNT 0x1B

class Condition : public ConditionData {
public:
    Condition() { Reset(); }

    void Reset();                                   // fn_3_10BF8
    u8 IsActionBlocked();                           // fn_3_10C44: held, bound, asleep or frozen
    bool IsHeld();                                  // alone fn_2_10EBC (host only)
    u8 IsActionLocked();                            // fn_3_10C7C: bound, asleep or frozen
    void ClearLetters();                            // fn_3_10CAC
    u16 Seal(u16 letter);                           // fn_3_10CD0: 0 when full
    u8 IsSealed(u16 letter);                        // fn_3_10D40
    u8 IsTextSealed(const char* text);              // alone fn_2_1101C (host only)
    const char* SealText(const char* text);         // alone fn_2_110E0 (host only): sealed letters crossed out
    u32 GetMask();                                  // alone fn_2_111F4 (host only)
    void SetMask(u32 mask);                         // fn_3_10DBC
    void GetLetters(u16* letters, s8* params);      // alone fn_2_112D0 (host only)
    void SetLetters(const u16* letters, const s8* params); // fn_3_10E2C (not on the server)
    int Find(int id);                               // fn_3_10E78: the slot of a condition
    void Set(int slot, int id);                     // fn_3_10EB0
    int Remove(int slot);                           // fn_3_10F24: the condition removed
    u8 IsPermanent(int id);                         // fn_3_10FCC (placeholder)

    // The condition in a slot (as an int: compared signed).
    int Id(int slot) { return mSlots[slot]; }
    // Whether it has the condition.
    u8 Has(int id) { return mSlots[Find(id)] == id; }

    virtual void OnAdd(int id) = 0;    // slot 0x08
    virtual void OnRemove(int id) = 0; // slot 0x0C
};

// The client's (CCondition.cpp): creature+0x58 and +0x304.
class CCondition : public Condition {
public:
    CCondition(class CCreature* owner); // fn_3_3A19C
    void Add(int id);                    // fn_3_3A1F4
    void Drop(int id);                   // fn_3_3A23C
    void DropAll();                      // fn_3_3A274
    void Play(int id, int amount);       // fn_3_3A2D0: the text when one starts
    void PlayEnd(int id);                // fn_3_3A5DC: the text when one ends
    const char* SlotText(int id);        // fn_3_3A8D4: the name of the one in id's slot (0: none)

    virtual void OnAdd(int id);    // fn_3_3A9FC
    virtual void OnRemove(int id); // fn_3_3AA34

    /* 0x2C */ class CCreature* mOwner;
};

#endif
