#include "arm64_mmu.h"
namespace nsx::memory {
bool Arm64Mmu::MapPage(std::uint64_t va,std::uint64_t pa,PagePermissions p) noexcept {
 if((va&(PageSize-1))||(pa&(PageSize-1))) return false;
 mappings_[va/PageSize]=Mapping{pa,p}; return true;
}
bool Arm64Mmu::UnmapPage(std::uint64_t va) noexcept {
 if(va&(PageSize-1)) return false;
 return mappings_.erase(va/PageSize)!=0;
}
TranslationResult Arm64Mmu::Translate(std::uint64_t va,AccessType access) const noexcept {
 const auto it=mappings_.find(va/PageSize);
 if(it==mappings_.end()) return {false,0,MmuFault::Unmapped};
 const auto&p=it->second.permissions;
 const bool allowed=access==AccessType::Read?p.read:(access==AccessType::Write?p.write:p.execute);
 if(!allowed) return {false,0,MmuFault::PermissionDenied};
 return {true,it->second.physicalBase+(va&(PageSize-1)),MmuFault::None};
}
void Arm64Mmu::InvalidateAll() noexcept { mappings_.clear(); }
std::size_t Arm64Mmu::MappingCount() const noexcept { return mappings_.size(); }
} // namespace nsx::memory
