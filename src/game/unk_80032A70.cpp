// main.dol 0x80032A70-0x80032B5C: a one-line wrapper around the game's heap
// free (fn_80018378), called from unk_80032C28.

extern "C" {
void fn_80018378(void* p);

void fn_80032A70(void* p) {
    fn_80018378(p);
}
}
