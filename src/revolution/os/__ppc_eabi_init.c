#include <stddef.h>

#include "rvl/OS/__ppc_eabi_init.h"

#include "rvl/OS.h"

typedef void (*funcptr_t)(void);

static void __init_cpp(void);

extern funcptr_t _ctors[];
extern funcptr_t _dtors[];

void __OSPSInit(void);
void __OSFPRInit(void);
void __OSCacheInit(void);
void PPCHalt(void);


asm void __init_hardware(void) {
    // clang-format off
    nofralloc
    mfmsr r0
    ori r0, r0, 0x2000
    mtmsr r0
    mflr r31
    bl __OSPSInit
    bl __OSFPRInit
    bl __OSCacheInit
    mtlr r31
    blr
    // clang-format on
}

asm void __flush_cache(register void *addr, register size_t size) {
    // clang-format off
    nofralloc
    lis r5, 0xFFFF
    ori r5, r5, 0xFFF1
    and r5, r5, addr
    subf r3, r5, addr
    add size, size, r3
loop:
    dcbst 0, r5
    sync
    icbi 0, r5
    addic r5, r5, 8
    subic. size, size, 8
    bge loop
    isync
    blr
    // clang-format on
}

// A plain `__init_cpp();` body is either inlined or turned into a tail call
// (`b __init_cpp`) by every MWCC version tried; the original keeps its frame.
asm void __init_user(void) {
    // clang-format off
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl __init_cpp
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
    // clang-format on
}

static void __init_cpp(void) {
    funcptr_t *ctor;
    for (ctor = _ctors; *ctor; ctor++) {
        (*ctor)();
    }
}

void exit(int status) {
    funcptr_t *dtor;
    for (dtor = _dtors; *dtor; dtor++) {
        (*dtor)();
    }
    PPCHalt();
}
