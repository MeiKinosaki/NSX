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
 assert(mmu.UnmapPage(0x1000)); assert(!mmu.UnmapPage(0x1000));
 assert(mmu.MapPage(0x2000,0xA000,{true,true,false}));
 assert(!mmu.Translate(0x2000,AccessType::Execute).ok);
 // Four-level walk: L0 -> L1 -> L2 -> L3 -> 4 KiB page.
 mmu.SetTtbr0(0x10000);
 assert(mmu.WriteTableEntry(0x10000,0,0x11003));
 assert(mmu.WriteTableEntry(0x11000,0,0x12003));
 assert(mmu.WriteTableEntry(0x12000,0,0x13003));
 assert(mmu.WriteTableEntry(0x13000,1,0x50000|3ull|(1ull<<6)|(1ull<<7)|(1ull<<53)));
 auto walked=mmu.Walk(0x1234,AccessType::Read,true);
 assert(walked.ok&&walked.physicalAddress==0x50234);
 auto denied=mmu.Walk(0x1234,AccessType::Write,true);
 assert(!denied.ok&&denied.fault==MmuFault::PermissionDenied);
 auto kernelExec=mmu.Walk(0x1234,AccessType::Execute,false);
 assert(!kernelExec.ok&&kernelExec.fault==MmuFault::PermissionDenied);
 auto userExec=mmu.Walk(0x1234,AccessType::Execute,true);
 assert(userExec.ok&&userExec.physicalAddress==0x50234);
 auto absent=mmu.Walk(0x4000000000ull,AccessType::Read);
 assert(!absent.ok);
 assert(mmu.TlbEntryCount()>0);
 // Updating a descriptor invalidates cached translations.
 assert(mmu.WriteTableEntry(0x13000,1,0x60000|3ull|(1ull<<6)));
 auto updated=mmu.Walk(0x1234,AccessType::Read,true);
 assert(updated.ok&&updated.physicalAddress==0x60234);
 assert(mmu.TlbEntryCount()>0);
 assert(mmu.WriteTableEntry(0x12000,1,0x800000|1ull)); // L2 2 MiB block
 auto block=mmu.Walk((1ull<<21)+0x1234,AccessType::Read);
 assert(block.ok&&block.physicalAddress==0x801234);
 mmu.InvalidateAll(); assert(mmu.MappingCount()==0&&mmu.Ttbr0()==0);
 return 0;
}
