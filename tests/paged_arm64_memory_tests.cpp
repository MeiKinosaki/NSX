#include "paged_arm64_memory.h"
#include <cassert>
#include <cstdint>
int main(){
 nsx::core::MemoryBudget budget(8192);
 nsx::memory::PagedArm64Memory ram(1024ull*1024ull*1024ull,&budget);
 assert(ram.Size()==1024ull*1024ull*1024ull);
 assert(ram.ResidentPages()==0&&budget.Snapshot().reservedBytes==0);
 std::uint32_t value=99;
 assert(ram.Read32(0x1000,value)&&value==0);
 assert(ram.Write32(0x1000,0x12345678u));
 assert(ram.ResidentPages()==1&&ram.ResidentBytes()==4096);
 assert(budget.Snapshot().reservedBytes==4096);
 assert(ram.Read32(0x1000,value)&&value==0x12345678u);
 assert(ram.Write8(0x2000,0xAB));
 assert(ram.ResidentPages()==2&&budget.Snapshot().reservedBytes==8192);
 assert(!ram.Write8(0x3000,1));
 assert(ram.Read8(0x3000,*reinterpret_cast<std::uint8_t*>(&value)));
 ram.Clear();
 assert(ram.ResidentPages()==0&&budget.Snapshot().reservedBytes==0);
 assert(!ram.Read32(1024ull*1024ull*1024ull-2,value));
 return 0;
}
