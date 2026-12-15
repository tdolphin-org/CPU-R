//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "BoardAttributesWindow.hpp"

#include "Components/IDs.hpp"
#include "Core/ToString.hpp"
#include "MUI/Core/MakeObject.hpp"
#include "MUI/Notifier/Notifier.hpp"
#include "Version.hpp"

namespace Components
{
    BoardAttributesWindow::BoardAttributesWindow()
      : mVendor(ValueText("Vendor name", "--", true))
      , mDevice(ValueText("Device name", "--", true))
      , mClass(ValueText("Class name", "--", true))
      , mRomAddress(ValueText("ROM address of the board"))
      , mRomSize(ValueText("ROM size of the board"))
      , mHeaderGroup(MUI::GroupBuilder()
                         .horizontal()
                         .tagColumns(2)
                         .tagChild(LabelText(MUIX_R "Vendor:"))
                         .tagChild(mVendor)
                         .tagChild(LabelText(MUIX_R "Device:"))
                         .tagChild(mDevice)
                         .tagChild(LabelText(MUIX_R "Class:"))
                         .tagChild(mClass)
                         .tagChild(LabelText(MUIX_R "ROM Address:"))
                         .tagChild(mRomAddress)
                         .tagChild(LabelText(MUIX_R "ROM Size:"))
                         .tagChild(mRomSize)
                         .object())
      , mComponent(MUI::WindowBuilder()
                       .tagTitle("Board Attributes")
                       .tagScreenTitle(SCREEN_TITLE)
                       .tagID(WindowID::BoardAttributesWindow)
                       .tagWidth(400)
                       .tagHeight(500)
                       .tagAltWidth(600)
                       .tagAltHeight(600)
                       .tagRootObject(MUI::GroupBuilder()
                                          .vertical()
                                          .tagChild(MUI::MakeObject::HVSpace())
                                          .tagChild(mHeaderGroup)
                                          .tagChild(MUI::MakeObject::HVSpace())
                                          .object())
                       .object())
    {
        // window "X" button => close window
        MUI::Notifier::from(mComponent).onCloseRequest(true).notifySelf().setOpen(false);
    }

    void BoardAttributesWindow::Open(const BoardInfo &boardInfo)
    {
        mVendor.setContents(boardInfo.vendor);
        mDevice.setContents(boardInfo.device);
        mClass.setContents(boardInfo.className);

        mRomAddress.setContents(boardInfo.hiddSpec.romBase != 0 ? ToString::FromHexValue(boardInfo.hiddSpec.romBase, 8) : "N/A");
        mRomSize.setContents(boardInfo.hiddSpec.romSize != 0 ? ToString::FromBytesValue(boardInfo.hiddSpec.romSize) : "--");

        if (mComponent.isOpen())
            return;

        mComponent.Open();
    }

    void BoardAttributesWindow::Close()
    {
        mComponent.Close();
    }
}
