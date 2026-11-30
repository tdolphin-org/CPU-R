//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#pragma once

#include "AOS/Resources/Processor/CPUInfo.hpp"

#include "Components/Base.hpp"
#include "Components/Core/Root.hpp"

#include "MUI/Floattext.hpp"
#include "MUI/Group.hpp"

namespace Components
{
    class CPUInfo : public Root<MUI::Group>, public Base
    {
        MUI::Text mModelText;
        MUI::Text mFamilyText;
        MUI::Text mArchitectureText;
        MUI::Text mEndiannessText;
        MUI::Text mVendorIdText;
        MUI::Floattext mFeaturesFloattext;
        MUI::Text mCPUL1InstructionCacheText;
        MUI::Text mCPUL1DataCacheText;
        MUI::Text mCPUL1CacheText;
        MUI::Text mCPUL2CacheText;
        MUI::Text mCPUL3CacheText;

        MUI::Group mComponent;

      public:
        explicit CPUInfo(const AOS::Processor::CPUInfo &cpuInfo);

      protected:
        MUI::Group &muiRoot() const override
        {
            return const_cast<MUI::Group &>(mComponent);
        }
    };
}
