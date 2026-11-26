//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "MemoryTab.hpp"

#include "AOS/Exec/Library.hpp"
#include "Core/ToString.hpp"
#include "MUI/Core/MakeObject.hpp"

namespace Components
{
    MemoryTab::MemoryTab()
      : mPlainChipRAMSizeText(ValueText("Plain Chip RAM"))
      , mPlainFastRAMSizeText(ValueText("Plain Fast RAM"))
      , mTotalSystemMemoryText(ValueText("Total System Memory"))
      , mComponent(MUI::GroupBuilder()
                       .vertical()
                       .tagChild(MUI::MakeObject::HVSpace())
                       .tagChild(MUI::GroupBuilder()
                                     .tagFrame(MUI::Frame::Group)
                                     .tagFrameTitle("System Memory")
                                     .tagColumns(6)
                                     .tagChild(LabelText(MUIX_R "Chip RAM: "))
                                     .tagChild(mPlainChipRAMSizeText)
                                     .tagChild(LabelText(MUIX_R "Fast RAM: "))
                                     .tagChild(mPlainFastRAMSizeText)
                                     .tagChild(LabelText(MUIX_R "Total:"))
                                     .tagChild(mTotalSystemMemoryText)
                                     .object())
                       .tagChild(MUI::MakeObject::HVSpace())
                       .object())
    {

        mPlainChipRAMSizeText.setContents(ToString::FromBytesValue(
            AOS::Exec::Library::libAvailMem(AOS::Exec::MEMF_Type::CHIP, AOS::Exec::MEMF_Avail::TOTAL), MemorySizeUnit::MegaBytes));
        mPlainFastRAMSizeText.setContents(ToString::FromBytesValue(
            AOS::Exec::Library::libAvailMem(AOS::Exec::MEMF_Type::FAST, AOS::Exec::MEMF_Avail::TOTAL), MemorySizeUnit::MegaBytes));
        mTotalSystemMemoryText.setContents(ToString::FromBytesValue(
            AOS::Exec::Library::libAvailMem(AOS::Exec::MEMF_Type::ANY, AOS::Exec::MEMF_Avail::TOTAL), MemorySizeUnit::MegaBytes));
    }
}
