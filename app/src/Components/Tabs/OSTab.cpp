//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "OSTab.hpp"

#include "AOS/Aros/Library.hpp"
#include "AOS/Dos/Library.hpp"
#include "AOS/Exec/Library.hpp"
#include "Core/StringUtils.hpp"
#include "MUI/Core/MakeObject.hpp"
#include "MUI/Listview.hpp"

#include "amiga_std_light/iostream.hpp"
#include <aros/inquire.h>
#include <proto/aros.h>

namespace Components
{
    OSTab::OSTab()
      : mFullOSNameText(ValueText("Full name of Operating System and version, copyrights etc", "--", true))
      , mBuildDateText(ValueText("Build date"))
      , mVariantText(ValueText("Variant (env variable VARIANT)"))
      , mArchitectureText(ValueText("Architecture (env variable ARCHITECTURE)", "--"))
      , mAbiVersionText(ValueText("ABI Version"))
      , mKickstartVersionText(ValueText("Kickstart Version"))
      , mKickstartRevisionText(ValueText("Kickstart Revision"))
      , mLoadedLibrariesList(MUI::ListBuilder()
                                 .tagFrame(MUI::Frame::ReadList)
                                 .tagConstructHookString()
                                 .tagDestructHookString()
                                 .tagFormat("BAR,")
                                 .tagTitle(false)
                                 .object())
      , mLoadedDevicesList(
            MUI::ListBuilder().tagFrame(MUI::Frame::ReadList).tagConstructHookString().tagDestructHookString().tagFormat("BAR,").object())
      , mLoadedDatatypesList(MUI::ListBuilder()
                                 .tagFrame(MUI::Frame::ReadList)
                                 .tagConstructHookString()
                                 .tagDestructHookString()
                                 .tagFormat("BAR,")
                                 .tagTitle(false)
                                 .object())
      , mLoadedMUIList(MUI::ListBuilder()
                           .tagFrame(MUI::Frame::ReadList)
                           .tagConstructHookString()
                           .tagDestructHookString()
                           .tagFormat("BAR,")
                           .tagTitle(false)
                           .object())
      , mLoadedResourcesList(MUI::ListBuilder().tagFrame(MUI::Frame::ReadList).tagConstructHookString().tagDestructHookString().object())
      , mLoadedOtherList(MUI::ListBuilder()
                             .tagFrame(MUI::Frame::ReadList)
                             .tagConstructHookString()
                             .tagDestructHookString()
                             .tagFormat("BAR,")
                             .tagTitle(false)
                             .object())
      , mExecNodesTabs({
            { "Libraries", mLoadedLibrariesList },
            { "Devices", mLoadedDevicesList },
            { "Datatypes", mLoadedDatatypesList },
            { "MUI", mLoadedMUIList },
            { "Resources", mLoadedResourcesList },
            { "Other", mLoadedOtherList },
        })
      , mComponent(MUI::GroupBuilder()
                       .vertical()
                       .tagChild(MUI::GroupBuilder()
                                     .tagFrame(MUI::Frame::Group)
                                     .tagFrameTitle("Operating System")
                                     .tagChild(MUI::GroupBuilder()
                                                   .horizontal()
                                                   .tagChild(LabelText(MUIX_R "Full Name:"))
                                                   .tagChild(mFullOSNameText)
                                                   .tagChild(LabelText(MUIX_R "Build Date:"))
                                                   .tagChild(mBuildDateText)
                                                   .object())
                                     .tagChild(MUI::GroupBuilder()
                                                   .horizontal()
                                                   .tagChild(LabelText(MUIX_R "Variant:"))
                                                   .tagChild(mVariantText)
                                                   .tagChild(LabelText(MUIX_R "Architecture:"))
                                                   .tagChild(mArchitectureText)
                                                   .tagChild(LabelText(MUIX_R "ABI Version:"))
                                                   .tagChild(mAbiVersionText)
                                                   .tagChild(LabelText(MUIX_R "Kickstart Version:"))
                                                   .tagChild(mKickstartVersionText)
                                                   .tagChild(LabelText(MUIX_R "Kickstart Revision:"))
                                                   .tagChild(mKickstartRevisionText)
                                                   .object())
                                     .object())
                       .tagChild(MUI::MakeObject::CLabel("Loaded Exec Nodes"))
                       .tagChild(mExecNodesTabs)
                       .object())
    {
        auto osInfo = AOS::Aros::Library::GetArosInfo();

        mFullOSNameText.setContents("AROS " + std::to_string(osInfo.version) + " Release " + std::to_string(osInfo.releaseMajor) + "."
                                    + std::to_string(osInfo.releaseMinor) + " ("
                                    + AOS::Dos::Library::libDateToStrForDays(osInfo.releaseDate) + ")");
        mBuildDateText.setContents(osInfo.buildDate.has_value() ? osInfo.buildDate.value() : "--");
        mVariantText.setContents(osInfo.variant.has_value() ? osInfo.variant.value() : "--");
        mArchitectureText.setContents(osInfo.architecture.has_value() ? osInfo.architecture.value() : "--");
        mAbiVersionText.setContents(std::to_string(osInfo.abiMajor));
        mKickstartVersionText.setContents(osInfo.kickstartVersion.has_value() ? std::to_string(osInfo.kickstartVersion.value()) : "--");
        mKickstartRevisionText.setContents(osInfo.kickstartRevision.has_value() ? std::to_string(osInfo.kickstartRevision.value()) : "--");

        auto isLibrary = [](const AOS::Exec::NodeInfo &node) -> bool { return StringUtils::hasSuffix(node.name, ".library"); };
        auto isDatatype = [](const AOS::Exec::NodeInfo &node) -> bool {
            return StringUtils::hasSuffix(node.name, { ".datatype", ".decoder", ".encoder" });
        };
        auto isMUI = [](const AOS::Exec::NodeInfo &node) -> bool { return StringUtils::hasSuffix(node.name, { ".mui", ".mcc" }); };

        mLoadedLibrariesList.setQuiet(true);
        mLoadedDatatypesList.setQuiet(true);
        mLoadedMUIList.setQuiet(true);
        mLoadedOtherList.setQuiet(true);

        auto allLibraries = AOS::Exec::Library::GetAllLibraryNodeNames();
        for (const auto &entry : allLibraries)
        {
            std::string version = entry.version.has_value() ? entry.version.value() : "??";
            const char *arr[] = { entry.name.c_str(), version.c_str(), nullptr };
            if (isLibrary(entry))
                mLoadedLibrariesList.InsertSingleSorted(arr);
            else if (isDatatype(entry))
                mLoadedDatatypesList.InsertSingleSorted(arr);
            else if (isMUI(entry))
                mLoadedMUIList.InsertSingleSorted(arr);
            else
                mLoadedOtherList.InsertSingleSorted(arr);
        }

        mLoadedLibrariesList.setQuiet(false);
        mLoadedDatatypesList.setQuiet(false);
        mLoadedMUIList.setQuiet(false);
        mLoadedOtherList.setQuiet(false);

        mLoadedDevicesList.setQuiet(true);
        auto allDevices = AOS::Exec::Library::GetAllDeviceNodeNames();
        for (const auto &entry : allDevices)
        {
            std::string version = entry.version.has_value() ? entry.version.value() : "??";
            const char *arr[] = { entry.name.c_str(), version.c_str(), nullptr };
            mLoadedDevicesList.InsertSingleSorted(arr);
        }
        mLoadedDevicesList.setQuiet(false);

        auto allResources = AOS::Exec::Library::GetAllResourceNodeNames();
        mLoadedResourcesList.InsertSorted([&]() -> std::vector<std::string> {
            std::vector<std::string> result;
            for (const auto &entry : allResources)
                result.push_back(entry.name);
            return result;
        }());
    }
}
