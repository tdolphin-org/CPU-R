//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#pragma once

#include "Components/Base.hpp"
#include "Components/Core/Root.hpp"

#include "MUI/Group.hpp"

namespace Components
{
    class GraphicsBoards : public Root<MUI::Group>, public Base
    {
        MUI::Group mMountedMonitors;
        MUI::Group mComponent;

      public:
        GraphicsBoards();
        ~GraphicsBoards();

      protected:
        MUI::Group &muiRoot() const override
        {
            return const_cast<MUI::Group &>(mComponent);
        }
    };
}
