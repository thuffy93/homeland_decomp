// The REL's copy of the runtime's global destructor chain (every REL;
// start has no __register_global_object; main.dol's is Runtime.PPCEABI.H/global_destructor_chain.c).
#include "types.h"
#include "game/common.h"

struct DestructorChain {
    DestructorChain* next;
    void* destructor;
    void* object;
};

extern "C" {
DestructorChain* __global_destructor_chain;

#ifndef MODULE_START
void* __register_global_object(void* object, void* destructor, void* regmem) {
    ((DestructorChain*)regmem)->next = __global_destructor_chain;
    ((DestructorChain*)regmem)->destructor = destructor;
    ((DestructorChain*)regmem)->object = object;
    __global_destructor_chain = (DestructorChain*)regmem;
    return object;
}
#endif

void __destroy_global_chain() {
    DestructorChain* iter;
    while ((iter = __global_destructor_chain) != 0) {
        __global_destructor_chain = iter->next;
        ((void (*)(void*, short))iter->destructor)(iter->object, -1);
    }
}
}

__declspec(section ".dtors") static void* const __destroy_global_chain_reference = (void*)__destroy_global_chain;
