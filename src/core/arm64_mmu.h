#pragma once
#include <cstddef>
#include <cstdint>
#include <unordered_map>

namespace nsx::memory {
enum class AccessType { Read, Write, Execute };
enum class MmuFault { None, Unmapped, PermissionDenied, InvalidDescriptor, AddressSize };
struct PagePermissions { bool read=true; bool write=true; bool execute=false; };
struct TranslationResult { bool ok=false; std::uint64_t physicalAddress=0; MmuFault fault=MmuFault::Unmapped; };

// Experimental AArch64 4 KiB, 48-bit, four-level stage-1 table walker.
// The caller supplies descriptor memory; this is not a complete ARMv8 MMU.
class Arm64Mmu {
public:
 static constexpr std::uint64_t PageSize=4096;
 static constexpr std::uint64_t AddressMask=0x0000FFFFFFFFF000ull;
 bool MapPage(std::uint64_t virtualBase,std::uint64_t physicalBase,PagePermissions permissions);
 bool UnmapPage(std::uint64_t virtualBase);
 TranslationResult Translate(std::uint64_t virtualAddress,AccessType access) const;
 void InvalidateAll() noexcept;
 void InvalidateTlb() noexcept;
 std::size_t TlbEntryCount() const noexcept;
 std::size_t MappingCount() const noexcept;
 void SetTtbr0(std::uint64_t tableBase) noexcept { ttbr0_=tableBase & AddressMask; InvalidateTlb(); }
 std::uint64_t Ttbr0() const noexcept { return ttbr0_; }
 bool WriteTableEntry(std::uint64_t tableBase,unsigned index,std::uint64_t descriptor);
 void ClearTableEntry(std::uint64_t tableBase,unsigned index);
 TranslationResult Walk(std::uint64_t virtualAddress,AccessType access,bool unprivileged=false) const;
private:
 struct Mapping { std::uint64_t physicalBase; PagePermissions permissions; };
 std::unordered_map<std::uint64_t,Mapping> mappings_;
 std::unordered_map<std::uint64_t,std::uint64_t> descriptors_;
 mutable std::unordered_map<std::uint64_t,TranslationResult> tlb_;
 std::uint64_t ttbr0_=0;
};
} // namespace nsx::memory
