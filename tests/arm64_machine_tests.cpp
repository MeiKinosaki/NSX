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
    assert(machine.Step() == MachineStepResult::Executed);
    assert(machine.State().pc == 0x20 && !machine.State().halted);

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

    // MMU-enabled fetch and data access: map VA 0x1000 to PA 0x0000.
    Arm64Machine virtualMachine(128);
    virtualMachine.Mmu().SetTtbr0(0x10000);
    assert(virtualMachine.Mmu().WriteTableEntry(0x10000,0,0x11003));
    assert(virtualMachine.Mmu().WriteTableEntry(0x11000,0,0x12003));
    assert(virtualMachine.Mmu().WriteTableEntry(0x12000,0,0x13003));
    assert(virtualMachine.Mmu().WriteTableEntry(0x13000,1,0x00000ull|3ull|(1ull<<6)));
    assert(virtualMachine.Memory().Write32(0,0xD28000A0u)); // MOVZ X0,#5
    virtualMachine.State().pc=0x1000;
    virtualMachine.EnableMmu(true,true);
    assert(virtualMachine.Step()==MachineStepResult::Executed);
    assert(virtualMachine.State().x[0]==5 && virtualMachine.State().pc==0x1004);

    // A missing virtual mapping must fault without advancing PC.
    virtualMachine.State().pc=0x2000;
    assert(virtualMachine.Step()==MachineStepResult::MemoryFault);
    assert(virtualMachine.State().pc==0x2000);
    // Machine fetch and data writes now allocate sparse pages on demand.
    nsx::core::MemoryBudget machineBudget(4096);
    Arm64Machine sparseMachine(1024 * 1024, &machineBudget);
    assert(sparseMachine.PagedMemory().ResidentPages() == 0);
    assert(sparseMachine.Memory().Write32(0, 0xD28000A0u));
    assert(sparseMachine.PagedMemory().ResidentPages() == 1);
    assert(machineBudget.Snapshot().reservedBytes == 4096);
    assert(sparseMachine.Step() == MachineStepResult::Executed);
    assert(sparseMachine.State().x[0] == 5);
    return 0;
}
