//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "BoardsList.hpp"

#include "Components/DataType/BoardRef.hpp"
#include "DataInfo/BoardInfo.hpp"
#include "MUI/Notifier/Notifier.hpp"
#include "PCI/IdDatabase.hpp"
#include "WindowManager.hpp"

#include "amiga_std_light/sstream.hpp"
#include <iomanip>
#include <proto/exec.h>

namespace Components
{
    BoardsList::BoardsList(const std::vector<HiddSpec> &boards)
      : mBoards(boards)
      , mBoardsList(MCC::ActionListBuilder().tagFormat("BAR,BAR,BAR,").tagTitle(true).tagFrame(MUI::Frame::Group).object(*this))
      , mComponent(MUI::ListviewBuilder().tagList(mBoardsList).tagDoubleClick(true).object())
    {
        MUI::Notifier::from(mComponent).onDoubleClick(true).notifyObject(mBoardsList).method(MUIM_ActionOnDoubleClickEntry);

        for (auto &board : boards)
        {
            const std::string vendorId = board.vendorID != 0 ? ToString::FromHexValue(board.vendorID, 4) : "";
            const std::string deviceId = board.deviceID != 0 ? ToString::FromHexValue(board.deviceID, 4) : "";

            auto boardRef = BoardRef { "[" + vendorId + "] " + PCI::IdDatabase::GetVendorName(board.vendorID),
                                       "[" + deviceId + "] " + PCI::IdDatabase::GetDeviceName(board.vendorID, board.deviceID),
                                       PCI::IdDatabase::GetClassName(board.classCode), "" };
            mBoardsList.InsertSingleBottom(&boardRef);
        }
    }

    unsigned long BoardsList::OnActiveEntry()
    {
        auto activeEntry = mBoardsList.getActive();

        if (activeEntry < 0)
            return 0;

        if (!WindowManager::instance().getBoardAttributesWindow().isOpen())
            return 0;

        // when entry is selected, than show attributes of the board in the board attributes window (if it is open)
        OpenBoardAttributes(activeEntry);

        return 0;
    }

    unsigned long BoardsList::OnDoubleClickEntry()
    {
        auto activeEntry = mBoardsList.getActive();

        if (activeEntry < 0)
            return 0;

        // when entry is double clicked, than open board attributes window (or bring it to front if already open) and show attributes of the
        // board
        OpenBoardAttributes(activeEntry);

        return 0;
    }

    MCC::DispatchMethodResult BoardsList::OnConstructEntry(struct MUIP_List_Construct *msg)
    {
        auto *copy = static_cast<BoardRef *>(AllocPooled(msg->pool, sizeof(BoardRef)));
        if (copy)
            *copy = *reinterpret_cast<BoardRef *>(msg->entry);

        return { reinterpret_cast<unsigned long>(copy), true };
    }

    MCC::DispatchMethodResult BoardsList::OnDestructEntry(struct MUIP_List_Destruct *msg)
    {
        if (msg->entry)
            FreePooled(msg->pool, reinterpret_cast<APTR>(msg->entry), sizeof(BoardRef));

        return { 0, true };
    }

    MCC::DispatchMethodResult BoardsList::OnDisplayEntry(struct MUIP_List_Display *msg)
    {
        static BoardRef displayBoardRef;
        static char productHeader[] = MUIX_C "[ID] Product";
        static char classHeader[] = MUIX_C "Class";
        static char manufacturerHeader[] = MUIX_C "[ID] Manufacturer";
        static char infoHeader[] = MUIX_C "Info";

        auto array = msg->array;

        if (msg->entry)
        {
            displayBoardRef = *(BoardRef *)msg->entry;
            *array++ = displayBoardRef.device;
            *array++ = displayBoardRef.deviceClass;
            *array++ = displayBoardRef.vendor;
            *array = displayBoardRef.additionalInfo;
        }
        else
        {
            *array++ = productHeader;
            *array++ = classHeader;
            *array++ = manufacturerHeader;
            *array = infoHeader;
        }

        return { 0, true };
    }

    void BoardsList::OpenBoardAttributes(const long activeEntry) const
    {
        auto hiddSpec = mBoards[activeEntry];
        WindowManager::instance().getBoardAttributesWindow().Open({ PCI::IdDatabase::GetVendorName(hiddSpec.vendorID),
                                                                    PCI::IdDatabase::GetDeviceName(hiddSpec.vendorID, hiddSpec.deviceID),
                                                                    PCI::IdDatabase::GetClassName(hiddSpec.classCode), hiddSpec });
    }
}
