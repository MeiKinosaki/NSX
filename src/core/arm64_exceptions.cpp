#include "arm64_cpu.h"
namespace nsx::cpu {
void Arm64Interpreter::EnterSynchronousException(std::uint32_t ec, std::uint64_t far) noexcept {
 state_.elr_el1=state_.pc;
 state_.spsr_el1=(state_.n?(1ull<<31):0)|(state_.z?(1ull<<30):0)|(state_.c?(1ull<<29):0)|(state_.v?(1ull<<28):0)|((state_.current_el&3u)<<2);
 state_.esr_el1=static_cast<std::uint64_t>(ec&0x3Fu)<<26; state_.far_el1=far;
 state_.current_el=1; state_.pc=(state_.vbar_el1&~0x7FFull)+0x200ull; state_.halted=false;
}
} // namespace nsx::cpu
