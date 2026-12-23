//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "PciRomProbe.hpp"

#include "AOS/Oop/OopAttrBaseScope.hpp"
#include "AOS/Oop/OopObjectScope.hpp"

#include <hardware/pci.h>
#include <hidd/pci.h>
#include <proto/oop.h>
#include <utility/hooks.h>

extern OOP_AttrBase HiddPCIDeviceAttrBase;

namespace Backend
{
    struct RomProbeContext
    {
        unsigned long romBase;
        unsigned long romSize;
        RomProbeResult result;
    };

    static IPTR romProbeEnumerator(struct Hook *hook, OOP_Object *dev, APTR msg)
    {
        auto *ctx = static_cast<RomProbeContext *>(hook->h_Data);

        IPTR romBase = 0;
        OOP_GetAttr(dev, aHidd_PCIDevice_RomBase, &romBase);
        if (static_cast<unsigned long>(romBase) != ctx->romBase)
            return 0;

        ctx->result.found = true;
        ctx->result.romBar = HIDD_PCIDevice_ReadConfigLong(dev, PCICS_EXPROM_BASE);
        HIDD_PCIDevice_WriteConfigLong(dev, PCICS_EXPROM_BASE, ctx->result.romBar | PCI_ROM_BAR_ENABLE);
        ctx->result.romBarWithEnable = HIDD_PCIDevice_ReadConfigLong(dev, PCICS_EXPROM_BASE);

        const volatile unsigned char *rom = reinterpret_cast<const volatile unsigned char *>(ctx->romBase);
        for (int i = 0; i < 4; i++)
            ctx->result.bytes[i] = rom[i];

        // PCI expansion ROM images start with the signature 0x55 0xAA (bytes "U" and 0xAA)
        if (rom[0] == 0x55 && rom[1] == 0xAA)
        {
            // image size in the header is in 512-byte units
            unsigned long length = static_cast<unsigned long>(rom[2]) * 512;
            if (length == 0 || length > ctx->romSize)
                length = ctx->romSize;

            ctx->result.image.resize(length);
            // byte-by-byte copy from device memory (volatile source), must run while the ROM is still enabled
            for (unsigned long i = 0; i < length; i++)
                ctx->result.image[i] = rom[i];
        }

        HIDD_PCIDevice_WriteConfigLong(dev, PCICS_EXPROM_BASE, ctx->result.romBar);

        return 0;
    }

    RomProbeResult ProbePciRom(unsigned long romBase, unsigned long romSize)
    {
        RomProbeContext ctx { romBase, romSize, { } };

        OopAttrBaseScope hiddPCIDeviceAttrBaseScope(IID_Hidd_PCIDevice, true);
        if (!hiddPCIDeviceAttrBaseScope.isOpen())
            return ctx.result;

        HiddPCIDeviceAttrBase = hiddPCIDeviceAttrBaseScope.attrBase();
        OopObjectScope pciScope(AOS::Oop::OopClass::Hidd_PCI, true);
        if (pciScope.isOpen())
        {
            struct Hook h = { { 0 }, reinterpret_cast<APTR>(romProbeEnumerator), NULL, &ctx };
            struct TagItem tags[] = { { TAG_DONE, 0 } };
            HIDD_PCI_EnumDevices(pciScope.object(), &h, tags);
        }

        HiddPCIDeviceAttrBase = 0;

        return ctx.result;
    }
}
