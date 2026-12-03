#pragma once
#include "memory_budget.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <unordered_map>

namespace nsx::memory {
// Sparse guest RAM. Unwritten pages read as zero and consume no budget.
class PagedArm64Memory {
public:
 static constexpr std::size_t PageSize=4096;
 explicit PagedArm64Memory(std::uint64_t guestSize, nsx::core::MemoryBudget* budget=nullptr) noexcept;
 ~PagedArm64Memory();
 PagedArm64Memory(const PagedArm64Memory&)=delete;
 PagedArm64Memory& operator=(const PagedArm64Memory&)=delete;
 std::uint64_t Size() const noexcept;
 std::size_t ResidentPages() const noexcept;
 std::size_t ResidentBytes() const noexcept;
 bool Read8(std::uint64_t address,std::uint8_t& value) const noexcept;
 bool Read16(std::uint64_t address,std::uint16_t& value) const noexcept;
 bool Read32(std::uint64_t address,std::uint32_t& value) const noexcept;
 bool Read64(std::uint64_t address,std::uint64_t& value) const noexcept;
 bool Write8(std::uint64_t address,std::uint8_t value) noexcept;
 bool Write16(std::uint64_t address,std::uint16_t value) noexcept;
 bool Write32(std::uint64_t address,std::uint32_t value) noexcept;
 bool Write64(std::uint64_t address,std::uint64_t value) noexcept;
 void Clear() noexcept;
private:
 using Page=std::array<std::uint8_t,PageSize>;
 bool Valid(std::uint64_t address,std::size_t length) const noexcept;
 bool EnsureRange(std::uint64_t address,std::size_t length) noexcept;
 Page* GetOrCreate(std::uint64_t pageIndex) noexcept;
 const Page* Find(std::uint64_t pageIndex) const noexcept;
 std::uint64_t guestSize_=0;
 nsx::core::MemoryBudget* budget_=nullptr;
 std::unordered_map<std::uint64_t,std::unique_ptr<Page>> pages_;
};
} // namespace nsx::memory
