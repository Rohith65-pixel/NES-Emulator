#pragma once
#include <cstdint>
#include "olc6502.h"

#include <vector>

class Bus {
    public :
        olc6502 cpu;
        std::vector<uint8_t> ram = std::vector<uint8_t>(64 * 1024,0);

        Bus();
        ~Bus();

        void write(uint16_t addr,uint8_t data);
        uint8_t read(uint16_t addr,bool bReadOnly = false);
};