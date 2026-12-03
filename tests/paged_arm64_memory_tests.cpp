#include "paged_arm64_memory.h"
#include <cassert>
#include <cstdint>

int main(){
 nsx::core::MemoryBudget budget(12288);
 nsx::memory::PagedArm64Memory ram(1024ull*1024ull*1024ull,&budget);
 assert(ram.Size()==1024ull*1024ull*1024ull);
 assert(ram.ResidentPages()==0&&budget.Snapshot().reservedBytes==0);

 std::uint32_t value=99;
 assert(ram.Read32(0x1000,value)&&value==0);
 assert(ram.Write32(0x1000,0x12345678u));
 assert(ram.ResidentPages()==1&&ram.ResidentBytes()==4096);
 assert(budget.Snapshot().reservedBytes==4096);
 assert(ram.Read32(0x1000,value)&&value==0x12345678u);

 // Cross-page write preflights both pages and stores little-endian bytes.
 assert(ram.Write32(4094,0xA1B2C3D4u));
 assert(ram.ResidentPages()==2);
 assert(ram.Read32(4094,value)&&value==0xA1B2C3D4u);

 // Only one page of budget remains: a two-page write must fail atomically.
 assert(ram.Write8(8192,0x5A));
 assert(ram.ResidentPages()==3&&budget.Snapshot().reservedBytes==12288);
 assert(!ram.Write16(12287,0xBEEF));
 assert(ram.ResidentPages()==3&&budget.Snapshot().reservedBytes==12288);
 std::uint8_t last=0;
 assert(ram.Read8(12287,last)&&last==0);
 assert(!ram.Write8(12288,1));
 assert(!ram.Read32(1024ull*1024ull*1024ull-2,value));

 // A write spanning two completely absent pages reserves both before mutation.
 nsx::core::MemoryBudget pairBudget(8192);
 nsx::memory::PagedArm64Memory pairRam(8192,&pairBudget);
 assert(pairRam.Write64(4092,0x8877665544332211ull));
 std::uint64_t wide=0;
 assert(pairRam.Read64(4092,wide)&&wide==0x8877665544332211ull);
 assert(pairRam.ResidentPages()==2&&pairBudget.Snapshot().reservedBytes==8192);
 pairRam.Clear();
 assert(pairBudget.Snapshot().reservedBytes==0);

 // Reads spanning an absent page return zero without allocating it.
 nsx::core::MemoryBudget readBudget(4096);
 nsx::memory::PagedArm64Memory readRam(8192,&readBudget);
 assert(readRam.Read32(4094,value)&&value==0);
 assert(readRam.ResidentPages()==0&&readBudget.Snapshot().reservedBytes==0);

 ram.Clear();
 assert(ram.ResidentPages()==0&&budget.Snapshot().reservedBytes==0);
 return 0;
}
