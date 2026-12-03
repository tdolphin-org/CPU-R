//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#pragma once

#include "Components/Base.hpp"
#include "Components/Core/Root.hpp"
#include "Components/Tabs/TabsContainer.hpp"

#include "MUI/Group.hpp"
#include "MUI/List.hpp"
#include "MUI/Text.hpp"

namespace Components
{
    class OSTab : public Root<MUI::Group>, public Base
    {
        MUI::Text mFullOSNameText;
        MUI::Text mBuildDateText;
        MUI::Text mVariantText;
        MUI::Text mArchitectureText;
        MUI::Text mAbiVersionText;
        MUI::Text mKickstartVersionText;
        MUI::Text mKickstartRevisionText;

        MUI::List mLoadedLibrariesList;
        MUI::List mLoadedDevicesList;
        MUI::List mLoadedDatatypesList;
        MUI::List mLoadedMUIList;
        MUI::List mLoadedResourcesList;
        MUI::List mLoadedOtherList;
        TabsContainer mExecNodesTabs;

        MUI::Group mComponent;

      public:
        OSTab();

      protected:
        MUI::Group &muiRoot() const override
        {
            return const_cast<MUI::Group &>(mComponent);
        }
    };
}