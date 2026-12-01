#include "arm64_cpu.h"

#include <cassert>
#include <cstdint>

using nsx::cpu::Arm64Interpreter;
using nsx::cpu::Arm64State;
using nsx::cpu::StepResult;

int main() {
    Arm64State state{};
    Arm64Interpreter cpu(state);

    assert(cpu.Execute(0xD503201Fu) == StepResult::Executed); // NOP
    assert(state.pc == 4);

    assert(cpu.Execute(0xD28000A0u) == StepResult::Executed); // MOVZ X0, #5
    assert(state.x[0] == 5 && state.pc == 8);

    assert(cpu.Execute(0x52800042u) == StepResult::Executed); // MOVZ W2, #2
    assert(state.x[2] == 2 && state.pc == 12);

    assert(cpu.Execute(0x91000C01u) == StepResult::Executed); // ADD X1, X0, #3
    assert(state.x[1] == 8 && state.pc == 16);

    assert(cpu.Execute(0xF1000C3Fu) == StepResult::Executed); // SUBS XZR, X1, #3
    assert(state.z == false && state.n == false);

    const auto oldPc = state.pc;
    assert(cpu.Execute(0x14000002u) == StepResult::Executed); // B +8
    assert(state.pc == oldPc + 8);
    const auto branchPc = state.pc;
    assert(cpu.Execute(0x94000000u) == StepResult::UnsupportedInstruction); // BL is not implemented
    assert(state.pc == branchPc);
    assert(cpu.Execute(0x12800000u) == StepResult::UnsupportedInstruction); // MOVN is not implemented
    assert(state.pc == branchPc);
    assert(cpu.Execute(0xFFFFFFFFu) == StepResult::UnsupportedInstruction);
    assert(state.pc == branchPc);

    state.x[30] = 0x1000;
    assert(cpu.Execute(0xD65F03C0u) == StepResult::Halted); // RET
    assert(state.pc == 0x1000 && state.halted);
    assert(cpu.Execute(0xD503201Fu) == StepResult::Halted);
    return 0;
}
