#include "arm64_machine.h"

namespace nsx::core {
namespace {
bool IsUnsignedLoadStore(std::uint32_t i) noexcept { return (i & 0x3B000000u) == 0x39000000u; }
std::uint64_t Base(const nsx::cpu::Arm64State& s,unsigned n) noexcept { return n==31?s.sp:s.x[n]; }
std::uint64_t Target(const nsx::cpu::Arm64State& s,unsigned n,bool wide) noexcept {
    if(n==31)return 0; return wide?s.x[n]:static_cast<std::uint32_t>(s.x[n]);
}
void SetTarget(nsx::cpu::Arm64State& s,unsigned n,std::uint64_t v,bool wide) noexcept {
    if(n!=31)s.x[n]=wide?v:static_cast<std::uint32_t>(v);
}
}
Arm64Machine::Arm64Machine(std::size_t n, nsx::core::MemoryBudget* budget):memory_(n,budget),interpreter_(state_){}
bool Arm64Machine::Translate(std::uint64_t va,nsx::memory::AccessType access,
                             std::uint64_t& pa) const noexcept {
    if(!mmuEnabled_){pa=va;return true;}
    const auto result=mmu_.Walk(va,access,unprivileged_);
    if(!result.ok)return false;
    pa=result.physicalAddress;
    return true;
}
MachineStepResult Arm64Machine::Step() noexcept {
    if(state_.halted)return MachineStepResult::Halted;
    std::uint64_t fetchAddress=0;
    if(!Translate(state_.pc,nsx::memory::AccessType::Execute,fetchAddress))
        return MachineStepResult::MemoryFault;
    std::uint32_t i=0;
    if(!memory_.Read32(fetchAddress,i))return MachineStepResult::MemoryFault;
    if(IsUnsignedLoadStore(i)){
        const unsigned size=(i>>30)&3u, opc=(i>>22)&3u;
        if(opc>1)return MachineStepResult::UnsupportedInstruction;
        const bool load=opc==1;
        const unsigned rn=(i>>5)&31u,rt=i&31u;
        const std::uint64_t off=static_cast<std::uint64_t>((i>>10)&0xFFFu)<<size;
        const std::uint64_t base=Base(state_,rn);
        if(off>UINT64_MAX-base)return MachineStepResult::MemoryFault;
        const auto address=base+off;
        std::uint64_t physicalAddress=0;
        if(!Translate(address,load?nsx::memory::AccessType::Read:nsx::memory::AccessType::Write,
                      physicalAddress))return MachineStepResult::MemoryFault;
        bool ok=false;
        if(load){
            std::uint64_t value=0;
            switch(size){
            case 0:{std::uint8_t v=0;ok=memory_.Read8(physicalAddress,v);value=v;break;}
            case 1:{std::uint16_t v=0;ok=memory_.Read16(physicalAddress,v);value=v;break;}
            case 2:{std::uint32_t v=0;ok=memory_.Read32(physicalAddress,v);value=v;break;}
            default:ok=memory_.Read64(physicalAddress,value);break;
            }
            if(!ok)return MachineStepResult::MemoryFault;
            SetTarget(state_,rt,value,size==3);
        }else{
            const auto value=Target(state_,rt,size==3);
            switch(size){
            case 0:ok=memory_.Write8(physicalAddress,static_cast<std::uint8_t>(value));break;
            case 1:ok=memory_.Write16(physicalAddress,static_cast<std::uint16_t>(value));break;
            case 2:ok=memory_.Write32(physicalAddress,static_cast<std::uint32_t>(value));break;
            default:ok=memory_.Write64(physicalAddress,value);break;
            }
            if(!ok)return MachineStepResult::MemoryFault;
        }
        state_.pc+=4;
        return MachineStepResult::Executed;
    }
    switch(interpreter_.Execute(i)){
    case nsx::cpu::StepResult::Executed:return MachineStepResult::Executed;
    case nsx::cpu::StepResult::Halted:return MachineStepResult::Halted;
    case nsx::cpu::StepResult::UnsupportedInstruction:return MachineStepResult::UnsupportedInstruction;
    }
    return MachineStepResult::UnsupportedInstruction;
}
nsx::cpu::Arm64State& Arm64Machine::State() noexcept{return state_;}
const nsx::cpu::Arm64State& Arm64Machine::State()const noexcept{return state_;}
nsx::memory::PagedArm64Memory& Arm64Machine::Memory()noexcept{return memory_;}
const nsx::memory::PagedArm64Memory& Arm64Machine::Memory()const noexcept{return memory_;}
nsx::memory::PagedArm64Memory& Arm64Machine::PagedMemory()noexcept{return memory_;}
const nsx::memory::PagedArm64Memory& Arm64Machine::PagedMemory()const noexcept{return memory_;}
nsx::memory::Arm64Mmu& Arm64Machine::Mmu()noexcept{return mmu_;}
const nsx::memory::Arm64Mmu& Arm64Machine::Mmu()const noexcept{return mmu_;}
void Arm64Machine::EnableMmu(bool enabled,bool unprivileged)noexcept{
    mmuEnabled_=enabled;unprivileged_=unprivileged;
}
} // namespace nsx::core
