//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "BoardsList.hpp"

#include "Components/DataType/BoardRef.hpp"
#include "PCI/IdDatabase.hpp"
#include "WindowManager.hpp"

#include "amiga_std_light/sstream.hpp"
#include <iomanip>

namespace Components
{
    BoardsList::BoardsList(const std::vector<HiddSpec> &boards)
      : mComponent(MCC::ActionListBuilder()
                       .tagFormat("BAR,BAR,BAR,")
                       .tagTitle(true)
                       .tagFrame(MUI::Frame::Group)
                       .object(*this))
    {
        BoardRef boardRefTest { "[0xffff] Test Manufacturer", "[0xff] Test Product", "Test Class", "Test Additional Info" };
        mComponent.InsertSingleBottom(&boardRefTest);

        for (auto &board : boards)
        {
            const std::string vendorId = board.vendorID != 0 ? ToString::FromHexValue(board.vendorID, 4) : "";
            const std::string deviceId = board.deviceID != 0 ? ToString::FromHexValue(board.deviceID, 4) : "";

            BoardRef boardRef { "[" + vendorId + "] " + PCI::IdDatabase::GetVendorName(board.vendorID), "[" + deviceId + "] ",
                                PCI::IdDatabase::GetClassName(board.classCode), "" };
            mComponent.InsertSingleBottom(&boardRef);
        }
    }

    unsigned long BoardsList::OnActiveEntry()
    {
        auto activeEntry = mComponent.getActive();
        if (activeEntry < 0)
            return 0;

        if (!WindowManager::instance().getBoardAttributesWindow().isOpen())
            return 0;

        // when board attributes window is open, than activate entry also show attributes of the active board
        OpenBoardAttributes(activeEntry);

        return 0;
    }

    unsigned long BoardsList::OnDoubleClickEntry()
    {
        auto activeEntry = mComponent.getActive();
        if (activeEntry < 0)
            return 0;

        // when entry is double clicked, than open board attributes window (or bring it to front if already open) and show attributes of the
        // active board
        OpenBoardAttributes(activeEntry);

        return 0;
    }

    void BoardsList::OpenBoardAttributes(const long activeEntry) const
    {
        // TODO : get board attributes and open board attributes window with them
    }
}
