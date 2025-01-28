/*
 * file:        emulate-soln.c
 * description: solution to Lab 1
 */

#include <stdio.h>
#include <stdlib.h>

#include "lab1.h"

void store2(struct cpu *cpu, uint16_t data, uint16_t addr) {
    cpu->memory[addr] = data & 0xFF;
    cpu->memory[addr+1] = (data >> 8) & 0xFF;
}

uint16_t load2(struct cpu *cpu, uint16_t addr) {
    return (cpu->memory[addr] | (cpu->memory[addr+1] << 8));
}


/* emulate(struct cpu*) - emulate a single instruction
 *     - returns 1 for halt, 0 for no halt 
 */
bool emulate(struct cpu *cpu)
{
    uint16_t insn = load2(cpu, cpu->PC);
    uint16_t op = (insn >> 9) & 7;
    uint16_t c = (insn >> 6) & 7;
    uint16_t b = (insn >> 3) & 7;
    uint16_t a = insn & 7;
    
    if ((insn & 0xF000) == 0x1000) {
        cpu->R[a] = load2(cpu, (cpu->PC + 2));
        cpu->PC = cpu->PC + 4;
        return false; /* SET */
    }
    else if ((insn & 0xF000) == 0x2000) {
        int is_indirect = ((insn & 0x0800) != 0);
        int is_byte = ((insn & 0x0400) != 0);

        if (is_indirect) {
            uint16_t address1 = cpu->R[b];
            if(is_byte) {
                cpu->R[a] = load2(cpu, address1) & 0xFF;
            }
            else if (!is_byte) {
                cpu->R[a] = load2(cpu, address1);
            }
            cpu->PC = cpu->PC + 2;
        }
        else if (!is_indirect) {
            uint16_t address2 = load2(cpu, cpu->PC + 2);
            if(is_byte) {
                cpu->R[a] = load2(cpu, address2) & 0xFF;
            }
            else if (!is_byte) {
                cpu->R[a] = load2(cpu, address2);
            }
            cpu->PC = cpu->PC + 4;
        }
        return false; /* LOAD */
    }
    else if ((insn & 0xF000) == 0x3000) {
        int is_indirect = ((insn & 0x0800) != 0);
        int is_byte = ((insn & 0x0400) != 0);
        uint16_t address = cpu->R[a];

        if (is_indirect) {
            if(is_byte) {
                cpu->R[b] = load2(cpu, address) & 0xFF;
            }
            else if (!is_byte) {
                cpu->R[b] = load2(cpu, address);
            }
            cpu->PC = cpu->PC + 2;
        }
        else if (!is_indirect) {
            uint16_t stored = load2(cpu, cpu->PC + 2);
            if(is_byte) {
                store2(cpu, address & 0xFF, cpu->memory[cpu->PC + 2]);
            }
            else if (!is_byte) {
                store2(cpu, address, cpu->memory[cpu->PC + 2]);
            }
            cpu->PC = cpu->PC + 4;
        }
        return false; /* STORE */
    }
    else if ((insn & 0xF000) == 0x4000) {
        uint16_t d = (insn >> 4) & 7;
        uint16_t s = insn& 7;
        if(s == 8) {
            cpu->R[d] = cpu->SP;
        }
        else if (d == 8) {
            printf("%d", cpu->R[s]);
            cpu->SP = cpu->R[s];
        }
        else {
            cpu->R[d] = cpu->R[s];
        }
        cpu->PC = cpu->PC + 2;
        return false; /* MOVE */
    }
    else if ((insn & 0xF000) == 0x5000) {
        uint16_t result;
        if ((insn & 0x0E00) == 0x0000) {
            result = cpu->R[a] + cpu->R[b];
            cpu->R[c] = result;
            cpu->N = result < 0;
            cpu->Z = result == 0;
        } /* ADD */
        if ((insn & 0x0E00) == 0x0200) {
            result = cpu->R[a] - cpu->R[b];
            cpu->R[c] = result;
            cpu->N = result < 0;
            cpu->Z = result == 0;
        }/* SUB */
        if ((insn & 0x0E00) == 0x0400) {
            result = cpu->R[a] & cpu->R[b];
            cpu->R[c] = result;
            cpu->N = result < 0;
            cpu->Z = result == 0;
        }/* AND */
        if ((insn & 0x0E00) == 0x0600) {
            result = cpu->R[a] | cpu->R[b];
            cpu->R[c] = result;
            cpu->N = result < 0;
            cpu->Z = result == 0;
        }/* OR */
        if ((insn & 0x0E00) == 0x0800) {
            result = cpu->R[a] ^ cpu->R[b];
            cpu->R[c] = result;
            cpu->N = result < 0;
            cpu->Z = result == 0;
        }/* XOR */
        if ((insn & 0x0E00) == 0x0A00) {
            cpu->R[c] = cpu->R[a] >> cpu->R[b];
            cpu->N = result < 0;
            cpu->Z = result == 0;
        }/* SHIFT right */
        if ((insn & 0x0E00) == 0x0C00) {
            if (cpu->R[a] - cpu->R[b] < 0) {
                cpu->N = 1;
                cpu->Z = 0;
            }
            else if(cpu->R[a] - cpu->R[b] == 0) {
                cpu->N = 0;
                cpu->Z = 1;
            }
        }/* CMP */
        if ((insn & 0x0E00) == 0x0E00) {
            if (cpu->R[a] < 0) {
                cpu->N = 1;
                cpu->Z = 0;
            }
            else if(cpu->R[a] == 0) {
                cpu->N = 0;
                cpu->Z = 1;
            }
        }/* TEST */
        cpu->PC = cpu->PC + 2;
        return false; /* ALU */
    }
    else if ((insn & 0xF000) == 0x6000) {
        uint16_t ccc = (insn >> 9) & 7;
        bool jump_cond = false;

        switch (ccc)
        {
        case 0:
            jump_cond = true;
            break;
        case 1:
            jump_cond = cpu->Z;
            break;
        case 2:
            jump_cond = !cpu->Z;
            break;
        case 3:
            jump_cond = cpu->N;
            break;
        case 4:
            jump_cond = !(cpu->Z &cpu->N);
            break;
        case 5:
            jump_cond = cpu->Z | cpu->N;
            break;
        case 6:
            jump_cond = !cpu->N;
            break;
        case 7:
            fprintf(stderr, "Illegal instruction");
            exit(1);
        }

        if(jump_cond) {
            cpu->PC = load2(cpu, cpu->PC + 2);
        }
        else {
            cpu->PC = cpu->PC + 4;
        }
        return false; /* JMP_ABS */
    }
    else if ((insn & 0xF000) == 0x7000) {
        uint16_t ccc = (insn >> 9) & 7;
        bool jump_cond = false;

        switch (ccc)
        {
        case 0:
            jump_cond = true;
            break;
        case 1:
            jump_cond = cpu->Z;
            break;
        case 2:
            jump_cond = !cpu->Z;
            break;
        case 3:
            jump_cond = cpu->N;
            break;
        case 4:
            jump_cond = !(cpu->Z &cpu->N);
            break;
        case 5:
            jump_cond = cpu->Z | cpu->N;
            break;
        case 6:
            jump_cond = !cpu->N;
            break;
        case 7:
            fprintf(stderr, "Illegal instruction");
            exit(1);
        }

        if(jump_cond) {
            cpu->PC = cpu->R[a];
        }
        else {
            cpu->PC = cpu->PC + 4;
        }
        return false; /* JMP_IND */
    }
    else if ((insn & 0xF000) == 0x8000) {
        cpu->SP = cpu->SP - 2;
        store2(cpu, cpu->PC + 4, cpu->SP);
        cpu->PC = load2(cpu, cpu->PC + 2);
        return false; /* CALL absolute*/
    }
    else if ((insn & 0xF000) == 0x9000) {
        cpu->SP = cpu->SP - 2;
        store2(cpu, cpu->PC + 2, cpu->SP);
        cpu->PC = cpu->R[a];
        return false; /* CALL reg indirect */
    }
    else if ((insn & 0xF000) == 0xA000) {
        cpu->PC = load2(cpu, cpu->SP);
        cpu->SP = cpu->SP + 2;
        return false; /* RET */
    }
    else if ((insn & 0xF000) == 0xB000) {
        cpu->SP = cpu->SP - 2;
        store2(cpu, cpu->R[a], cpu->SP);
        cpu->PC = cpu->PC + 2;
        return false; /* PUSH */
    }
    else if ((insn & 0xF000) == 0xC000) {
        cpu->R[a] = load2(cpu, cpu->SP);
        cpu->SP = cpu->SP + 2;
        cpu->PC = cpu->PC + 2;
        return false; /* POP */
    }
    else if ((insn & 0xF000) == 0xD000) {
        cpu->R[a] = fgetc(stdin);
        cpu->PC = cpu->PC + 2;
        return false; /* IN */
    }
    else if ((insn & 0xF000) == 0xE000) {
        printf("%d", cpu->R[a] & 0xFF);
        fputc(cpu->R[a] & 0xFF, stdout);
        cpu->PC = cpu->PC + 2;
        return false; /* OUT */
    }
    else if ((insn & 0xF000) == 0xF000) {
        return true; /* HALT */
    }
}
