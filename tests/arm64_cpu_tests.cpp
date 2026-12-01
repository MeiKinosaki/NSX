#include "arm64_cpu.h"
#include <cassert>
using namespace nsx::cpu;
int main(){
 Arm64State s{}; Arm64Interpreter cpu(s);
 s.pc=0x1234; s.vbar_el1=0x800; s.current_el=0; s.n=true; s.c=true;
 cpu.EnterSynchronousException(0x25,0xDEAD0000);
 assert(s.elr_el1==0x1234 && s.far_el1==0xDEAD0000);
 assert(((s.esr_el1>>26)&0x3F)==0x25);
 assert(s.current_el==1 && s.pc==0xA00);
 assert((s.spsr_el1&(1ull<<31))!=0 && (s.spsr_el1&(1ull<<29))!=0);
 s.pc=0xA04; s.z=true; s.v=false;
 assert(cpu.Execute(0xD69F03E0u)==StepResult::Executed); // ERET
 assert(s.pc==0x1234 && s.current_el==0);
 assert(s.n && !s.z && s.c && !s.v);
 s.current_el=0; s.pc=0x200;
 assert(cpu.Execute(0xD69F03E0u)==StepResult::UnsupportedInstruction);
 assert(s.pc==0x200);
 return 0;
}
