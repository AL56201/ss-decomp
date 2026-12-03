#include <stddef.h>

// clang-format off
__declspec(section ".init") asm void* memcpy(void* dst, const void* src, size_t n) {
    nofralloc
    cmplwi cr1, r5, 0x0
    beqlr cr1
    cmplw cr1, r4, r3
    blt cr1, L_8000453C
    beqlr cr1
    li r6, 0x80
    cmplw cr5, r5, r6
    blt cr5, L_80004484
    clrlwi r9, r4, 29
    clrlwi r10, r3, 29
    subf r8, r10, r3
    dcbt 0, r4
    xor. r11, r10, r9
    bne L_80004520
    andi. r10, r10, 0x7
    beq+ L_8000442C
    li r6, 0x8
    subf r9, r9, r6
    addi r8, r3, 0x0
    mtctr r9
    subf r5, r9, r5
L_80004418:
    lbz r9, 0x0(r4)
    addi r4, r4, 0x1
    stb r9, 0x0(r8)
    addi r8, r8, 0x1
    bdnz L_80004418
L_8000442C:
    srwi r6, r5, 5
    mtctr r6
L_80004434:
    lfd f1, 0x0(r4)
    lfd f2, 0x8(r4)
    lfd f3, 0x10(r4)
    lfd f4, 0x18(r4)
    addi r4, r4, 0x20
    stfd f1, 0x0(r8)
    stfd f2, 0x8(r8)
    stfd f3, 0x10(r8)
    stfd f4, 0x18(r8)
    addi r8, r8, 0x20
    bdnz L_80004434
    andi. r6, r5, 0x1f
    beqlr
    subi r4, r4, 0x1
    mtctr r6
    subi r8, r8, 0x1
L_80004474:
    lbzu r9, 0x1(r4)
    stbu r9, 0x1(r8)
    bdnz L_80004474
    blr
L_80004484:
    li r6, 0x14
    cmplw cr5, r5, r6
    ble cr5, L_80004520
    clrlwi r9, r4, 30
    clrlwi r10, r3, 30
    xor. r11, r10, r9
    bne L_80004520
    li r6, 0x4
    subf r9, r9, r6
    addi r8, r3, 0x0
    subf r5, r9, r5
    mtctr r9
L_800044B4:
    lbz r9, 0x0(r4)
    addi r4, r4, 0x1
    stb r9, 0x0(r8)
    addi r8, r8, 0x1
    bdnz L_800044B4
    srwi r6, r5, 4
    mtctr r6
L_800044D0:
    lwz r9, 0x0(r4)
    lwz r10, 0x4(r4)
    lwz r11, 0x8(r4)
    lwz r12, 0xc(r4)
    addi r4, r4, 0x10
    stw r9, 0x0(r8)
    stw r10, 0x4(r8)
    stw r11, 0x8(r8)
    stw r12, 0xc(r8)
    addi r8, r8, 0x10
    bdnz L_800044D0
    andi. r6, r5, 0xf
    beqlr
    subi r4, r4, 0x1
    mtctr r6
    subi r8, r8, 0x1
L_80004510:
    lbzu r9, 0x1(r4)
    stbu r9, 0x1(r8)
    bdnz L_80004510
    blr
L_80004520:
    subi r7, r4, 0x1
    subi r8, r3, 0x1
    mtctr r5
L_8000452C:
    lbzu r9, 0x1(r7)
    stbu r9, 0x1(r8)
    bdnz L_8000452C
    blr
L_8000453C:
    add r4, r4, r5
    add r12, r3, r5
    li r6, 0x80
    cmplw cr5, r5, r6
    blt cr5, L_800045C8
    clrlwi r9, r4, 29
    clrlwi r10, r12, 29
    xor. r11, r10, r9
    bne L_8000464C
    andi. r10, r10, 0x7
    beq+ L_80004578
    mtctr r10
L_8000456C:
    lbzu r9, -0x1(r4)
    stbu r9, -0x1(r12)
    bdnz L_8000456C
L_80004578:
    subf r5, r10, r5
    srwi r6, r5, 5
    mtctr r6
L_80004584:
    lfd f1, -0x8(r4)
    lfd f2, -0x10(r4)
    lfd f3, -0x18(r4)
    lfd f4, -0x20(r4)
    subi r4, r4, 0x20
    stfd f1, -0x8(r12)
    stfd f2, -0x10(r12)
    stfd f3, -0x18(r12)
    stfdu f4, -0x20(r12)
    bdnz L_80004584
    andi. r6, r5, 0x1f
    beqlr
    mtctr r6
L_800045B8:
    lbzu r9, -0x1(r4)
    stbu r9, -0x1(r12)
    bdnz L_800045B8
    blr
L_800045C8:
    li r6, 0x14
    cmplw cr5, r5, r6
    ble cr5, L_8000464C
    clrlwi r9, r4, 30
    clrlwi r10, r12, 30
    xor. r11, r10, r9
    bne L_8000464C
    andi. r10, r10, 0x7
    beq+ L_800045FC
    mtctr r10
L_800045F0:
    lbzu r9, -0x1(r4)
    stbu r9, -0x1(r12)
    bdnz L_800045F0
L_800045FC:
    subf r5, r10, r5
    srwi r6, r5, 4
    mtctr r6
L_80004608:
    lwz r9, -0x4(r4)
    lwz r10, -0x8(r4)
    lwz r11, -0xc(r4)
    lwz r8, -0x10(r4)
    subi r4, r4, 0x10
    stw r9, -0x4(r12)
    stw r10, -0x8(r12)
    stw r11, -0xc(r12)
    stwu r8, -0x10(r12)
    bdnz L_80004608
    andi. r6, r5, 0xf
    beqlr
    mtctr r6
L_8000463C:
    lbzu r9, -0x1(r4)
    stbu r9, -0x1(r12)
    bdnz L_8000463C
    blr
L_8000464C:
    mtctr r5
L_80004650:
    lbzu r9, -0x1(r4)
    stbu r9, -0x1(r12)
    bdnz L_80004650
    blr
}
// clang-format on

__declspec(section ".init") void __fill_mem(void* dst, int val, size_t n) {
    unsigned long v = (unsigned char)val;
    unsigned long i;

    ((unsigned char*)dst) = ((unsigned char*)dst) - 1;

    if (n >= 32) {
        i = (~(unsigned long)dst) & 3;

        if (i) {
            n -= i;

            do {
                *++(((unsigned char*)dst)) = v;
            } while (--i);
        }

        if (v)
            v |= v << 24 | v << 16 | v << 8;

        ((unsigned long*)dst) = ((unsigned long*)(((unsigned char*)dst) + 1)) - 1;

        i = n >> 5;

        if (i) {
            do {
                *++((unsigned long*)dst) = v;
                *++((unsigned long*)dst) = v;
                *++((unsigned long*)dst) = v;
                *++((unsigned long*)dst) = v;
                *++((unsigned long*)dst) = v;
                *++((unsigned long*)dst) = v;
                *++((unsigned long*)dst) = v;
                *++((unsigned long*)dst) = v;
            } while (--i);
        }

        i = (n & 31) >> 2;

        if (i) {
            do {
                *++((unsigned long*)dst) = v;
            } while (--i);
        }

        ((unsigned char*)dst) = ((unsigned char*)(((unsigned long*)dst) + 1)) - 1;

        n &= 3;
    }

    if (n)
        do {
            *++((unsigned char*)dst) = v;
        } while (--n);

    return;
}

__declspec(section ".init") void* memset(void* dst, int val, size_t n) {
    __fill_mem(dst, val, n);

    return dst;
}

__declspec(weak) size_t strlen(const char* str) {
    size_t len = -1;
    const unsigned char* p = (const unsigned char*)str - 1;

    do {
        len++;
    } while (*++p);

    return len;
}
