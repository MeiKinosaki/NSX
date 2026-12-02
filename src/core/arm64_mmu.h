#pragma once
#include <cstdint>
#include <unordered_map>

namespace nsx::memory {
enum class AccessType { Read, Write, Execute };
enum class MmuFault { None, Unmapped, PermissionDenied, MisalignedMapping };
struct PagePermissions { bool read=true; bool write=true; bool execute=false; };
struct TranslationResult { bool ok=false; std::uint64_t physicalAddress=0; MmuFault fault=MmuFault::Unmapped; };

// Experimental software page mapper. Not an ARMv8 hardware page-table walker.
class Arm64Mmu {
public:
 static constexpr std::uint64_t PageSize=4096;
 bool MapPage(std::uint64_t virtualBase,std::uint64_t physicalBase,PagePermissions permissions) noexcept;
 bool UnmapPage(std::uint64_t virtualBase) noexcept;
 TranslationResult Translate(std::uint64_t virtualAddress,AccessType access) const noexcept;
 void InvalidateAll() noexcept;
 std::size_t MappingCount() const noexcept;
private:
 struct Mapping { std::uint64_t physicalBase; PagePermissions permissions; };
 std::unordered_map<std::uint64_t,Mapping> mappings_;
};
} // namespace nsx::memory
