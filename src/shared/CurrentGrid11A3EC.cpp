// The current cell grid (alone CurrentGrid11A3EC, server CurrentGrid11A3EC). Names are
// placeholders.
#include "types.h"

extern "C" void GameHeapFree(void* p); // frees heap memory (main.dol)

struct GridData {
    u16 mLimit; // cell values at or above this read as -1
    u16 mRows;
    u16 mCols;
};
struct Grid { // Grid00B044.cpp
    Grid() : mData(0) {}

    void Set(GridData* data);
    u16 Get(int row, int col);

    GridData* mData;
};

static Grid sCurrentGrid;

void CurrentGridNop() {}

void SetCurrentGrid(GridData* data) {
    sCurrentGrid.Set(data);
}

void FreeCurrentGrid() {
    if (sCurrentGrid.mData) {
        GameHeapFree(sCurrentGrid.mData);
    }
    sCurrentGrid.mData = 0;
}

int CurrentGridCell(int row, int col) {
    if (row < 0) {
        while (true) {
        }
    }
    GridData* d = sCurrentGrid.mData;
    if (row >= d->mRows) {
        while (true) {
        }
    }
    if (col < 0) {
        while (true) {
        }
    }
    if (col >= d->mCols) {
        while (true) {
        }
    }
    u16 value = sCurrentGrid.Get(row, col);
    return value < sCurrentGrid.mData->mLimit ? value : -1;
}
