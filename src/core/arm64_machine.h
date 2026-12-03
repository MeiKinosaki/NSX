#pragma once

#include "arm64_cpu.h"
#include "arm64_memory.h"
#include "paged_arm64_memory.h"
#include "arm64_mmu.h"

#include <cstddef>
#include <cstdint>

namespace nsx::core {

enum class MachineStepResult {
    Executed,
    Halted,
    MemoryFault,
    UnsupportedInstruction
};

// Experimental fetch/decode/execute bridge. MMU translation is optional.
class Arm64Machine {
public:
    explicit Arm64Machine(std::size_t memorySize, nsx::core::MemoryBudget* budget = nullptr);

    MachineStepResult Step() noexcept;
    nsx::cpu::Arm64State& State() noexcept;
    const nsx::cpu::Arm64State& State() const noexcept;
    nsx::memory::PagedArm64Memory& Memory() noexcept;
    nsx::memory::PagedArm64Memory& PagedMemory() noexcept;
    const nsx::memory::PagedArm64Memory& PagedMemory() const noexcept;
    const nsx::memory::PagedArm64Memory& Memory() const noexcept;
    nsx::memory::Arm64Mmu& Mmu() noexcept;
    const nsx::memory::Arm64Mmu& Mmu() const noexcept;
    void EnableMmu(bool enabled, bool unprivileged = false) noexcept;

private:
    bool Translate(std::uint64_t virtualAddress, nsx::memory::AccessType access,
                   std::uint64_t& physicalAddress) const noexcept;

    nsx::cpu::Arm64State state_{};
    nsx::memory::PagedArm64Memory memory_;
    nsx::memory::Arm64Mmu mmu_{};
    nsx::cpu::Arm64Interpreter interpreter_;
    bool mmuEnabled_ = false;
    bool unprivileged_ = false;
};

} // namespace nsx::core
