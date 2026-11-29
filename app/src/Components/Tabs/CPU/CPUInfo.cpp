//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "CPUInfo.hpp"

#include <numeric>

namespace Components
{
    CPUInfo::CPUInfo(const AOS::Processor::CPUInfo &cpuInfo)
      : mModelText(ValueText("Model of CPU", cpuInfo.modelString))
      , mFamilyText(ValueText("Family", AOS::Processor::to_string(cpuInfo.family)))
      , mArchitectureText(ValueText("Architecture", AOS::Processor::to_string(cpuInfo.architecture)))
      , mEndiannessText(ValueText("Endianness", AOS::Processor::to_string(cpuInfo.endianness)))
      , mVendorIdText(ValueText("Vendor ID", std::to_string(cpuInfo.vendorId)))
      , mFeaturesFloattext(MUI::FloattextBuilder().tagFrame(MUI::Frame::ReadList).tagText("--").object())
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
                .object())
    {

        mFeaturesFloattext.setText([&]() -> std::string {
            std::string result = "";
            for (size_t i = 0; i < cpuInfo.features.size(); ++i)
            {
                if (cpuInfo.features.test(i))
                    result += AOS::Processor::to_string(static_cast<AOS::Processor::CPUFeature>(i)) + (result.empty() ? "" : ", ");
            }
            return result;
        }());
    }

}
