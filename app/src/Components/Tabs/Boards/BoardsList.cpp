//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "BoardsList.hpp"

#include "Components/DataType/BoardRef.hpp"
#include "Components/MCC/BoardsList.hpp"
#include "DataInfo/BoardInfo.hpp"
#include "PCI/IdDatabase.hpp"
#include "WindowManager.hpp"

#include "amiga_std_light/iostream.hpp"
#include "amiga_std_light/sstream.hpp"
#include <iomanip>

namespace Components
{
    BoardsList::BoardsList(const std::vector<HiddSpec> &boards)
      : mBoards(boards)
      , mComponent(MCC::BoardsListBuilder().tagFormat("BAR,BAR,BAR,").tagTitle(true).tagFrame(MUI::Frame::Group).object())
    {
        for (auto &board : boards)
        {
            const std::string vendorId = board.vendorID != 0 ? ToString::FromHexValue(board.vendorID, 4) : "";
            const std::string deviceId = board.deviceID != 0 ? ToString::FromHexValue(board.deviceID, 4) : "";

            auto boardRef = BoardRef { "[" + vendorId + "] " + PCI::IdDatabase::GetVendorName(board.vendorID),
                                       "[" + deviceId + "] " + PCI::IdDatabase::GetDeviceName(board.vendorID, board.deviceID),
                                       PCI::IdDatabase::GetClassName(board.classCode), "" };
            mComponent.InsertSingleBottom(&boardRef);
        }
    }

    unsigned long BoardsList::OnActiveEntry()
    {
        auto activeEntry = mComponent.getActive();

        std::cout << "BoardsList::OnActiveEntry() activeEntry = " << activeEntry << std::endl;

        if (activeEntry < 0)
            return 0;

        std::cout << "going to open board attributes window for entry " << activeEntry << std::endl;

        // when entry is clicked, than open board attributes window (or bring it to front if already open) and show attributes of the board
        OpenBoardAttributes(activeEntry);

        return 0;
    }

    void BoardsList::OpenBoardAttributes(const long activeEntry) const
    {
        auto hiddSpec = mBoards[activeEntry];
        WindowManager::instance().getBoardAttributesWindow().Open({ PCI::IdDatabase::GetVendorName(hiddSpec.vendorID),
                                                                    PCI::IdDatabase::GetDeviceName(hiddSpec.vendorID, hiddSpec.deviceID),
                                                                    PCI::IdDatabase::GetClassName(hiddSpec.classCode), hiddSpec });
    }
}
