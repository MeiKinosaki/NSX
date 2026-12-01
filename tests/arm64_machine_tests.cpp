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

    Arm64Machine loadStore(64);
    loadStore.State().x[0]=0x1122334455667788ull;
    loadStore.State().x[1]=24;
    assert(loadStore.Memory().Write32(0,0xF9000420u)); // STR X0,[X1,#8]
    assert(loadStore.Memory().Write32(4,0xF9400422u)); // LDR X2,[X1,#8]
    assert(loadStore.Step()==MachineStepResult::Executed);
    std::uint64_t stored=0;
    assert(loadStore.Memory().Read64(32,stored) && stored==0x1122334455667788ull);
    assert(loadStore.Step()==MachineStepResult::Executed);
    assert(loadStore.State().x[2]==0x1122334455667788ull);

    Arm64Machine dataFault(16);
    dataFault.State().x[1]=15;
    dataFault.State().x[2]=0xCAFEBABEull;
    assert(dataFault.Memory().Write32(0,0xF9400422u));
    assert(dataFault.Step()==MachineStepResult::MemoryFault);
    assert(dataFault.State().pc==0 && dataFault.State().x[2]==0xCAFEBABEull);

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
