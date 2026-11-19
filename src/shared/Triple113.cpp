// One of three fields by index, or 0 (alone unk_1134CC, server unk_077764).
// Names are placeholders.
#include "types.h"

struct Triple {
    void* mItems[3];
};

void* TripleAt(Triple* t, int i) {
    switch (i) {
    case 0:
        return t->mItems[0];
    case 1:
        return t->mItems[1];
    case 2:
        return t->mItems[2];
    }
    return 0;
}
