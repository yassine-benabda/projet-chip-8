#include <processor.h>
#include <Ram.h>
#

void instruction_loop(struct Processor *processor) {
    uint16_t Instruction = fetch_stage(processor);
    struct decoded_instruction decoded_instruction  = decode_stage(processor, Instruction);
    execute_stage(processor, decoded_instruction);
}

uint16_t fetch_stage(struct Processor *processor) {
    // Fetch the instruction from RAM at the current PC
    uint16_t instruction = (Read_Ram(processor->ram, processor->PC) << 8) | Read_Ram(processor->ram, processor->PC + 1);
    processor->PC += 2;
    return instruction;
}

struct decoded_instruction decode_stage(struct Processor *processor, uint16_t instruction) {
    // Decode the instruction
    struct decoded_instruction decoded;
    decoded.n1 = (instruction >> 12) & 0xF;
    decoded.n2 = (instruction >> 8) & 0xF;
    decoded.n3 = (instruction >> 4) & 0xF;
    decoded.n4 = instruction & 0xF;
    decoded.nn = instruction & 0xFF;
    decoded.nnn = instruction & 0xFFF;
    return decoded;
}

void execute_stage(struct Processor *processor, struct decoded_instruction decoded) {
    // Execute the instruction
    if (decoded.n1 == 0x0) { 
        if (decoded.nnn == 0x0E0) {
            // Clear the display
            Display_CLS(processor->display);
        } else if (decoded.nnn == 0x0EE) {
            // Return from subroutine
            processor->PC = processor->stack[processor->sp];
            processor->sp--;
        }
    } else if (decoded.n1 == 0x1) {
        processor->PC = decoded.nnn;
    } else if (decoded.n1 == 0x2) {
        processor->sp++;
        processor->stack[processor->sp] = processor->PC;
        processor->PC = decoded.nnn;
    } else if (decoded.n1 == 0x3) {
        if (processor->Vx[decoded.n2] == decoded.nn) {
            processor->PC += 2;
        }
    } else if (decoded.n1 == 0x4) {
        if (processor->Vx[decoded.n2] != decoded.nn) {
            processor->PC += 2;
        }
    } else if (decoded.n1 == 0x5) {
        if (decoded.n4 == 0x0) {
            if (processor->Vx[decoded.n2] == processor->Vx[decoded.n3]) {
            processor->PC += 2;
            }
        }
    } else if (decoded.n1 == 0x6) {
        processor->Vx[decoded.n2] = decoded.nn;
    } else if (decoded.n1 == 0x7) {
        processor->Vx[decoded.n2] += decoded.nn;
    } else if (decoded.n1 == 0x8) {
        if (decoded.n4 == 0x0) {
            processor->Vx[decoded.n2] = processor->Vx[decoded.n3];
        } else if (decoded.n4 == 0x1) {
            processor->Vx[decoded.n2] = processor->Vx[decoded.n2] | processor->Vx[decoded.n3];
        } else if (decoded.n4 == 0x2) {
            processor->Vx[decoded.n2] = processor->Vx[decoded.n2] & processor->Vx[decoded.n3];
        } else if (decoded.n4 == 0x3) {
            processor->Vx[decoded.n2] = processor->Vx[decoded.n2] ^ processor->Vx[decoded.n3];
        } else if (decoded.n4 == 0x4) {
            uint16_t result = processor->Vx[decoded.n2] + processor->Vx[decoded.n3];
            processor->Vx[decoded.n2] = (result) & 0xFF;
            processor->Vx[0xF] = (result > 255);
        } else if (decoded.n4 == 0x5) {
            if (processor->Vx[decoded.n2] > processor->Vx[decoded.n3]){
                processor->Vx[0xF] = 1;
            } else {
                processor->Vx[0xF] = 0;
            }
            processor->xVx[decoded.n2] -= processor->Vx[decoded.n3];
        } else if (decoded.n4 = 0x6) {
            processor->Vx[0xF] = processor->Vx[decoded.n2] & 0x1;
            processor->Vx[decoded.n2] = processor->Vx[decoded.n2] >> 1; // pousse la valeur de 1 bit vers la droite ce qui équivaut a une division entière pour du binaire 
        } else if (decoded.n4 = 0x7) {
            if (processor->Vx[decoded.n2]<processor->Vx[decoded.n3]){
                processor->Vx[0xF] = 1;
            } else {
                processor->Vx[0xF] = 0;
            }
            processor->Vx[decoded.n2] = processor->Vx[decoded.n3] - processor->Vx[decoded.n2];
        } else if (decoded.n4 = 0xE) {
            processor->Vx[0xF] = (processor->Vx[decoded.n2] >> 7) & 1; // pousse la valeur de 1 bit vers la gauche ce qui équivaut a une multiplication pour du binaire
            processor->Vx[decoded.n2] <<= 1;
        } 
    } else if (decoded.n1 == 0x9) {
        if (decoded.n4 = 0x0) {
            if (processor->Vx[decoded.n2] != processor->Vx[decoded.n3]){
                processor->PC += 2;
            }
        }
    } else if (decoded.n1 == 0xA) {
        processor->I = decoded.nnn;
    } else if (decoded.n1 == 0xB) {
        processor->PC = decoded.nnn + processor->Vx[0x0];
    } else if (decoded.n1 == 0xC) {
        int random = rand() % 256;
        processor->Vx[decoded.n2] = random & decoded.nn;
    } else if (decoded.n1 == 0xD) {
        // placeholder for n1 == 0xD
    } else if (decoded.n1 == 0xE) {
        // placeholder for n1 == 0xE
    } else if (decoded.n1 == 0xF) {
        // placeholder for n1 == 0xF
    }
    
    // This is a placeholder for the actual execution logic
}
