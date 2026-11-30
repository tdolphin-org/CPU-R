//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "CPUTab.hpp"

#include "AOS/Resources/Processor/Resource.hpp"
#include "MUI/Core/MakeObject.hpp"
#include "MUI/Image.hpp"

#include "amiga_std_light/iostream.hpp"
#include <stdexcept>

namespace Components
{
    CPUTab::CPUTab()
      : mCPUInfos(AOS::Processor::Resource::instance().GetAllCPUs())
      , mCPUInfoGroup(MUI::GroupBuilder().vertical().tagPageMode().object())
      , mCPUOrCoreCycle(MCC::ActionCycleBuilder()
                            .tagEntries([&] {
                                std::vector<std::string> entries;
                                for (size_t i = 0; i < mCPUInfos.size(); i++)
                                    entries.push_back("CPU #" + std::to_string(i + 1));
                                if (!entries.empty())
                                    return entries;
                                throw std::runtime_error("No CPUs found!");
                            }())
                            .tagWeight(0)
                            .object(*this))
      , mCPUCountText(
            MUI::TextBuilder().tagShortHelp("Number of CPUs").tagContents("of " + std::to_string(mCPUInfos.size())).tagWeight(0).object())
      , mComponent(MUI::GroupBuilder()
                       .vertical()
                       .tagChild(MUI::MakeObject::HVSpace())
                       .tagChild(mCPUInfoGroup)
                       .tagChild(MUI::GroupBuilder()
                                     .horizontal()
                                     .tagFrame(MUI::Frame::Group)
                                     .tagChild(LabelText(MUIX_R "CPU"))
                                     .tagChild(mCPUOrCoreCycle)
                                     .tagChild(mCPUCountText)
                                     .tagChild(MUI::MakeObject::HVSpace())
                                     .object())
                       .tagChild(MUI::MakeObject::HVSpace())
                       .object())
    {
        for (const auto &cpuInfo : mCPUInfos)
            mCPUInfoGroup.AddTail(CPUInfo(cpuInfo));
        mCPUInfoGroup.setActivePage(MUI::Group_ActivePage::First);
    }

    unsigned long CPUTab::OnCycle()
    {
        auto selection = mCPUOrCoreCycle.getActive();
        mCPUInfoGroup.setActivePage(selection);
        return 0;
    }
}
