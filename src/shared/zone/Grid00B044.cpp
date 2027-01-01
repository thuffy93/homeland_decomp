// A 2D grid of 8- or 16-bit cells (alone Grid00B044, server Grid00B044).
// Names are placeholders.
#include "types.h"

struct GridData {
    u16 mLimit;
    u16 mRows;
    u16 mCols;
    u16 mCellSize;
    u8 mCells[1];
};

struct Grid {
    void Set(GridData* data);
    u16 Get(int row, int col);

    GridData* mData;
};

void Grid::Set(GridData* data) {
    mData = data;
}

u16 Grid::Get(int row, int col) {
    GridData* d;
    if (row < 0 || row >= (d = mData)->mRows) {
        while (true) {
        }
    }
    if (col < 0 || col >= d->mCols) {
        while (true) {
        }
    }
    int size = d->mCellSize;
    u8* cells = d->mCells;
    int index = size * (col + row * d->mCols);
    switch (size) {
    case 1:
        return cells[index];
    case 2:
        return *(u16*)(cells + index);
    }
    return 0xFFFF;
}
