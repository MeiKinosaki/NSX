#include "arm64_cpu.h"
#include <cassert>
using namespace nsx::cpu;
int main(){
 Arm64State s{}; Arm64Interpreter cpu(s);
 s.pc=0x1234; s.vbar_el1=0x800; s.current_el=0; s.n=true; s.c=true;
 cpu.EnterSynchronousException(0x25,0xDEAD0000);
 assert(s.elr_el1==0x1234 && s.far_el1==0xDEAD0000);
 assert(((s.esr_el1>>26)&0x3F)==0x25 && s.current_el==1 && s.pc==0xA00);
 assert((s.spsr_el1&(1ull<<31)) && (s.spsr_el1&(1ull<<29)));
 s.pc=0xA04; s.z=true; s.v=false;
 assert(cpu.Execute(0xD69F03E0u)==StepResult::Executed);
 assert(s.pc==0x1234 && s.current_el==0 && s.n && !s.z && s.c && !s.v);
 s.pc=0x200; assert(cpu.Execute(0xD69F03E0u)==StepResult::UnsupportedInstruction && s.pc==0x200);
 s.current_el=1; s.x[1]=0x123456789ABCDEF0ull;
 assert(cpu.Execute(0xD51CC001u)==StepResult::Executed && s.vbar_el1==(0x123456789ABCDEF0ull&~0x7FFull));
 assert(cpu.Execute(0xD53CC002u)==StepResult::Executed && s.x[2]==s.vbar_el1);
 s.x[3]=0x1122334455667788ull;
 assert(cpu.Execute(0xD51BD043u)==StepResult::Executed);
 assert(cpu.Execute(0xD53BD044u)==StepResult::Executed && s.x[4]==s.x[3]);
 assert(cpu.Execute(0xD5384245u)==StepResult::Executed && s.x[5]==4);
 s.current_el=0; s.pc=0x300; s.x[6]=0x888;
 assert(cpu.Execute(0xD51CC006u)==StepResult::UnsupportedInstruction);
 assert(s.pc==0x300 && s.vbar_el1==(0x123456789ABCDEF0ull&~0x7FFull));
 // MOVZ + MOVK construct a 64-bit immediate in four 16-bit lanes.
 s.pc=0x400; s.x[7]=0;
 assert(cpu.Execute(0xD2800007u)==StepResult::Executed); // MOVZ X7, #0
 assert(cpu.Execute(0xF2A24687u)==StepResult::Executed); // MOVK X7, #0x1234, LSL #16
 assert(cpu.Execute(0xF2Cacf07u)==StepResult::Executed); // MOVK X7, #0x5678, LSL #32
 assert(cpu.Execute(0xF2E13527u)==StepResult::Executed); // MOVK X7, #0x09A9, LSL #48
 assert(s.x[7]==0x09A9567812340000ull);
 s.x[8]=0xFFFFFFFFFFFFFFFFull;
 assert(cpu.Execute(0x72800008u)==StepResult::Executed); // MOVK W8, #0
 assert(s.x[8]==0x00000000FFFF0000ull);
 // Logical shifted-register instructions: AND, ORR, EOR and ANDS.
 s.x[12]=0xF0F0F0F0F0F0F0F0ull; s.x[13]=0x0FF00FF00FF00FF0ull;
 assert(cpu.Execute(0x8A0D018Cu)==StepResult::Executed); // AND X12, X12, X13
 assert(s.x[12]==0x00F000F000F000F0ull);
 s.x[14]=0x1234; s.x[15]=0x00FF;
 assert(cpu.Execute(0xAA0F01CEu)==StepResult::Executed); // ORR X14, X14, X15
 assert(s.x[14]==0x12FF);
 s.x[16]=0xFFFF; s.x[17]=0x0FF0;
 assert(cpu.Execute(0xCA110210u)==StepResult::Executed); // EOR X16, X16, X17
 assert(s.x[16]==0xF00F);
 s.x[18]=0x8000000000000000ull; s.x[19]=0;
 s.n=false; s.z=false; s.c=true; s.v=true;
 assert(cpu.Execute(0xEA130252u)==StepResult::Executed); // ANDS X18, X18, X19
 assert(s.x[18]==0 && !s.n && s.z && !s.c && !s.v);
 s.x[20]=3; s.x[21]=0;
 assert(cpu.Execute(0x8A150694u)==StepResult::Executed); // AND X20, X20, X21, LSL #1
 assert(s.x[20]==0);
 s.x[22]=0xFFFFFFFFFFFFFFFFull; s.x[23]=1;
 assert(cpu.Execute(0x0A1702D6u)==StepResult::Executed); // AND W22, W22, W23
 assert(s.x[22]==1);
 // ADD/SUB shifted-register instructions and arithmetic flags.
 s.x[1]=10; s.x[2]=7;
 assert(cpu.Execute(0x8B020020u)==StepResult::Executed); // ADD X0, X1, X2
 assert(s.x[0]==17);
 s.x[4]=20; s.x[5]=3;
 assert(cpu.Execute(0xCB050083u)==StepResult::Executed); // SUB X3, X4, X5
 assert(s.x[3]==17);
 s.x[7]=0x7FFFFFFFFFFFFFFFull; s.x[8]=1;
 assert(cpu.Execute(0xAB0800E6u)==StepResult::Executed); // ADDS X6, X7, X8
 assert(s.x[6]==0x8000000000000000ull && s.n && !s.z && !s.c && s.v);
 s.x[10]=3; s.x[11]=5;
 assert(cpu.Execute(0x6B0B0149u)==StepResult::Executed); // SUBS W9, W10, W11
 assert(s.x[9]==0xFFFFFFFEull && s.n && !s.z && !s.c && !s.v);
 s.x[13]=4; s.x[14]=3;
 assert(cpu.Execute(0x8B0E05ACu)==StepResult::Executed); // ADD X12, X13, X14, LSL #1
 assert(s.x[12]==10);
 // ADD/SUB immediate forms, including CMP/CMN aliases and SP handling.
 s.x[24]=100;
 // ADD X1, X24, #5.
 assert(cpu.Execute(0x91001701u)==StepResult::Executed);
 assert(s.x[1]==105);
 s.x[2]=100;
 assert(cpu.Execute(0xF100145Fu)==StepResult::Executed); // CMP X2, #5 (SUBS XZR, X2, #5)
 assert(s.z==false && s.n==false && s.c==true && s.v==false);
 s.x[3]=0x7FFFFFFFFFFFFFFFull;
 assert(cpu.Execute(0xB100147Fu)==StepResult::Executed); // CMN X3, #5 (ADDS XZR, X3, #5)
 assert(s.n && !s.z && !s.c && s.v);
 s.sp=0x1000;
 assert(cpu.Execute(0x9100143Fu)==StepResult::Executed); // ADD SP, X1, #5
 assert(s.sp==110);
 // ADD immediate shifted by 12 and 32-bit arithmetic.
 assert(cpu.Execute(0x91401720u)==StepResult::Executed); // ADD X0, X25, #5, LSL #12
 assert(s.x[0]==20480);
 s.x[26]=0xFFFFFFFFull;
 assert(cpu.Execute(0x11000400u)==StepResult::Executed); // ADD W0, W0, #1
 assert(s.x[0]==0);
 // ADD from SP is legal; arithmetic flag forms use XZR/WZR for Rd=31.
 s.sp=0x2000;
 assert(cpu.Execute(0x910017E0u)==StepResult::Executed); // ADD X0, SP, #5
 assert(s.x[0]==0x2005);
 // ADC/ADCS/SBC/SBCS with carry and borrow propagation.
 s.x[1]=10; s.x[2]=7; s.c=true;
 assert(cpu.Execute(0x9A020020u)==StepResult::Executed); // ADC X0, X1, X2
 assert(s.x[0]==18);
 s.x[1]=0xFFFFFFFFFFFFFFFFull; s.x[2]=0; s.c=true;
 assert(cpu.Execute(0xBA020020u)==StepResult::Executed); // ADCS X0, X1, X2
 assert(s.x[0]==0 && s.z && s.c && !s.v);
 s.x[1]=10; s.x[2]=3; s.c=true;
 assert(cpu.Execute(0xDA020020u)==StepResult::Executed); // SBC X0, X1, X2
 assert(s.x[0]==7);
 s.x[1]=0; s.x[2]=0; s.c=false;
 assert(cpu.Execute(0xFA020020u)==StepResult::Executed); // SBCS X0, X1, X2
 assert(s.x[0]==0xFFFFFFFFFFFFFFFFull && s.n && !s.z && !s.c && !s.v);
 // MOVN writes the bitwise inverse of a 16-bit immediate lane.
 assert(cpu.Execute(0x92800009u)==StepResult::Executed); // MOVN X9, #0
 assert(s.x[9]==0xFFFFFFFFFFFFFFFFull);
 assert(cpu.Execute(0x1280000Au)==StepResult::Executed); // MOVN W10, #0
 assert(s.x[10]==0x00000000FFFFFFFFull);
 assert(cpu.Execute(0x92A2468Bu)==StepResult::Executed); // MOVN X11, #0x1234, LSL #16
 assert(s.x[11]==~0x0000000012340000ull);
 return 0;
}
