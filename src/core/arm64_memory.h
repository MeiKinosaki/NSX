#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace nsx::memory {

// Flat, little-endian RAM region for early CPU/core development.
// This is not the Switch physical memory map or its MMU.
class Arm64Memory {
public:
    explicit Arm64Memory(std::size_t size);

    std::size_t Size() const noexcept;
    bool Read8(std::uint64_t address, std::uint8_t& value) const noexcept;
    bool Read16(std::uint64_t address, std::uint16_t& value) const noexcept;
    bool Read32(std::uint64_t address, std::uint32_t& value) const noexcept;
    bool Read64(std::uint64_t address, std::uint64_t& value) const noexcept;
    bool Write8(std::uint64_t address, std::uint8_t value) noexcept;
    bool Write16(std::uint64_t address, std::uint16_t value) noexcept;
    bool Write32(std::uint64_t address, std::uint32_t value) noexcept;
    bool Write64(std::uint64_t address, std::uint64_t value) noexcept;

private:
    bool IsRangeValid(std::uint64_t address, std::size_t length) const noexcept;
    std::vector<std::uint8_t> bytes_;
};

} // namespace nsx::memory
