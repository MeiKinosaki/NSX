#include "arm64_machine.h"

#include <cassert>
#include <cstdint>

using nsx::core::Arm64Machine;
using nsx::core::MachineStepResult;

int main() {
    Arm64Machine machine(64);

    // Program: MOVZ X0,#5; ADD X1,X0,#3; RET X30.
    assert(machine.Memory().Write32(0, 0xD28000A0u));
    assert(machine.Memory().Write32(4, 0x91000C01u));
    assert(machine.Memory().Write32(8, 0xD65F03C0u));
    machine.State().x[30] = 0x20;

    assert(machine.Step() == MachineStepResult::Executed);
    assert(machine.State().pc == 4 && machine.State().x[0] == 5);
    assert(machine.Step() == MachineStepResult::Executed);
    assert(machine.State().pc == 8 && machine.State().x[1] == 8);
    assert(machine.Step() == MachineStepResult::Halted);
    assert(machine.State().pc == 0x20 && machine.State().halted);
    assert(machine.Step() == MachineStepResult::Halted);

    Arm64Machine badFetch(4);
    badFetch.State().pc = 4;
    assert(badFetch.Step() == MachineStepResult::MemoryFault);
    assert(badFetch.State().pc == 4 && !badFetch.State().halted);

    Arm64Machine badOpcode(8);
    assert(badOpcode.Memory().Write32(0, 0xFFFFFFFFu));
    assert(badOpcode.Step() == MachineStepResult::UnsupportedInstruction);
    assert(badOpcode.State().pc == 0);
    return 0;
}
