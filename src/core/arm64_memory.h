#pragma once
#include "memory_budget.h"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace nsx::memory {
class Arm64Memory {
public:
 explicit Arm64Memory(std::size_t size, nsx::core::MemoryBudget* budget=nullptr);
 ~Arm64Memory();
 Arm64Memory(const Arm64Memory&)=delete;
 Arm64Memory& operator=(const Arm64Memory&)=delete;
 std::size_t Size() const noexcept;
 bool Read8(std::uint64_t address,std::uint8_t& value) const noexcept;
 bool Read16(std::uint64_t address,std::uint16_t& value) const noexcept;
 bool Read32(std::uint64_t address,std::uint32_t& value) const noexcept;
 bool Read64(std::uint64_t address,std::uint64_t& value) const noexcept;
 bool Write8(std::uint64_t address,std::uint8_t value) noexcept;
 bool Write16(std::uint64_t address,std::uint16_t value) noexcept;
 bool Write32(std::uint64_t address,std::uint32_t value) noexcept;
 bool Write64(std::uint64_t address,std::uint64_t value) noexcept;
private:
 bool IsRangeValid(std::uint64_t address,std::size_t length) const noexcept;
 std::vector<std::uint8_t> bytes_;
 nsx::core::MemoryBudget* budget_=nullptr;
 std::size_t reservedBytes_=0;
};
}
