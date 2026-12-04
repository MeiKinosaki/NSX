#include "arm64_cpu.h"

namespace nsx::cpu {
namespace {
constexpr std::uint32_t NOP=0xD503201Fu, ADD_MASK=0x1F000000u, ADD_IMM=0x11000000u;
constexpr std::uint32_t LOGICAL_REG_MASK=0x1F200000u, LOGICAL_REG=0x0A000000u;
constexpr std::uint32_t MOV_MASK=0x7F800000u, MOVN=0x12800000u, MOVZ=0x52800000u, MOVK=0x72800000u, BR_MASK=0xFC000000u;
constexpr std::uint32_t B=0x14000000u, BL=0x94000000u, RET_MASK=0xFFFFFC1Fu, RET=0xD65F0000u;
constexpr std::uint32_t BR_REG=0xD61F0000u, BCOND_MASK=0xFF000010u, BCOND=0x54000000u;
constexpr std::uint32_t CB_MASK=0x7E000000u, CBZ=0x34000000u;
std::int64_t SX(std::uint64_t v,unsigned bits) noexcept {
 const std::uint64_t sign=std::uint64_t{1}<<(bits-1);
 return static_cast<std::int64_t>((v^sign)-sign);
}
bool Cond(const Arm64State&s,unsigned c) noexcept {
 switch(c){case 0:return s.z;case 1:return !s.z;case 2:return s.c;case 3:return !s.c;
 case 4:return s.n;case 5:return !s.n;case 6:return s.v;case 7:return !s.v;
 case 8:return s.c&&!s.z;case 9:return !s.c||s.z;case 10:return s.n==s.v;
 case 11:return s.n!=s.v;case 12:return !s.z&&(s.n==s.v);case 13:return s.z||(s.n!=s.v);
 case 14:return true;default:return false;}
}
}
std::uint64_t Arm64Interpreter::ReadRegister(const Arm64State&s,unsigned i,bool wide,bool sp) noexcept {
 if(i==31)return sp?s.sp:0; return wide?s.x[i]:static_cast<std::uint32_t>(s.x[i]);
}
void Arm64Interpreter::WriteRegister(Arm64State&s,unsigned i,std::uint64_t v,bool wide,bool sp) noexcept {
 if(i==31){if(sp)s.sp=wide?v:static_cast<std::uint32_t>(v);return;}
 s.x[i]=wide?v:static_cast<std::uint32_t>(v);
}
void Arm64Interpreter::SetNz(std::uint64_t v,bool wide) noexcept {
 if(!wide)v=static_cast<std::uint32_t>(v);
 state_.n=wide?((v>>63)!=0):((v>>31)!=0);state_.z=v==0;
}
StepResult Arm64Interpreter::Execute(std::uint32_t i) noexcept {
 if(state_.halted)return StepResult::Halted;
 const std::uint64_t old=state_.pc;state_.pc+=4;
 if(i==NOP)return StepResult::Executed;
 // MRS/MSR: deliberately limited system-register subset.
 const std::uint32_t sys=i&0xFFFFFFE0u;
 const unsigned rt=i&31u;
 if(sys==0xD5384240u){ WriteRegister(state_,rt,state_.current_el<<2,true,false); return StepResult::Executed; } // MRS CurrentEL
 if(sys==0xD53BD040u){ WriteRegister(state_,rt,state_.tpidr_el0,true,false); return StepResult::Executed; }
 if(sys==0xD53C4020u){ if(state_.current_el==0){state_.pc=old;return StepResult::UnsupportedInstruction;} WriteRegister(state_,rt,state_.elr_el1,true,false); return StepResult::Executed; }
 if(sys==0xD53C4000u){ if(state_.current_el==0){state_.pc=old;return StepResult::UnsupportedInstruction;} WriteRegister(state_,rt,state_.spsr_el1,true,false); return StepResult::Executed; }
 if(sys==0xD53C5200u){ if(state_.current_el==0){state_.pc=old;return StepResult::UnsupportedInstruction;} WriteRegister(state_,rt,state_.esr_el1,true,false); return StepResult::Executed; }
 if(sys==0xD53C6000u){ if(state_.current_el==0){state_.pc=old;return StepResult::UnsupportedInstruction;} WriteRegister(state_,rt,state_.far_el1,true,false); return StepResult::Executed; }
 if(sys==0xD53CC000u){ if(state_.current_el==0){state_.pc=old;return StepResult::UnsupportedInstruction;} WriteRegister(state_,rt,state_.vbar_el1,true,false); return StepResult::Executed; }
 if(sys==0xD51BD040u){ state_.tpidr_el0=ReadRegister(state_,rt,true,false); return StepResult::Executed; }
 if(sys==0xD51C4020u){ if(state_.current_el==0){state_.pc=old;return StepResult::UnsupportedInstruction;} state_.elr_el1=ReadRegister(state_,rt,true,false); return StepResult::Executed; }
 if(sys==0xD51C4000u){ if(state_.current_el==0){state_.pc=old;return StepResult::UnsupportedInstruction;} state_.spsr_el1=ReadRegister(state_,rt,true,false); return StepResult::Executed; }
 if(sys==0xD51C6000u){ if(state_.current_el==0){state_.pc=old;return StepResult::UnsupportedInstruction;} state_.far_el1=ReadRegister(state_,rt,true,false); return StepResult::Executed; }
 if(sys==0xD51CC000u){ if(state_.current_el==0){state_.pc=old;return StepResult::UnsupportedInstruction;} state_.vbar_el1=ReadRegister(state_,rt,true,false)&~0x7FFull; return StepResult::Executed; }
 if((i&MOV_MASK)==MOVN){
  const bool wide=(i>>31)!=0;const unsigned hw=(i>>21)&3u;
  if(!wide&&hw>1){state_.pc=old;return StepResult::UnsupportedInstruction;}
  const std::uint64_t imm=static_cast<std::uint64_t>((i>>5)&0xFFFFu)<<(hw*16u);
  WriteRegister(state_,i&31u,~imm,wide,false);
  return StepResult::Executed;
 }
 if((i&MOV_MASK)==MOVZ){
  bool wide=(i>>31)!=0;unsigned hw=(i>>21)&3u;
  if(!wide&&hw>1){state_.pc=old;return StepResult::UnsupportedInstruction;}
  auto imm=static_cast<std::uint64_t>((i>>5)&0xFFFFu);
  WriteRegister(state_,i&31u,imm<<(hw*16u),wide,false);return StepResult::Executed;
 }
 if((i&MOV_MASK)==MOVK){
  const bool wide=(i>>31)!=0;const unsigned hw=(i>>21)&3u;
  if(!wide&&hw>1){state_.pc=old;return StepResult::UnsupportedInstruction;}
  const unsigned shift=hw*16u;
  const std::uint64_t laneMask=0xFFFFull<<shift;
  const std::uint64_t imm=static_cast<std::uint64_t>((i>>5)&0xFFFFu)<<shift;
  const std::uint64_t prior=ReadRegister(state_,i&31u,wide,false);
  WriteRegister(state_,i&31u,(prior&~laneMask)|imm,wide,false);
  return StepResult::Executed;
 }
 if((i&LOGICAL_REG_MASK)==LOGICAL_REG){
  const bool wide=(i>>31)!=0;
  const unsigned opc=(i>>29)&3u, shiftType=(i>>22)&3u;
  const unsigned rm=(i>>16)&31u, amount=(i>>10)&63u;
  const unsigned rn=(i>>5)&31u, rd=i&31u;
  if((i&(1u<<21))!=0 || (!wide&&amount>=32u) || (wide&&amount>=64u) || shiftType==3u){
   state_.pc=old;return StepResult::UnsupportedInstruction;
  }
  const std::uint64_t mask=wide?~0ull:0xFFFFFFFFull;
  const std::uint64_t lhs=ReadRegister(state_,rn,wide,false)&mask;
  std::uint64_t rhs=ReadRegister(state_,rm,wide,false)&mask;
  if(amount){
   if(shiftType==0u) rhs=(rhs<<amount)&mask;
   else if(shiftType==1u) rhs>>=amount;
   else {
    const bool negative=wide?((rhs>>63)!=0):((rhs>>31)!=0);
    rhs>>=amount;
    if(negative){
     const unsigned bits=wide?64u:32u;
     rhs|=(mask<<(bits-amount))&mask;
    }
   }
  }
  std::uint64_t result=0;
  if(opc==0u) result=lhs&rhs;       // AND
  else if(opc==1u) result=lhs|rhs;  // ORR
  else if(opc==2u) result=lhs^rhs;  // EOR
  else result=lhs&rhs;              // ANDS
  result&=mask;
  WriteRegister(state_,rd,result,wide,false);
  if(opc==3u){SetNz(result,wide);state_.c=false;state_.v=false;}
  return StepResult::Executed;
 }
 if((i&0x1F200000u)==0x0B000000u){
  const bool wide=(i>>31)!=0, sub=((i>>30)&1u)!=0, flags=((i>>29)&1u)!=0;
  const unsigned shiftType=(i>>22)&3u, amount=(i>>10)&63u;
  const unsigned rm=(i>>16)&31u, rn=(i>>5)&31u, rd=i&31u;
  if(shiftType==3u || (!wide&&amount>=32u) || (wide&&amount>=64u)){
   state_.pc=old;return StepResult::UnsupportedInstruction;
  }
  const std::uint64_t mask=wide?~0ull:0xFFFFFFFFull;
  const std::uint64_t lhs=ReadRegister(state_,rn,wide,false)&mask;
  std::uint64_t rhs=ReadRegister(state_,rm,wide,false)&mask;
  if(amount){
   if(shiftType==0u) rhs=(rhs<<amount)&mask;
   else if(shiftType==1u) rhs>>=amount;
   else {
    const bool negative=wide?((rhs>>63)!=0):((rhs>>31)!=0);
    rhs>>=amount;
    if(negative){const unsigned bits=wide?64u:32u;rhs|=(mask<<(bits-amount))&mask;}
   }
  }
  const std::uint64_t result=sub?(lhs-rhs):(lhs+rhs);
  const std::uint64_t value=result&mask;
  WriteRegister(state_,rd,value,wide,false);
  if(flags){
   SetNz(value,wide);
   if(wide){
    state_.c=sub?(lhs>=rhs):(result<lhs);
    state_.v=sub?(((lhs^rhs)&(lhs^result)&(1ull<<63))!=0):(((~(lhs^rhs))&(lhs^result)&(1ull<<63))!=0);
   }else{
    const auto a=static_cast<std::uint32_t>(lhs),b=static_cast<std::uint32_t>(rhs),r=static_cast<std::uint32_t>(result);
    state_.c=sub?(a>=b):(result>0xFFFFFFFFull);
    state_.v=sub?(((a^b)&(a^r)&0x80000000u)!=0):(((~(a^b))&(a^r)&0x80000000u)!=0);
   }
  }
  return StepResult::Executed;
 }
 // ADC/ADCS/SBC/SBCS: add/subtract with carry.
 if((i&0x1FE0FC00u)==0x1A000000u){
  const bool wide=(i>>31)!=0, sub=((i>>30)&1u)!=0, flags=((i>>29)&1u)!=0;
  const unsigned rm=(i>>16)&31u,rn=(i>>5)&31u,rd=i&31u;
  const std::uint64_t mask=wide?~0ull:0xFFFFFFFFull;
  const unsigned bits=wide?64u:32u;
  const std::uint64_t sign=std::uint64_t{1}<<(bits-1);
  const std::uint64_t lhs=ReadRegister(state_,rn,wide,false)&mask;
  const std::uint64_t rhs=ReadRegister(state_,rm,wide,false)&mask;
  const std::uint64_t operand2=sub?(~rhs&mask):rhs;
  const std::uint64_t carryIn=state_.c?1u:0u;
  const std::uint64_t partial=(lhs+operand2)&mask;
  const bool carry1=partial<lhs;
  const std::uint64_t result=(partial+carryIn)&mask;
  const bool carry2=result<partial;
  WriteRegister(state_,rd,result,wide,false);
  if(flags){
   SetNz(result,wide);
   state_.c=carry1||carry2;
   state_.v=((~(lhs^operand2)&(lhs^result)&sign)!=0);
  }
  return StepResult::Executed;
 }
 if((i&ADD_MASK)==ADD_IMM){
  bool wide=(i>>31)!=0,sub=((i>>30)&1u)!=0,flags=((i>>29)&1u)!=0;
  unsigned shift=(i>>22)&1u,rn=(i>>5)&31u,rd=i&31u;
  std::uint64_t rhs=static_cast<std::uint64_t>((i>>10)&0xFFFu)<<(shift?12u:0u);
  std::uint64_t lhs=ReadRegister(state_,rn,wide,true),res=sub?lhs-rhs:lhs+rhs;
  std::uint64_t val=wide?res:static_cast<std::uint32_t>(res);
  WriteRegister(state_,rd,val,wide,!flags);
  if(flags){SetNz(val,wide);if(wide){
   state_.c=sub?lhs>=rhs:res<lhs;
   state_.v=sub?(((lhs^rhs)&(lhs^res)&(1ull<<63))!=0):(((~(lhs^rhs))&(lhs^res)&(1ull<<63))!=0);
  }else{auto a=static_cast<std::uint32_t>(lhs),b=static_cast<std::uint32_t>(rhs),r=static_cast<std::uint32_t>(res);
   state_.c=sub?a>=b:res>0xFFFFFFFFull;
   state_.v=sub?(((a^b)&(a^r)&0x80000000u)!=0):(((~(a^b))&(a^r)&0x80000000u)!=0);
  }}return StepResult::Executed;
 }
 if((i&BR_MASK)==B||(i&BR_MASK)==BL){
  if((i&BR_MASK)==BL)state_.x[30]=old+4;
  state_.pc=old+SX(i&0x03FFFFFFu,26)*4;return StepResult::Executed;
 }
 if((i&BCOND_MASK)==BCOND){
  unsigned c=i&15u;if(c==15){state_.pc=old;return StepResult::UnsupportedInstruction;}
  if(Cond(state_,c))state_.pc=old+SX((i>>5)&0x7FFFFu,19)*4;
  return StepResult::Executed;
 }
 if((i&CB_MASK)==CBZ){
  bool wide=(i>>31)!=0,nonzero=((i>>24)&1u)!=0;unsigned rt=i&31u;
  auto value=ReadRegister(state_,rt,wide,false);
  if((value!=0)==nonzero)state_.pc=old+SX((i>>5)&0x7FFFFu,19)*4;
  return StepResult::Executed;
 }
 if((i&RET_MASK)==BR_REG){
  unsigned rn=(i>>5)&31u;if(rn==31){state_.pc=old;return StepResult::UnsupportedInstruction;}
  state_.pc=state_.x[rn];return StepResult::Executed;
 }
 if((i&0xFFFFFC1Fu)==0xD69F0000u){ // ERET
  if(state_.current_el==0){state_.pc=old;return StepResult::UnsupportedInstruction;}
  const std::uint64_t saved=state_.spsr_el1;
  state_.n=(saved&(1ull<<31))!=0; state_.z=(saved&(1ull<<30))!=0;
  state_.c=(saved&(1ull<<29))!=0; state_.v=(saved&(1ull<<28))!=0;
  state_.current_el=static_cast<unsigned>((saved>>2)&3u);
  state_.pc=state_.elr_el1; return StepResult::Executed;
 }
 if((i&RET_MASK)==RET){
  unsigned rn=(i>>5)&31u;state_.pc=rn==31?0:state_.x[rn];return StepResult::Executed;
 }
 state_.pc=old;return StepResult::UnsupportedInstruction;
}
} // namespace nsx::cpu
