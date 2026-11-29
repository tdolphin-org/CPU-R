//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "CPUInfo.hpp"

namespace Components
{
    CPUInfo::CPUInfo(const AOS::Processor::CPUInfo &cpuInfo)
      : mModelText(ValueText("Model of CPU", cpuInfo.modelString))
      , mFamilyText(ValueText("Family", AOS::Processor::to_string(cpuInfo.family)))
      , mArchitectureText(ValueText("Architecture", AOS::Processor::to_string(cpuInfo.architecture)))
      , mEndiannessText(ValueText("Endianness", AOS::Processor::to_string(cpuInfo.endianness)))
      , mVendorIdText(ValueText("Vendor ID", std::to_string(cpuInfo.vendorId)))
      , mComponent(MUI::GroupBuilder()
                       .vertical()
                       .tagChild(MUI::GroupBuilder()
                                     .tagFrame(MUI::Frame::Group)
                                     .tagBackground(MUI::ImageOrBackground::WindowBack)
                                     .tagFrameTitle("Processor")
                                     .tagChild(MUI::GroupBuilder()
                                                   .vertical()
                                                   .tagChild(MUI::GroupBuilder()
                                                                 .tagColumns(2)
                                                                 .tagChild(LabelText(MUIX_R "Model:"))
                                                                 .tagChild(mModelText)
                                                                 .object())
                                                   .tagChild(MUI::GroupBuilder()
                                                                 .tagChild(MUI::GroupBuilder()
                                                                               .tagColumns(8)
                                                                               .tagChild(LabelText(MUIX_R "Vendor:"))
                                                                               .tagChild(mVendorIdText)
                                                                               .tagChild(LabelText(MUIX_R "Family:"))
                                                                               .tagChild(mFamilyText)
                                                                               .tagChild(LabelText(MUIX_R "Architecture:"))
                                                                               .tagChild(mArchitectureText)
                                                                               .tagChild(LabelText(MUIX_R "Endianness:"))
                                                                               .tagChild(mEndiannessText)
                                                                               .object())

                                                                 .object())
                                                   .object())
                                     .object())
                       .object())
    {
    }

}
