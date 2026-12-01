#include "arm64_cpu.h"

namespace nsx::cpu {
namespace {
constexpr std::uint32_t kNop = 0xD503201Fu;
constexpr std::uint32_t kAddSubImmediateMask = 0x1F000000u;
constexpr std::uint32_t kAddSubImmediate = 0x11000000u;
constexpr std::uint32_t kMoveWideMask = 0x7F800000u;
constexpr std::uint32_t kMovz = 0x52800000u;
constexpr std::uint32_t kBranchMask = 0xFC000000u;
constexpr std::uint32_t kBranch = 0x14000000u;
constexpr std::uint32_t kRetMask = 0xFFFFFC1Fu;
constexpr std::uint32_t kRet = 0xD65F0000u;
}

std::uint64_t Arm64Interpreter::ReadRegister(const Arm64State& state, unsigned index,
                                             bool is64, bool useSp) noexcept {
    if (index == 31) return useSp ? state.sp : 0;
    const auto value = state.x[index];
    return is64 ? value : static_cast<std::uint32_t>(value);
}

void Arm64Interpreter::WriteRegister(Arm64State& state, unsigned index, std::uint64_t value,
                                     bool is64, bool useSp) noexcept {
    if (index == 31) {
        if (useSp) state.sp = is64 ? value : static_cast<std::uint32_t>(value);
        return; // Register 31 is XZR/WZR for these instruction forms.
    }
    state.x[index] = is64 ? value : static_cast<std::uint32_t>(value);
}

void Arm64Interpreter::SetNz(std::uint64_t value, bool is64) noexcept {
    if (!is64) value = static_cast<std::uint32_t>(value);
    state_.n = is64 ? ((value >> 63) != 0) : ((value >> 31) != 0);
    state_.z = value == 0;
}

StepResult Arm64Interpreter::Execute(std::uint32_t instruction) noexcept {
    if (state_.halted) return StepResult::Halted;

    const std::uint64_t oldPc = state_.pc;
    state_.pc += 4;

    if (instruction == kNop) return StepResult::Executed;

    if ((instruction & kMoveWideMask) == kMovz) {
        const bool is64 = (instruction >> 31) != 0;
        const unsigned hw = (instruction >> 21) & 0x3u;
        if (!is64 && hw > 1) { state_.pc = oldPc; return StepResult::UnsupportedInstruction; }
        const unsigned rd = instruction & 0x1Fu;
        const std::uint64_t imm = (instruction >> 5) & 0xFFFFu;
        const std::uint64_t value = imm << (hw * 16u);
        WriteRegister(state_, rd, value, is64, false);
        return StepResult::Executed;
    }

    if ((instruction & kAddSubImmediateMask) == kAddSubImmediate) {
        const bool is64 = (instruction >> 31) != 0;
        const bool subtract = ((instruction >> 30) & 1u) != 0;
        const bool setFlags = ((instruction >> 29) & 1u) != 0;
        const unsigned shift = (instruction >> 22) & 1u;
        const std::uint64_t immediate = ((instruction >> 10) & 0xFFFu) << (shift ? 12u : 0u);
        const unsigned rn = (instruction >> 5) & 0x1Fu;
        const unsigned rd = instruction & 0x1Fu;
        const bool useSp = !setFlags;
        const std::uint64_t lhs = ReadRegister(state_, rn, is64, useSp);
        const std::uint64_t rhs = immediate;
        const std::uint64_t result = subtract ? lhs - rhs : lhs + rhs;
        const std::uint64_t masked = is64 ? result : static_cast<std::uint32_t>(result);
        WriteRegister(state_, rd, masked, is64, useSp);
        if (setFlags) {
            SetNz(masked, is64);
            if (is64) {
                state_.c = subtract ? lhs >= rhs : result < lhs;
                state_.v = subtract
                    ? (((lhs ^ rhs) & (lhs ^ result) & (1ull << 63)) != 0)
                    : (((~(lhs ^ rhs)) & (lhs ^ result) & (1ull << 63)) != 0);
            } else {
                const auto a = static_cast<std::uint32_t>(lhs);
                const auto b = static_cast<std::uint32_t>(rhs);
                const auto r = static_cast<std::uint32_t>(result);
                state_.c = subtract ? a >= b : result > 0xFFFFFFFFull;
                state_.v = subtract
                    ? (((a ^ b) & (a ^ r) & 0x80000000u) != 0)
                    : (((~(a ^ b)) & (a ^ r) & 0x80000000u) != 0);
            }
        }
        return StepResult::Executed;
    }

    if ((instruction & kBranchMask) == kBranch) {
        std::int64_t immediate = static_cast<std::int64_t>(instruction & 0x03FFFFFFu);
        if ((immediate & (1ll << 25)) != 0) immediate -= (1ll << 26);
        state_.pc = oldPc + immediate * 4;
        return StepResult::Executed;
    }

    if ((instruction & kRetMask) == kRet) {
        const unsigned rn = (instruction >> 5) & 0x1Fu;
        state_.pc = rn == 31 ? 0 : state_.x[rn];
        state_.halted = true;
        return StepResult::Halted;
    }

    state_.pc = oldPc;
    return StepResult::UnsupportedInstruction;
}

} // namespace nsx::cpu
