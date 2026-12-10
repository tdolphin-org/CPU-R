//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#pragma once

#include "Components/Core/Root.hpp"
#include "Components/MCC/ActionList.hpp"
#include "DataInfo/BoardInfo.hpp"

#include "MUI/Group.hpp"
#include "MUI/List.hpp"

#include <vector>

namespace Components
{
    struct HiddSpec
    {
        unsigned long vendorID;
        unsigned long deviceID;
        unsigned long classCode;
        unsigned long subClassCode;
        unsigned long subsystemVendorID;
        unsigned long subsystemID;
        unsigned long romBase;
        unsigned long romSize;
    };

    class BoardsList : public Root<MUI::List>, public MCC::ActionListDispatcher
    {
        MUI::List mComponent;

      public:
        explicit BoardsList(const std::vector<HiddSpec> &boards);

      protected:
        // implements pure virtual MCC::ActionListDispatcher
        unsigned long OnActiveEntry() override;
        unsigned long OnDoubleClickEntry() override;

      protected:
        MUI::List &muiRoot() const override
        {
            return const_cast<MUI::List &>(mComponent);
        }

      private:
        void OpenBoardAttributes(const long activeEntry) const;
    };
}