#include "paged_arm64_memory.h"
#include <array>
#include <limits>
#include <new>
namespace nsx::memory {
PagedArm64Memory::PagedArm64Memory(std::uint64_t size,nsx::core::MemoryBudget* budget) noexcept:guestSize_(size),budget_(budget){}
PagedArm64Memory::~PagedArm64Memory(){Clear();}
std::uint64_t PagedArm64Memory::Size()const noexcept{return guestSize_;}
std::size_t PagedArm64Memory::ResidentPages()const noexcept{return pages_.size();}
std::size_t PagedArm64Memory::ResidentBytes()const noexcept{
 if(pages_.size()>std::numeric_limits<std::size_t>::max()/PageSize)return std::numeric_limits<std::size_t>::max();
 return pages_.size()*PageSize;
}
bool PagedArm64Memory::Valid(std::uint64_t a,std::size_t n)const noexcept{return a<=guestSize_&&static_cast<std::uint64_t>(n)<=guestSize_-a;}
const PagedArm64Memory::Page* PagedArm64Memory::Find(std::uint64_t i)const noexcept{auto it=pages_.find(i);return it==pages_.end()?nullptr:it->second.get();}

bool PagedArm64Memory::EnsureRange(std::uint64_t address,std::size_t length) noexcept {
 if(!Valid(address,length)||length==0)return false;
 const std::uint64_t first=address/PageSize;
 const std::uint64_t last=(address+static_cast<std::uint64_t>(length)-1)/PageSize;
 if(first==last)return GetOrCreate(first)!=nullptr;
 // Scalar operations are at most eight bytes and therefore span at most two pages.
 const std::array<std::uint64_t,2> indices{first,last};
 std::array<std::unique_ptr<Page>,2> staged{};
 std::array<std::uint64_t,2> inserted{};
 std::size_t missing=0,insertedCount=0;
 for(auto index:indices)if(pages_.find(index)==pages_.end())++missing;
 if(missing==0)return true;
 if(missing>std::numeric_limits<std::size_t>::max()/PageSize)return false;
 const std::size_t reservation=missing*PageSize;
 if(budget_&&!budget_->TryReserve(reservation))return false;
 try {
  for(std::size_t i=0;i<indices.size();++i) {
   if(pages_.find(indices[i])!=pages_.end())continue;
   staged[i]=std::make_unique<Page>();
   staged[i]->fill(0);
  }
  for(std::size_t i=0;i<indices.size();++i) {
   if(!staged[i])continue;
   auto result=pages_.emplace(indices[i],std::move(staged[i]));
   if(result.second)inserted[insertedCount++]=indices[i];
  }
  return true;
 } catch(...) {
  for(std::size_t i=0;i<insertedCount;++i)pages_.erase(inserted[i]);
  if(budget_)budget_->Release(reservation);
  return false;
 }
}
PagedArm64Memory::Page* PagedArm64Memory::GetOrCreate(std::uint64_t i)noexcept{
 auto it=pages_.find(i);if(it!=pages_.end())return it->second.get();
 if(budget_&&!budget_->TryReserve(PageSize))return nullptr;
 try{
  auto page=std::make_unique<Page>{};page->fill(0);
  auto result=pages_.emplace(i,std::move(page));
  if(!result.second){if(budget_)budget_->Release(PageSize);return result.first->second.get();}
  return result.first->second.get();
 }catch(...){if(budget_)budget_->Release(PageSize);return nullptr;}
}
bool PagedArm64Memory::Read8(std::uint64_t a,std::uint8_t&v)const noexcept{
 if(!Valid(a,1))return false;const auto*p=Find(a/PageSize);v=p?(*p)[static_cast<std::size_t>(a%PageSize)]:0;return true;
}
bool PagedArm64Memory::Read16(std::uint64_t a,std::uint16_t&v)const noexcept{
 if(!Valid(a,2))return false;v=0;for(unsigned n=0;n<2;++n){std::uint8_t b=0;if(!Read8(a+n,b))return false;v|=static_cast<std::uint16_t>(b)<<(n*8u);}return true;
}
bool PagedArm64Memory::Read32(std::uint64_t a,std::uint32_t&v)const noexcept{
 if(!Valid(a,4))return false;v=0;for(unsigned n=0;n<4;++n){std::uint8_t b=0;if(!Read8(a+n,b))return false;v|=static_cast<std::uint32_t>(b)<<(n*8u);}return true;
}
bool PagedArm64Memory::Read64(std::uint64_t a,std::uint64_t&v)const noexcept{
 if(!Valid(a,8))return false;v=0;for(unsigned n=0;n<8;++n){std::uint8_t b=0;if(!Read8(a+n,b))return false;v|=static_cast<std::uint64_t>(b)<<(n*8u);}return true;
}
bool PagedArm64Memory::Write8(std::uint64_t a,std::uint8_t v)noexcept{
 if(!Valid(a,1))return false;auto*p=GetOrCreate(a/PageSize);if(!p)return false;(*p)[static_cast<std::size_t>(a%PageSize)]=v;return true;
}
bool PagedArm64Memory::Write16(std::uint64_t a,std::uint16_t v)noexcept{
 if(!EnsureRange(a,2))return false;for(unsigned n=0;n<2;++n){auto*p=pages_.find((a+n)/PageSize)->second.get();(*p)[static_cast<std::size_t>((a+n)%PageSize)]=static_cast<std::uint8_t>(v>>(n*8u));}return true;
}
bool PagedArm64Memory::Write32(std::uint64_t a,std::uint32_t v)noexcept{
 if(!EnsureRange(a,4))return false;for(unsigned n=0;n<4;++n){auto*p=pages_.find((a+n)/PageSize)->second.get();(*p)[static_cast<std::size_t>((a+n)%PageSize)]=static_cast<std::uint8_t>(v>>(n*8u));}return true;
}
bool PagedArm64Memory::Write64(std::uint64_t a,std::uint64_t v)noexcept{
 if(!EnsureRange(a,8))return false;for(unsigned n=0;n<8;++n){auto*p=pages_.find((a+n)/PageSize)->second.get();(*p)[static_cast<std::size_t>((a+n)%PageSize)]=static_cast<std::uint8_t>(v>>(n*8u));}return true;
}
void PagedArm64Memory::Clear()noexcept{const auto count=pages_.size();pages_.clear();if(budget_&&count)budget_->Release(count*PageSize);}
} // namespace nsx::memory
