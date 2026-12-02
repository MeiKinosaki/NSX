#include "arm64_cpu.h"
#include <cassert>
using namespace nsx::cpu;
int main(){
 Arm64State s{}; Arm64Interpreter cpu(s);
 s.current_el=1; s.x[1]=0x123456789ABCDEF0ull;
 assert(cpu.Execute(0xD51CC001u)==StepResult::Executed); // MSR VBAR_EL1,X1
 assert(s.vbar_el1==0x123456789ABCDEF0ull);
 assert(cpu.Execute(0xD53CC002u)==StepResult::Executed); // MRS X2,VBAR_EL1
 assert(s.x[2]==s.vbar_el1);
 s.x[3]=0x1122334455667788ull;
 assert(cpu.Execute(0xD51BD043u)==StepResult::Executed); // MSR TPIDR_EL0,X3
 assert(cpu.Execute(0xD53BD044u)==StepResult::Executed); // MRS X4,TPIDR_EL0
 assert(s.x[4]==s.x[3]);
 assert(cpu.Execute(0xD5384245u)==StepResult::Executed); // MRS X5,CurrentEL
 assert(s.x[5]==4);
 s.current_el=0; s.pc=0x100; s.x[6]=0x888;
 assert(cpu.Execute(0xD51CC006u)==StepResult::UnsupportedInstruction);
 assert(s.pc==0x100 && s.vbar_el1==0x123456789ABCDEF0ull);
 return 0;
}
