#pragma once

#include <array>
#include <cstdint>

namespace nsx::cpu {

enum class StepResult {
    Executed,
    Halted,
    UnsupportedInstruction,
};

struct Arm64State {
    std::array<std::uint64_t, 31> x{};
    std::uint64_t sp = 0;
    std::uint64_t pc = 0;
    bool n = false;
    bool z = false;
    bool c = false;
    bool v = false;
    bool halted = false;
    std::uint64_t vbar_el1 = 0;
    std::uint64_t elr_el1 = 0;
    std::uint64_t spsr_el1 = 0;
    std::uint64_t esr_el1 = 0;
    std::uint64_t far_el1 = 0;
    unsigned current_el = 0;
    std::uint64_t tpidr_el0 = 0;
    std::uint64_t tpidr_el1 = 0;
};

class Arm64Interpreter {
public:
    explicit Arm64Interpreter(Arm64State& state) noexcept : state_(state) {}
    StepResult Execute(std::uint32_t instruction) noexcept;
    void EnterSynchronousException(std::uint32_t exceptionClass, std::uint64_t faultAddress = 0) noexcept;

private:
    Arm64State& state_;
    static std::uint64_t ReadRegister(const Arm64State& state, unsigned index,
                                      bool is64, bool useSp) noexcept;
    static void WriteRegister(Arm64State& state, unsigned index, std::uint64_t value,
                              bool is64, bool useSp) noexcept;
    void SetNz(std::uint64_t value, bool is64) noexcept;
};

} // namespace nsx::cpu
