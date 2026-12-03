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
 // MOVN writes the bitwise inverse of a 16-bit immediate lane.
 assert(cpu.Execute(0x92800009u)==StepResult::Executed); // MOVN X9, #0
 assert(s.x[9]==0xFFFFFFFFFFFFFFFFull);
 assert(cpu.Execute(0x1280000Au)==StepResult::Executed); // MOVN W10, #0
 assert(s.x[10]==0x00000000FFFFFFFFull);
 assert(cpu.Execute(0x92A2468Bu)==StepResult::Executed); // MOVN X11, #0x1234, LSL #16
 assert(s.x[11]==~0x0000000012340000ull);
 return 0;
}
