#pragma once

#include "arm64_cpu.h"
#include "arm64_memory.h"

#include <cstddef>
#include <cstdint>

namespace nsx::core {

enum class MachineStepResult {
    Executed,
    Halted,
    MemoryFault,
    UnsupportedInstruction
};

// Minimal fetch/decode/execute bridge for the experimental flat-memory core.
class Arm64Machine {
public:
    explicit Arm64Machine(std::size_t memorySize);

    MachineStepResult Step() noexcept;
    nsx::cpu::Arm64State& State() noexcept;
    const nsx::cpu::Arm64State& State() const noexcept;
    nsx::memory::Arm64Memory& Memory() noexcept;
    const nsx::memory::Arm64Memory& Memory() const noexcept;

private:
    nsx::cpu::Arm64State state_{};
    nsx::memory::Arm64Memory memory_;
    nsx::cpu::Arm64Interpreter interpreter_;
};

} // namespace nsx::core
