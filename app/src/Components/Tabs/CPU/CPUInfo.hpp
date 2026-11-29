//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#pragma once

#include "AOS/Resources/Processor/CPUInfo.hpp"

#include "Components/Base.hpp"
#include "Components/Core/Root.hpp"

#include "MUI/Group.hpp"

namespace Components
{
    class CPUInfo : public Root<MUI::Group>, public Base
    {
        AOS::Processor::CPUInfo mCPUInfo;

        MUI::Text mCPUModelText;

        MUI::Group mComponent;

      public:
        explicit CPUInfo(const AOS::Processor::CPUInfo &cpuSpec);

      protected:
        MUI::Group &muiRoot() const override
        {
            return const_cast<MUI::Group &>(mComponent);
        }
    };
}
