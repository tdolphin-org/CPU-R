//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "BoardsTab.hpp"

#include "AOS/Oop/OopAttrBaseScope.hpp"
#include "MUI/Core/MakeObject.hpp"

#include <hidd/pci.h>
#include <proto/oop.h>
#include <utility/hooks.h>

#include "amiga_std_light/iostream.hpp"

#include <vector>

OOP_AttrBase HiddPCIDeviceAttrBase;

static Components::HiddSpec ReadHiddSpec(OOP_Object *dev)
{
    IPTR vendorID = 0;
    IPTR deviceID = 0;
    IPTR classCode = 0;
    IPTR subClassCode = 0;
    IPTR subsystemVendorID = 0;
    IPTR subsystemID = 0;
    IPTR romBase = 0;
    IPTR romSize = 0;

    OOP_GetAttr(dev, aHidd_PCIDevice_VendorID, &vendorID);
    OOP_GetAttr(dev, aHidd_PCIDevice_ProductID, &deviceID);
    OOP_GetAttr(dev, aHidd_PCIDevice_Class, &classCode);
    OOP_GetAttr(dev, aHidd_PCIDevice_SubClass, &subClassCode);
    OOP_GetAttr(dev, aHidd_PCIDevice_SubsystemVendorID, &subsystemVendorID);
    OOP_GetAttr(dev, aHidd_PCIDevice_SubsystemID, &subsystemID);
    OOP_GetAttr(dev, aHidd_PCIDevice_RomBase, &romBase);
    OOP_GetAttr(dev, aHidd_PCIDevice_RomSize, &romSize);

    return { static_cast<unsigned long>(vendorID),
             static_cast<unsigned long>(deviceID),
             static_cast<unsigned long>(classCode),
             static_cast<unsigned long>(subClassCode),
             static_cast<unsigned long>(subsystemVendorID),
             static_cast<unsigned long>(subsystemID),
             static_cast<unsigned long>(romBase),
             static_cast<unsigned long>(romSize) };
}

static IPTR enumerator(struct Hook *hook, OOP_Object *dev, APTR msg)
{
    auto *boards = static_cast<std::vector<Components::HiddSpec> *>(hook->h_Data);
    boards->push_back(ReadHiddSpec(dev));
    return 0;
}

static std::vector<Components::HiddSpec> EnumeratePciDevices()
{
    std::vector<Components::HiddSpec> boards;
    OopAttrBaseScope hiddPCIDeviceAttrBaseScope(IID_Hidd_PCIDevice, true);
    if (!hiddPCIDeviceAttrBaseScope.isOpen())
    {
#ifdef TRACE
        std::cout << "Failed to obtain HiddPCIDeviceAttrBase!" << std::endl;
#endif
        return boards;
    }

    HiddPCIDeviceAttrBase = hiddPCIDeviceAttrBaseScope.attrBase();
    OOP_Object *pci = (OOP_Object *)OOP_NewObject(NULL, CLID_Hidd_PCI, NULL);
    if (pci)
    {
        struct Hook h = { { 0 }, reinterpret_cast<APTR>(enumerator), NULL, &boards };
        struct TagItem tags[] = { { TAG_DONE, 0 } };
        HIDD_PCI_EnumDevices(pci, &h, tags);
        OOP_DisposeObject(pci);
    }
    else
    {
#ifdef TRACE
        std::cout << "Failed to create Hidd_PCI object!" << std::endl;
#endif
    }

    HiddPCIDeviceAttrBase = 0;
    return boards;
}

namespace Components
{
    BoardsTab::BoardsTab()
      : mBoardsList(EnumeratePciDevices())
      , mComponent(MUI::GroupBuilder()
                       .vertical()
                       .tagChild(mBoardsList)
                       .tagChild(MUI::TextBuilder()
                                     .tagFont(MUI::Font::Tiny)
                                     .tagContents(MUIX_L "Double click on list item to view board attributes.")
                                     .object())
                       .object())
    {
    }

    BoardsTab::~BoardsTab() { }
}
