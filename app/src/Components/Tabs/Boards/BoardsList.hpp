//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#pragma once

#include "Components/Core/Root.hpp"
#include "Components/MCC/ActionList.hpp"
#include "DataInfo/HiddSpec.hpp"

#include "MUI/Group.hpp"
#include "MUI/List.hpp"

#include <vector>

namespace Components
{
    class BoardsList : public Root<MUI::List>, public MCC::ActionListDispatcher
    {
        std::vector<HiddSpec> mBoards;

        MUI::List mComponent;

      public:
        explicit BoardsList(const std::vector<HiddSpec> &boards);

      protected:
        // implements pure virtual MCC::ActionListDispatcher
        unsigned long OnActiveEntry() override;

        MCC::DispatchMethodResult OnConstructEntry(struct MUIP_List_Construct *msg) override;
        MCC::DispatchMethodResult OnDestructEntry(struct MUIP_List_Destruct *msg) override;
        MCC::DispatchMethodResult OnDisplayEntry(struct MUIP_List_Display *msg) override;

      protected:
        MUI::List &muiRoot() const override
        {
            return const_cast<MUI::List &>(mComponent);
        }

      private:
        void OpenBoardAttributes(const long activeEntry) const;
    };
}