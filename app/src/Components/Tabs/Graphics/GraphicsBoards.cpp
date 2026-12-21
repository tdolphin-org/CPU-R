//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "GraphicsBoards.hpp"

#ifdef TRACE
#include "amiga_std_light/iostream.hpp"
#endif

#include "AOS/Intuition/Library.hpp"
#include "MUI/Core/MakeObject.hpp"

namespace Components
{
    GraphicsBoards::GraphicsBoards()
      : mMountedMonitors(MUI::GroupBuilder()
                             .tagFrame(MUI::Frame::Group)
                             .tagBackground(MUI::ImageOrBackground::WindowBack)
                             .tagFrameTitle("Mounted Devs Monitor(s)")
                             .object())
      , mComponent(MUI::GroupBuilder().vertical().tagChild(mMountedMonitors).object())
    {
        auto monitors = AOS::Intuition::Library::libGetMonitorList(true);
        if (monitors.empty())
            mMountedMonitors.AddMember(MUI::MakeObject::HCenter(MUI::MakeObject::FreeLabel("none")));
        else
        {
            mMountedMonitors.setColumns(6);
            for (const auto &monitor : monitors)
            {
                mMountedMonitors.AddMember(MUI::GroupBuilder()
                                               .horizontal()
                                               .tagChild(LabelText("Name:"))
                                               .tagChild(ValueText("monitor name", monitor.name))
                                               .tagChild(LabelText("Driver:"))
                                               .tagChild(ValueText("driver name", monitor.driverName))
                                               .tagChild(LabelText("Manufacturer:"))
                                               .tagChild(ValueText("manufacturer name", monitor.manufacturerName ? monitor.manufacturerName.value() : "--"))
                                               .object());
            }
        }
    }

    GraphicsBoards::~GraphicsBoards() { }
}
