#include "arm64_memory.h"

namespace nsx::memory {

Arm64Memory::Arm64Memory(std::size_t size) : bytes_(size, 0) {}

std::size_t Arm64Memory::Size() const noexcept { return bytes_.size(); }

bool Arm64Memory::IsRangeValid(std::uint64_t address, std::size_t length) const noexcept {
    return address <= bytes_.size() && length <= bytes_.size() - static_cast<std::size_t>(address);
}

bool Arm64Memory::Read8(std::uint64_t address, std::uint8_t& value) const noexcept {
    if (!IsRangeValid(address, 1)) return false;
    value = bytes_[static_cast<std::size_t>(address)];
    return true;
}

bool Arm64Memory::Read16(std::uint64_t address, std::uint16_t& value) const noexcept {
    if (!IsRangeValid(address, 2)) return false;
    const auto i = static_cast<std::size_t>(address);
    value = static_cast<std::uint16_t>(bytes_[i]) |
            static_cast<std::uint16_t>(static_cast<std::uint16_t>(bytes_[i + 1]) << 8);
    return true;
}

bool Arm64Memory::Read32(std::uint64_t address, std::uint32_t& value) const noexcept {
    if (!IsRangeValid(address, 4)) return false;
    const auto i = static_cast<std::size_t>(address);
    value = 0;
    for (unsigned n = 0; n < 4; ++n)
        value |= static_cast<std::uint32_t>(bytes_[i + n]) << (n * 8u);
    return true;
}

bool Arm64Memory::Read64(std::uint64_t address, std::uint64_t& value) const noexcept {
    if (!IsRangeValid(address, 8)) return false;
    const auto i = static_cast<std::size_t>(address);
    value = 0;
    for (unsigned n = 0; n < 8; ++n)
        value |= static_cast<std::uint64_t>(bytes_[i + n]) << (n * 8u);
    return true;
}

bool Arm64Memory::Write8(std::uint64_t address, std::uint8_t value) noexcept {
    if (!IsRangeValid(address, 1)) return false;
    bytes_[static_cast<std::size_t>(address)] = value;
    return true;
}

bool Arm64Memory::Write16(std::uint64_t address, std::uint16_t value) noexcept {
    if (!IsRangeValid(address, 2)) return false;
    const auto i = static_cast<std::size_t>(address);
    for (unsigned n = 0; n < 2; ++n)
        bytes_[i + n] = static_cast<std::uint8_t>(value >> (n * 8u));
    return true;
}

bool Arm64Memory::Write32(std::uint64_t address, std::uint32_t value) noexcept {
    if (!IsRangeValid(address, 4)) return false;
    const auto i = static_cast<std::size_t>(address);
    for (unsigned n = 0; n < 4; ++n)
        bytes_[i + n] = static_cast<std::uint8_t>(value >> (n * 8u));
    return true;
}

bool Arm64Memory::Write64(std::uint64_t address, std::uint64_t value) noexcept {
    if (!IsRangeValid(address, 8)) return false;
    const auto i = static_cast<std::size_t>(address);
    for (unsigned n = 0; n < 8; ++n)
        bytes_[i + n] = static_cast<std::uint8_t>(value >> (n * 8u));
    return true;
}

} // namespace nsx::memory
