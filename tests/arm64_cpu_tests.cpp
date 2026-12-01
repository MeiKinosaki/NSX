#include "arm64_cpu.h"
#include <cassert>
using namespace nsx::cpu;
int main(){
 Arm64State s{}; Arm64Interpreter cpu(s);
 assert(cpu.Execute(0xD503201Fu)==StepResult::Executed&&s.pc==4);
 assert(cpu.Execute(0xD28000A0u)==StepResult::Executed&&s.x[0]==5);
 assert(cpu.Execute(0x52800042u)==StepResult::Executed&&s.x[2]==2);
 assert(cpu.Execute(0x91000C01u)==StepResult::Executed&&s.x[1]==8);
 assert(cpu.Execute(0xF1000C3Fu)==StepResult::Executed&&!s.z&&!s.n);
 auto pc=s.pc;
 assert(cpu.Execute(0x14000002u)==StepResult::Executed&&s.pc==pc+8);
 s.pc=0x100; assert(cpu.Execute(0x94000002u)==StepResult::Executed);
 assert(s.x[30]==0x104&&s.pc==0x108);
 s.pc=0x200; s.x[3]=0x345; assert(cpu.Execute(0xD61F0060u)==StepResult::Executed&&s.pc==0x345);
 s.pc=0x300; s.x[30]=0x400; assert(cpu.Execute(0xD65F03C0u)==StepResult::Executed);
 assert(s.pc==0x400&&!s.halted);
 s.pc=0x500; s.x[4]=0; assert(cpu.Execute(0xB4000044u)==StepResult::Executed&&s.pc==0x508);
 s.pc=0x600; s.x[4]=1; assert(cpu.Execute(0xB5000044u)==StepResult::Executed&&s.pc==0x608);
 s.pc=0x700; s.z=true; assert(cpu.Execute(0x54000040u)==StepResult::Executed&&s.pc==0x708);
 s.pc=0x800; s.z=false; assert(cpu.Execute(0x54000040u)==StepResult::Executed&&s.pc==0x804);
 pc=s.pc; assert(cpu.Execute(0xFFFFFFFFu)==StepResult::UnsupportedInstruction&&s.pc==pc);
 return 0;
}
