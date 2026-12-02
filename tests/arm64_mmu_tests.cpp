#include "arm64_mmu.h"
#include <cassert>
using namespace nsx::memory;
int main(){
 Arm64Mmu mmu;
 assert(mmu.MappingCount()==0);
 assert(!mmu.MapPage(0x1001,0x8000,{true,true,true}));
 assert(mmu.MapPage(0x1000,0x9000,{true,false,true}));
 auto r=mmu.Translate(0x1234,AccessType::Read);
 assert(r.ok&&r.physicalAddress==0x9234&&r.fault==MmuFault::None);
 auto w=mmu.Translate(0x1004,AccessType::Write);
 assert(!w.ok&&w.fault==MmuFault::PermissionDenied);
 auto x=mmu.Translate(0x1FFF,AccessType::Execute);
 assert(x.ok&&x.physicalAddress==0x9FFF);
 auto missing=mmu.Translate(0x5000,AccessType::Read);
 assert(!missing.ok&&missing.fault==MmuFault::Unmapped);
 assert(mmu.UnmapPage(0x1000));
 assert(!mmu.UnmapPage(0x1000));
 assert(mmu.MapPage(0x2000,0xA000,{true,true,false}));
 assert(!mmu.Translate(0x2000,AccessType::Execute).ok);
 mmu.InvalidateAll(); assert(mmu.MappingCount()==0);
 return 0;
}
