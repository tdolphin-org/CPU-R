//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "CPUInfo.hpp"

#include "MUI/Core/MakeObject.hpp"

namespace Components
{
    CPUInfo::CPUInfo(const AOS::Processor::CPUInfo &cpuInfo)
      : mModelText(ValueText("Model of CPU", cpuInfo.modelString))
      , mFamilyText(ValueText("Family", AOS::Processor::to_string(cpuInfo.family)))
      , mArchitectureText(ValueText("Architecture", AOS::Processor::to_string(cpuInfo.architecture)))
      , mEndiannessText(ValueText("Endianness", AOS::Processor::to_string(cpuInfo.endianness)))
      , mVendorIdText(ValueText("Vendor ID", std::to_string(cpuInfo.vendorId)))
      , mFeaturesFloattext(MUI::FloattextBuilder().tagFrame(MUI::Frame::ReadList).tagText("--").object())
      , mCPUL1InstructionCacheText(
            ValueText("Level 1 Instructions Cache size",
                      cpuInfo.l1InstructionCacheSize > 0 ? ToString::FromBytesValue(cpuInfo.l1InstructionCacheSize) : "--", false, -1))
      , mCPUL1DataCacheText(ValueText("Level 1 Data Cache size",
                                      cpuInfo.l1DataCacheSize > 0 ? ToString::FromBytesValue(cpuInfo.l1DataCacheSize) : "--", false, -1))
      , mCPUL1CacheText(
            ValueText("Level 1 Cache size", cpuInfo.l1CacheSize > 0 ? ToString::FromBytesValue(cpuInfo.l1CacheSize) : "--", false, -1))
      , mCPUL2CacheText(
            ValueText("Level 2 Cache size", cpuInfo.l2CacheSize > 0 ? ToString::FromBytesValue(cpuInfo.l2CacheSize) : "--", false, -1))
      , mCPUL3CacheText(
            ValueText("Level 3 Cache size", cpuInfo.l3CacheSize > 0 ? ToString::FromBytesValue(cpuInfo.l3CacheSize) : "--", false, -1))
      , mComponent(
            MUI::GroupBuilder()
                .vertical()
                .tagChild(
                    MUI::GroupBuilder()
                        .tagFrame(MUI::Frame::Group)
                        .tagBackground(MUI::ImageOrBackground::WindowBack)
                        .tagFrameTitle("Processor")
                        .tagChild(
                            MUI::GroupBuilder()
                                .vertical()
                                .tagChild(
                                    MUI::GroupBuilder().tagColumns(2).tagChild(LabelText(MUIX_R "Model:")).tagChild(mModelText).object())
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
                .tagChild(MUI::GroupBuilder()
                              .tagFrame(MUI::Frame::Group)
                              .tagBackground(MUI::ImageOrBackground::WindowBack)
                              .tagFrameTitle("Additional/Integrated Units")
                              .tagChild(mFeaturesFloattext)
                              .object())
                .tagChild(MUI::GroupBuilder()
                              .horizontal()
                              .tagFrame(MUI::Frame::Group)
                              .tagBackground(MUI::ImageOrBackground::WindowBack)
                              .tagFrameTitle("Cache")
                              .tagChild(MUI::GroupBuilder()
                                            .horizontal()
                                            .tagColumns(2)
                                            .tagChild(LabelText(MUIX_R "Level 1 Instructions Cache:"))
                                            .tagChild(mCPUL1InstructionCacheText)
                                            .tagChild(LabelText(MUIX_R "Level 1 Data Cache:"))
                                            .tagChild(mCPUL1DataCacheText)
                                            .object())
                              .tagChild(MUI::MakeObject::VBar(10))
                              .tagChild(MUI::GroupBuilder()
                                            .horizontal()
                                            .tagColumns(2)
                                            .tagChild(LabelText(MUIX_R "Level 1 Cache:"))
                                            .tagChild(mCPUL1CacheText)
                                            .tagChild(LabelText(MUIX_R "Level 2 Cache:"))
                                            .tagChild(mCPUL2CacheText)
                                            .tagChild(LabelText(MUIX_R "Level 3 Cache:"))
                                            .tagChild(mCPUL3CacheText)
                                            .object())
                              .object())
                .object())
    {

        mFeaturesFloattext.setText([&]() -> std::string {
            std::string result = "";
            for (size_t i = 0; i < cpuInfo.features.size(); ++i)
            {
                if (cpuInfo.features.test(i))
                    result += (result.empty() ? "" : ", ") + AOS::Processor::to_string(static_cast<AOS::Processor::CPUFeature>(i));
            }
            return result;
        }());
    }

}
