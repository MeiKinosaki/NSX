#include "arm64_memory.h"
#include <new>
namespace nsx::memory {
Arm64Memory::Arm64Memory(std::size_t size,nsx::core::MemoryBudget* budget):budget_(budget) {
 if(budget_ && !budget_->TryReserve(size)) throw std::bad_alloc();
 reservedBytes_=budget_?size:0;
 try { bytes_.resize(size,0); }
 catch(...) { if(budget_)budget_->Release(reservedBytes_); reservedBytes_=0; throw; }
}
Arm64Memory::~Arm64Memory(){if(budget_)budget_->Release(reservedBytes_);}
std::size_t Arm64Memory::Size()const noexcept{return bytes_.size();}
bool Arm64Memory::IsRangeValid(std::uint64_t a,std::size_t n)const noexcept{return a<=bytes_.size()&&n<=bytes_.size()-static_cast<std::size_t>(a);}
bool Arm64Memory::Read8(std::uint64_t a,std::uint8_t&v)const noexcept{if(!IsRangeValid(a,1))return false;v=bytes_[static_cast<std::size_t>(a)];return true;}
bool Arm64Memory::Read16(std::uint64_t a,std::uint16_t&v)const noexcept{if(!IsRangeValid(a,2))return false;auto i=static_cast<std::size_t>(a);v=static_cast<std::uint16_t>(bytes_[i])|static_cast<std::uint16_t>(static_cast<std::uint16_t>(bytes_[i+1])<<8);return true;}
bool Arm64Memory::Read32(std::uint64_t a,std::uint32_t&v)const noexcept{if(!IsRangeValid(a,4))return false;auto i=static_cast<std::size_t>(a);v=0;for(unsigned n=0;n<4;++n)v|=static_cast<std::uint32_t>(bytes_[i+n])<<(n*8u);return true;}
bool Arm64Memory::Read64(std::uint64_t a,std::uint64_t&v)const noexcept{if(!IsRangeValid(a,8))return false;auto i=static_cast<std::size_t>(a);v=0;for(unsigned n=0;n<8;++n)v|=static_cast<std::uint64_t>(bytes_[i+n])<<(n*8u);return true;}
bool Arm64Memory::Write8(std::uint64_t a,std::uint8_t v)noexcept{if(!IsRangeValid(a,1))return false;bytes_[static_cast<std::size_t>(a)]=v;return true;}
bool Arm64Memory::Write16(std::uint64_t a,std::uint16_t v)noexcept{if(!IsRangeValid(a,2))return false;auto i=static_cast<std::size_t>(a);for(unsigned n=0;n<2;++n)bytes_[i+n]=static_cast<std::uint8_t>(v>>(n*8u));return true;}
bool Arm64Memory::Write32(std::uint64_t a,std::uint32_t v)noexcept{if(!IsRangeValid(a,4))return false;auto i=static_cast<std::size_t>(a);for(unsigned n=0;n<4;++n)bytes_[i+n]=static_cast<std::uint8_t>(v>>(n*8u));return true;}
bool Arm64Memory::Write64(std::uint64_t a,std::uint64_t v)noexcept{if(!IsRangeValid(a,8))return false;auto i=static_cast<std::size_t>(a);for(unsigned n=0;n<8;++n)bytes_[i+n]=static_cast<std::uint8_t>(v>>(n*8u));return true;}
}
