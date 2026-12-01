//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "GraphicsTab.hpp"

#include "AOS/Cybergraphics/CybergraphicsBaseScope.hpp"

namespace Components
{
    GraphicsTab::GraphicsTab()
      : mGfxSystemText(ValueText("Graphic OS", "Unknown"))
      , mGraphicsBoards()
      , mComponent(MUI::GroupBuilder()
                       .vertical()
                       .tagChild(MUI::GroupBuilder()
                                     .tagFrame(MUI::Frame::Group)
                                     .tagFrameTitle("Graphic System")
                                     .tagColumns(2)
                                     .tagChild(LabelText(MUIX_R "Name:"))
                                     .tagChild(mGfxSystemText)
                                     .object())
                       .tagChild(mGraphicsBoards)
                       .object())
    {
        CybergraphicsBaseScope cybergraphicsBaseScope(true);

        if (cybergraphicsBaseScope.isOpen())
            mGfxSystemText.setContents("Cybergraphics");
    }

    GraphicsTab::~GraphicsTab() { }
}
