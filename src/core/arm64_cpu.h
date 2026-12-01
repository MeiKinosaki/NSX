#pragma once

#include <array>
#include <cstdint>

namespace nsx::cpu {

enum class StepResult {
    Executed,
    Halted,
    UnsupportedInstruction,
    MemoryFault,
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
};

class Arm64Interpreter {
public:
    explicit Arm64Interpreter(Arm64State& state) noexcept : state_(state) {}
    StepResult Execute(std::uint32_t instruction) noexcept;

private:
    Arm64State& state_;
    static std::uint64_t ReadRegister(const Arm64State& state, unsigned index,
                                      bool is64, bool useSp) noexcept;
    static void WriteRegister(Arm64State& state, unsigned index, std::uint64_t value,
                              bool is64, bool useSp) noexcept;
    void SetNz(std::uint64_t value, bool is64) noexcept;
};

} // namespace nsx::cpu
