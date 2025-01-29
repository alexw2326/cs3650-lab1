#include <stdio.h>
#include <assert.h>

#include "lab1.h"

/* these functions are already provided in emulate.c
 */
extern void store2(struct cpu *cpu, uint16_t data, uint16_t addr);
extern uint16_t load2(struct cpu *cpu, uint16_t addr);

/* set all registers, flags, and memory to zero
 */
void zerocpu(struct cpu *cpu)
{
    cpu->Z = cpu->N = 0;
    cpu->PC = cpu->SP = 0;
    for (int i = 0; i < 8; i++)
        cpu->R[i] = 0;
    memset(cpu->memory, 0, 64*1024);
}

/* 0000 : 5073 : ADD R3 + R6 -> R1
 */
void test1(struct cpu *cpu)
{
    zerocpu(cpu);
    cpu->R[3] = 5;
    cpu->R[6] = 10;
    store2(cpu, 0x5073, 0);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->R[1] == 15);
    assert(!cpu->N);
    assert(!cpu->Z);
}

/* 0002 : 3402 0008 : STORE.B R2 -> *0x0008
 */
void test2(struct cpu *cpu)
{
    zerocpu(cpu);
    cpu->R[2] = 0x1234;
    store2(cpu, 0x3402, 0);
    store2(cpu, 0x0008, 2);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->R[2] == 0x1234);
    assert(cpu->memory[0x0007] == 0); /* not here */
    assert(cpu->memory[0x0008] == 0x34); /* store single byte here */
    assert(cpu->memory[0x0009] == 0); /* not here */
}

/* 0004 : 52CA : SUB R2 - R1 -> R3
*/
void test3(struct cpu *cpu) {
    zerocpu(cpu);
    cpu->R[2] = 20;
    cpu->R[1] = 10;
    store2(cpu, 0x52CA, 0);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->R[3] == 10);
    assert(!cpu->N);
    assert(!cpu->Z);
}

/* 0006 : 55A2 : AND R2 & R4 -> R6
*/
void test4(struct cpu * cpu) {
    zerocpu(cpu);
    cpu->R[2] = true;
    cpu->R[4] = false;
    store2(cpu, 0x55A2, 0);

    int val = emulate(cpu);
    assert(val == 0);
    assert(!cpu->R[6]);
    assert(!cpu->N);
    assert(cpu->Z);
}

/* 0008 : 5759 : OR R1 | R3 -> R5
*/
void test5(struct cpu *cpu) {
    zerocpu(cpu);
    cpu->R[1] = false;
    cpu->R[3] = true;
    store2(cpu, 0x5759, 0);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->R[5]);
    assert(!cpu->N);
    assert(!cpu->Z);
}

/* 0010 : 591A : XOR R2 ^ R3 -> R4
*/
void test6(struct cpu *cpu) {
    zerocpu(cpu);
    cpu->R[2] = false;
    cpu->R[3] = false;
    store2(cpu, 0x591A, 0);

    int val = emulate(cpu);
    assert(val == 0);
    assert(!cpu->R[4]);
    assert(!cpu->N);
    assert(cpu->Z);
}

/* 0012 : 5BD1 : SHIFTR R1 >> R2 -> R7
*/
void test7(struct cpu * cpu) {
    zerocpu(cpu);
    cpu->R[1] = 10;
    cpu->R[2] = 1;
    store2(cpu, 0x5BD1, 0);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->R[7] == 5);
    assert(!cpu->N);
    assert(cpu->Z);
}

/* 0014 : 5C33 : CMP R3 - R6
*/
void test8(struct cpu *cpu) {
    zerocpu(cpu);
    cpu->R[3] = 1;
    cpu->R[6] = 5;
    store2(cpu, 0x5C33, 0);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->N);
    assert(!cpu->Z);
}

/* 0016 : 5E03 : TEST R3
*/
void test9(struct cpu *cpu) {
    zerocpu(cpu);
    cpu->R[3] = 0;
    store2(cpu, 0x5E03, 0);

    int val = emulate(cpu);
    assert(val == 0);
    assert(!cpu->N);
    assert(cpu->Z);
}

/* 0018 : 1002 1234 : SET R2 = 0x1234
*/
void test10(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x1002, 0);
    store2(cpu, 0x1234, 2);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->R[2] == 0x1234);
}

/* 0020 : 2402 5678 : LOAD.B R2 <- *0x5678
 */
void test11(struct cpu *cpu)
{
    zerocpu(cpu);
    store2(cpu, 0x2402, 0);
    store2(cpu, 0x5678, 2);
    store2(cpu, 0x1234, 0x5678);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->R[2] == 0x34);
}

/* 0022 : 282B : LOAD R3 <- *R5
 */
void test12(struct cpu *cpu)
{
    zerocpu(cpu);
    store2(cpu, 0x282B, 0);
    cpu->R[5] = 0x2345;
    store2(cpu, 0x1234, cpu->R[5]);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->R[3] == 0x1234);
}

/* 0024 : 382B : STORE R3 -> *R5
 */
void test13(struct cpu *cpu)
{
    zerocpu(cpu);
    store2(cpu, 0x382B, 0);
    cpu->R[3] = 0x2345;
    cpu->R[5] = 0x2233;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->memory[0x2233] == 0x45);
}

/*0026 : F000 : HALT
*/
void test14(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0xF000, 0);

    int val = emulate(cpu);
    assert(val == 1);
}

/*0028 : B004 : PUSH R4
*/
void test15(struct cpu *cpu) {
    zerocpu(cpu);
    cpu->SP += 4;
    store2(cpu, 0xB004, 0);
    cpu->R[4] = 0x1234;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->SP == 2);
    assert(cpu->memory[cpu->SP] == 0x34);
    assert(cpu->memory[cpu->SP + 1] == 0x12);
}

/*0030 : C004 : POP R4
*/
void test16(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0xC004, 0);
    cpu->SP += 2;
    store2(cpu, 0x1234, 2);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->R[4] == 0x1234);
}

/*0032 : A000 : RET
*/
void test17(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0xA000, 0);
    cpu->SP += 2;
    store2(cpu, 0x0743, cpu->SP);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->SP == 4);
    assert(cpu->PC == 0x0743);
}

/*0034 : 9007 : CALL R7
*/
void test18(struct cpu *cpu) {
    zerocpu(cpu);
    cpu->SP += 4;
    store2(cpu, 0x9007, 0);
    cpu->R[7] = 0x8976;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->memory[2] == 2);
    assert(cpu->PC == 0x8976);
}

/*0036 : 8000 1234 : CALL 0x1234
*/
void test19(struct cpu *cpu) {
    zerocpu(cpu);
    cpu->SP += 8;
    store2(cpu, 0x8000, 0);
    store2(cpu, 0x1234, 2);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->memory[6] == 4);
    assert(cpu->PC == 0x1234);
}

/*0038 : 4051 : MOVE R1 -> R5
*/
void test20(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x4051, 0);
    cpu->R[1] = 0x6437;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->R[5] == 0x6437);
}

/*0040 : 4081 : MOVE R1 -> SP
*/
void test21(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x4081, 0);
    cpu->R[1] = 0x6437;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->SP == 0x6437);
}

/*0042 : 4018 : MOVE SP -> R1
*/
void test22(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x4018, 0);
    cpu->SP += 4;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->R[1] == 4);
}

/*0044 : 6000 1234 : JMP 0x1234
*/
void test23(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x6000, 0);
    store2(cpu, 0x1234, 2);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->PC == 0x1234);
}

/*0046 : 7203 : JMP_Z *R3
*/
void test24(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x7203, 0);
    cpu->R[3] = 0x4573;
    cpu->Z = 1;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->PC == 0x4573);
}

/*0048 : 6400 3784 : JMP_NZ 0x3784
*/
void test25(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x6400, 0);
    store2(cpu, 0x3784, 2);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->PC == 0x3784);
}

/*0050 : 7605 : JMP_LT *R5
*/
void test26(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x7605, 0);
    cpu->N = 1;
    cpu->R[5] = 0x9023;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->PC == 0x9023);
}

/*0052 : 6800 7835 : JMP_GT 0x7835
*/
void test27(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x6800, 0);
    store2(cpu, 0x7835, 2);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->PC == 0x7835);
}

/*0054 : 7A06 : JMP_LE *R6
*/
void test28(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x7A06, 0);
    cpu->Z = 1;
    cpu->R[6] = 0x2387;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->PC == 0x2387);
}

/*0056 : 6C00 7453 : JMP_GE 0x7453
*/
void test29(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x6C00, 0);
    store2(cpu, 0x7453, 2);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->PC == 0x7453);
}

/*0058 : 7202 : JMP_Z *R2
*/
void test30(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x7202, 0);

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->PC == 4);
}

/*0060 : 3001 1010 : STORE R1 -> *0x1010
*/
void test31(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x3001, 0);
    store2(cpu, 0x1010, 2);
    cpu->R[1] = 0x1234;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->memory[0x1010] == 0x34);
}

/*0062 : 3823 : STORE R3 -> *R4
*/
void test32(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x3823, 0);
    cpu->R[3] = 0x2345;
    cpu->R[4] = 0x1122;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->memory[0x1122] == 0x45);
}

/*0064 : 3C26 : STORE.B R6 -> *R4
*/
void test33(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x3C26, 0);
    cpu->R[6] = 0x4321;
    cpu->R[4] = 0x0142;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->memory[0x0142] == 0x21);
}

/*0066 : 50D1 : ADD R1 + R2 -> R3
*/
void test34(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x50D1, 0);
    cpu->R[1] = 0x7044;
    cpu->R[2] = 0x6123;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->R[3] == 0xD167);
    assert(cpu->N);
}

/*0068 : 5562 : AND R2 & R4 -> R5
*/
void test35(struct cpu *cpu) {
    zerocpu(cpu);
    store2(cpu, 0x5562, 0);
    cpu->R[2] = 0xCCCC;
    cpu->R[4] = 0xF0F0;

    int val = emulate(cpu);
    assert(val == 0);
    assert(cpu->R[5] == 0xC0C0);
    assert(cpu->N);
    assert(!cpu->Z);
}

struct cpu cpu;

int main(int argc, char **argv)
{
    test1(&cpu);
    test2(&cpu);
    test3(&cpu);
    test4(&cpu);
    test5(&cpu);
    test6(&cpu);
    test7(&cpu);
    test8(&cpu);
    test9(&cpu);
    test10(&cpu);
    test11(&cpu);
    test12(&cpu);
    test13(&cpu);
    test14(&cpu);
    test15(&cpu);
    test16(&cpu);
    test17(&cpu);
    test18(&cpu);
    test19(&cpu);
    test20(&cpu);
    test21(&cpu);
    test22(&cpu);
    test23(&cpu);
    test24(&cpu);
    test25(&cpu);
    test26(&cpu);
    test27(&cpu);
    test28(&cpu);
    test29(&cpu);
    test30(&cpu);
    test31(&cpu);
    test32(&cpu);
    test33(&cpu);
    test34(&cpu);
    test35(&cpu);

    printf("all tests PASS\n");
}
