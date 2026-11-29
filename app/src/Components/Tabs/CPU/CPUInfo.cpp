//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "CPUInfo.hpp"

namespace Components
{
    CPUInfo::CPUInfo(const AOS::Processor::CPUInfo &cpuSpec)
      : mCPUInfo(cpuSpec)
      , mCPUModelText(ValueText("Model of CPU", mCPUInfo.modelString))
      , mComponent(MUI::GroupBuilder().vertical().tagColumns(2).tagChild(LabelText(MUIX_R "Model:")).tagChild(mCPUModelText).object())
    {
    }

}
