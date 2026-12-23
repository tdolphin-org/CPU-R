//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#pragma once

#include <vector>

namespace Backend
{
    // bit 0 of the Expansion ROM Base Address register (PCICS_EXPROM_BASE) enables the ROM (PCI Local Bus Specification)
    constexpr unsigned long PCI_ROM_BAR_ENABLE = 0x1;

    struct RomProbeResult
    {
        bool found = false;
        unsigned long romBar = 0;
        unsigned long romBarWithEnable = 0;
        unsigned char bytes[4] = { 0, 0, 0, 0 };
        std::vector<unsigned char> image;
    };

    // temporarily enables the expansion ROM of the device with given ROM base, copies the ROM image, restores ROM BAR
    RomProbeResult ProbePciRom(unsigned long romBase, unsigned long romSize);
}
