#ifndef GAME_MAIN_CELLARRAY_H
#define GAME_MAIN_CELLARRAY_H

// Fixed-capacity pool of equal-sized cells with a "used" byte per cell.
// The class name comes from its RTTI string ("CellArray"); its methods are in
// unk_80018CF0 (vtable 0x800F73FC: Init 0x80018D60, Create 0x80018E80,
// Release 0x80018F38, 0x800191BC) and the iterator in unk_80019344.
// Member and method names are guesses.
class CellArray {
public:
    /* 0x00 */ u8 mFlags;  // bit 0: set up, bit 1: owns its memory
    /* 0x04 */ u8* mCells;
    /* 0x08 */ char* mUsed; // one byte per cell
    /* 0x0C */ u32 mCellSize;
    /* 0x10 */ u32 mCount;
    /* 0x14 */ // vtable (data members are declared first)

    // Walks the used cells.
    class Iterator {
    public:
        Iterator(CellArray* array);
        void First();
        bool IsEnd() const;
        void* Get() const;
        void Next();
        void SkipUnused();

        /* 0x0 */ CellArray* mArray;
        /* 0x4 */ u32 mIndex;
    };
};

#endif
