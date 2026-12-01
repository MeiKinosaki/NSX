#include "arm64_cpu.h"
#include <cassert>
using namespace nsx::cpu;
int main(){ Arm64State s{}; Arm64Interpreter cpu(s); s.pc=0x1234; s.vbar_el1=0x800; s.current_el=0; s.n=true; s.c=true; cpu.EnterSynchronousException(0x25,0xDEAD0000); assert(s.elr_el1==0x1234); assert(s.far_el1==0xDEAD0000); assert(((s.esr_el1>>26)&0x3F)==0x25); assert(s.current_el==1&&s.pc==0xA00); assert((s.spsr_el1&(1ull<<31))!=0); assert((s.spsr_el1&(1ull<<29))!=0); return 0; }
