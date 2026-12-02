#include "arm64_mmu.h"
namespace nsx::memory {
namespace {
constexpr std::uint64_t kValid=1ull, kType=2ull;
constexpr std::uint64_t kApReadOnly=1ull<<7, kApEl0=1ull<<6;
constexpr std::uint64_t kPxn=1ull<<53, kUxn=1ull<<54;
constexpr unsigned kShifts[4]={39,30,21,12};
}
bool Arm64Mmu::MapPage(std::uint64_t va,std::uint64_t pa,PagePermissions p) {
 if((va&(PageSize-1))||(pa&(PageSize-1))) return false;
 mappings_[va/PageSize]=Mapping{pa,p}; return true;
}
bool Arm64Mmu::UnmapPage(std::uint64_t va) {
 if(va&(PageSize-1)) return false;
 return mappings_.erase(va/PageSize)!=0;
}
TranslationResult Arm64Mmu::Translate(std::uint64_t va,AccessType access) const {
 const auto it=mappings_.find(va/PageSize);
 if(it==mappings_.end()) return {false,0,MmuFault::Unmapped};
 const auto&p=it->second.permissions;
 const bool allowed=access==AccessType::Read?p.read:(access==AccessType::Write?p.write:p.execute);
 if(!allowed) return {false,0,MmuFault::PermissionDenied};
 return {true,it->second.physicalBase+(va&(PageSize-1)),MmuFault::None};
}
void Arm64Mmu::InvalidateAll() noexcept { mappings_.clear(); descriptors_.clear(); InvalidateTlb(); ttbr0_=0; }
void Arm64Mmu::InvalidateTlb() noexcept { tlb_.clear(); }
std::size_t Arm64Mmu::TlbEntryCount() const noexcept { return tlb_.size(); }
std::size_t Arm64Mmu::MappingCount() const noexcept { return mappings_.size(); }
bool Arm64Mmu::WriteTableEntry(std::uint64_t base,unsigned index,std::uint64_t descriptor) {
 if((base&(PageSize-1))||index>=512) return false;
 descriptors_[base+static_cast<std::uint64_t>(index)*8]=descriptor; InvalidateTlb(); return true;
}
void Arm64Mmu::ClearTableEntry(std::uint64_t base,unsigned index) {
 if((base&(PageSize-1))||index>=512) return;
 descriptors_.erase(base+static_cast<std::uint64_t>(index)*8); InvalidateTlb();
}
TranslationResult Arm64Mmu::Walk(std::uint64_t va,AccessType access,bool unprivileged) const {
 if((va>>48)!=0) return {false,0,MmuFault::AddressSize};
 const std::uint64_t key=((va>>12)<<3)|(static_cast<std::uint64_t>(access)<<1)|(unprivileged?1ull:0ull);
 const auto cached=tlb_.find(key);
 if(cached!=tlb_.end()) { auto hit=cached->second; hit.physicalAddress+=(va&(PageSize-1)); return hit; }
 std::uint64_t table=ttbr0_;
 if(table==0) return {false,0,MmuFault::Unmapped};
 for(unsigned level=0;level<4;++level) {
  const unsigned index=static_cast<unsigned>((va>>kShifts[level])&0x1FFu);
  const auto it=descriptors_.find(table+static_cast<std::uint64_t>(index)*8);
  if(it==descriptors_.end() || !(it->second&kValid)) return {false,0,MmuFault::Unmapped};
  const std::uint64_t d=it->second;
  const bool last=level==3, isTableOrPage=(d&kType)!=0;
  if(!last && isTableOrPage) { table=d&AddressMask; continue; }
  if((last && !isTableOrPage) || (!last && level==0)) return {false,0,MmuFault::InvalidDescriptor};
  const unsigned shift=kShifts[level];
  const std::uint64_t offsetMask=(1ull<<shift)-1;
  const std::uint64_t outputBase=(d&AddressMask)&~offsetMask;
  const unsigned ap=static_cast<unsigned>((d>>6)&3u);
  const bool readOnly=(ap&2u)!=0;
  const bool el0Allowed=(ap&1u)!=0;
  if(unprivileged && !el0Allowed) return {false,0,MmuFault::PermissionDenied};
  if(access==AccessType::Write && readOnly) return {false,0,MmuFault::PermissionDenied};
  if(access==AccessType::Execute && ((unprivileged&&(d&kUxn))||(!unprivileged&&(d&kPxn))))
   return {false,0,MmuFault::PermissionDenied};
  const std::uint64_t physical=outputBase+(va&offsetMask);
  TranslationResult result{true,physical,MmuFault::None};
  result.physicalAddress-=va&(PageSize-1);
  tlb_[key]=result;
  result.physicalAddress=physical;
  return result;
 }
 return {false,0,MmuFault::InvalidDescriptor};
}
} // namespace nsx::memory
