#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <unordered_map>

class MicrocodeROM
{
public:
    static constexpr int STEP_BITS  = 3;
    static constexpr int INSTR_BITS = 8;
    static constexpr int SIZE       = 1 << (INSTR_BITS + STEP_BITS); // 2048

    MicrocodeROM(const std::string& signalsPath,
                 const std::string& microcodesPath);

private:
    std::array<uint32_t, SIZE> data;

    std::unordered_map<std::string, uint32_t> parseSignals(const std::string& signalsPath);
};