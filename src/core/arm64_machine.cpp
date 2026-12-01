#include "arm64_machine.h"

namespace nsx::core {

Arm64Machine::Arm64Machine(std::size_t memorySize)
    : memory_(memorySize), interpreter_(state_) {}

MachineStepResult Arm64Machine::Step() noexcept {
    if (state_.halted) return MachineStepResult::Halted;

    std::uint32_t instruction = 0;
    if (!memory_.Read32(state_.pc, instruction))
        return MachineStepResult::MemoryFault;

    const auto result = interpreter_.Execute(instruction);
    switch (result) {
    case nsx::cpu::StepResult::Executed:
        return MachineStepResult::Executed;
    case nsx::cpu::StepResult::Halted:
        return MachineStepResult::Halted;
    case nsx::cpu::StepResult::UnsupportedInstruction:
        return MachineStepResult::UnsupportedInstruction;
    }
    return MachineStepResult::UnsupportedInstruction;
}

nsx::cpu::Arm64State& Arm64Machine::State() noexcept { return state_; }
const nsx::cpu::Arm64State& Arm64Machine::State() const noexcept { return state_; }
nsx::memory::Arm64Memory& Arm64Machine::Memory() noexcept { return memory_; }
const nsx::memory::Arm64Memory& Arm64Machine::Memory() const noexcept { return memory_; }

} // namespace nsx::core
