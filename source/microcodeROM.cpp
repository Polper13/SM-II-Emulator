#include "microcodeROM.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

MicrocodeROM::MicrocodeROM(const std::string& signalsPath, const std::string& microcodesPath)
{
    // 1. build a <signal name> -> <signal bit> map
    // 2. parse each instruction
}

std::unordered_map<std::string, uint32_t> MicrocodeROM::parseSignals(const std::string& signalsPath)
{
    std::ifstream file(signalsPath);
    if (!file)
        throw std::runtime_error("Cannot open " + signalPath);

    std::unordered_map<std::string, uint32_t> signalMap;
    std::string line;

    while (std::getline(file, line))
    {
        // if we find '#', remove everything past it on that line
        if (auto pos = line.find('#'); pos != std::string::npos)
            line.erase(pos);

        std::istringstream ss(line);
        std::string signal, value;

        // blank, comment only or malformed line -> skip
        if (!(ss >> signal >> value))
            continue;

        std::size_t pos;
        int shift = std::stoi(value, &pos, 10);
        if (pos != value.size())
            throw std::runtime_error("Bad value: " + value);

        if (shift < 0 || shift >= 32)
            throw std::runtime_error("Bit shift out of bounds: " + std::to_string(shift));

        signalMap[signal] = 1u << shift;
    }
}