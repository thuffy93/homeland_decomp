/* AVE-TCP: a name-to-value lookup over a null-terminated table, plus two
 * stubs. Names are placeholders. */
#include "types.h"

typedef struct NamedEntry {
    const char* name;
    void* value;
} NamedEntry;

extern NamedEntry lbl_80175F38[];
int fn_800748A0(const char* a, const char* b); /* compares two names (0: equal) */

void fn_80071F20(void) {
}

int fn_80071F24(void) {
    return 0;
}

void* fn_80071F2C(const char* key) {
    NamedEntry* p = lbl_80175F38;
    while (p->name) {
        if (fn_800748A0(key, p->name) == 0) {
            return p->value;
        }
        p++;
    }
    return 0;
}

void fn_80071F98(void) {
}
