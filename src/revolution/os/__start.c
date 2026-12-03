#include <stddef.h>

#include "common.h"

#include "PowerPC_EABI_Support/Runtime/Inc/__ppc_eabi_linker.h"

void OSInit(void);
void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu);
void InitMetroTRK(void);
void InitMetroTRK_BBA(void);
void __init_user(void);
void exit(int status);
int main(int argc, char **argv);
void *memcpy(void *dst, const void *src, size_t n);
void *memset(void *dst, int val, size_t n);
DECL_SECTION(".init") void __init_hardware(void);
DECL_SECTION(".init") void __flush_cache(void *, size_t);

DECL_SECTION(".init") static void __init_registers(void);
DECL_SECTION(".init") static void __init_data(void);
DECL_SECTION(".init") static void __my_flush_cache(register void *addr, register size_t size);

static u8 Debug_BBA;

DECL_SECTION(".init") static void __check_pad3(void) {
    if ((*(u16 *)0x800030E4 & 0xEEF) == 0xEEF) {
        OSResetSystem(0, 0, 0);
    }
}

DECL_SECTION(".init") static void __set_debug_bba(void) {
    Debug_BBA = 1;
}

DECL_SECTION(".init") static u8 __get_debug_bba(void) {
    return Debug_BBA;
}

DECL_SECTION(".init") DECL_WEAK asm void __start(void) {
    // clang-format off
    nofralloc
    bl __init_registers
    bl __init_data
    bl __init_hardware
    li r0, -1
    stwu r1, -8(r1)
    stw r0, 4(r1)
    stw r0, 0(r1)
    li r0, 0
    lis r6, 0x8000
    addi r6, r6, 0x44
    stw r0, 0(r6)
    lis r6, 0x8000
    addi r6, r6, 0xF4
    lwz r6, 0(r6)
    cmplwi r6, 0
    beq _check_bi2
    lwz r7, 0xC(r6)
    b _check_debug

_check_bi2:
    lis r5, 0x8000
    addi r5, r5, 0x34
    lwz r5, 0(r5)
    cmplwi r5, 0
    beq _goto_main
    lis r7, 0x8000
    addi r7, r7, 0x30E8
    lwz r7, 0(r7)

_check_debug:
    li r5, 0
    cmplwi r7, 2
    beq _init_trk
    cmplwi r7, 3
    li r5, 1
    beq _init_trk
    cmplwi r7, 4
    bne _goto_main
    li r5, 2
    bl __set_debug_bba
    b _goto_main

_init_trk:
    lis r6, InitMetroTRK@ha
    addi r6, r6, InitMetroTRK@l
    mtlr r6
    blrl

_goto_main:
    lis r6, 0x8000
    addi r6, r6, 0xF4
    lwz r5, 0(r6)
    cmplwi r5, 0
    beq+ _no_args
    lwz r6, 8(r5)
    cmplwi r6, 0
    beq+ _no_args
    add r6, r5, r6
    lwz r14, 0(r6)
    cmplwi r14, 0
    beq _no_args
    addi r15, r6, 4
    mtctr r14
_loop:
    addi r6, r6, 4
    lwz r7, 0(r6)
    add r7, r7, r5
    stw r7, 0(r6)
    bdnz _loop
    lis r5, 0x8000
    addi r5, r5, 0x34
    clrrwi r7, r15, 5
    stw r7, 0(r5)
    lis r5, 0x8000
    addi r5, r5, 0x3110
    clrrwi r7, r15, 5
    stw r7, 0(r5)
    b _end_of_parse_args

_no_args:
    li r14, 0
    li r15, 0

_end_of_parse_args:
    bl OSInit
    lis r4, 0x8000
    addi r4, r4, 0x30E6
    lhz r3, 0(r4)
    andi. r5, r3, 0x8000
    beq _check_pad
    andi. r3, r3, 0x7FFF
    cmplwi r3, 1
    bne _skip_pad

_check_pad:
    bl __check_pad3

_skip_pad:
    bl __get_debug_bba
    cmplwi r3, 1
    bne _skip_bba
    bl InitMetroTRK_BBA

_skip_bba:
    bl __init_user
    mr r3, r14
    mr r4, r15
    bl main
    b exit
    // clang-format on
}

DECL_SECTION(".init") static asm void __my_flush_cache(register void *addr, register size_t size) {
    // clang-format off
    nofralloc
    cmplwi size, 0
    blelr
    clrlwi r5, addr, 27
    add size, size, r5
    addi size, size, 0x1F
    srwi size, size, 5
    mtctr size
_loop:
    dcbf 0, addr
    addi addr, addr, 0x20
    bdnz _loop
    mfspr r6, 1008
    ori r7, r6, 8
    mtspr 1008, r7
    isync
    sync
    mtspr 1008, r6
    blr
    // clang-format on
}

DECL_SECTION(".init") static asm void __init_registers(void) {
    // clang-format off
    nofralloc
    li r0, 0
    li r3, 0
    li r4, 0
    li r5, 0
    li r6, 0
    li r7, 0
    li r8, 0
    li r9, 0
    li r10, 0
    li r11, 0
    li r12, 0
    li r14, 0
    li r15, 0
    li r16, 0
    li r17, 0
    li r18, 0
    li r19, 0
    li r20, 0
    li r21, 0
    li r22, 0
    li r23, 0
    li r24, 0
    li r25, 0
    li r26, 0
    li r27, 0
    li r28, 0
    li r29, 0
    li r30, 0
    li r31, 0
    lis r1, _stack_addr@h
    ori r1, r1, _stack_addr@l
    lis r2, _SDA2_BASE_@h
    ori r2, r2, _SDA2_BASE_@l
    lis r13, _SDA_BASE_@h
    ori r13, r13, _SDA_BASE_@l
    blr
    // clang-format on
}

inline static void __copy_rom_section(void *dst, const void *src, size_t size) {
    if (size && dst != src) {
        memcpy(dst, src, size);
        __flush_cache(dst, size);
    }
}

inline static void __init_bss_section(void *dst, size_t size) {
    if (size) {
        memset(dst, 0, size);
        __my_flush_cache(dst, size);
    }
}

DECL_SECTION(".init") static void __init_data(void) {
    __rom_copy_info *rci;
    __bss_init_info *bii;

    rci = _rom_copy_info;
    while (TRUE) {
        if (rci->size == 0) {
            break;
        }
        __copy_rom_section(rci->addr, rci->rom, rci->size);
        rci++;
    }

    bii = _bss_init_info;
    while (TRUE) {
        if (bii->size == 0) {
            break;
        }
        __init_bss_section(bii->addr, bii->size);
        bii++;
    }
}
