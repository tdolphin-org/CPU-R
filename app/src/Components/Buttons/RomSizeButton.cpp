//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "RomSizeButton.hpp"

#include "AOS/ASL/FileRequester.hpp"
#include "AOS/Dos/FileHandleScope.hpp"
#include "AOS/Exec/Library.hpp"
#include "Backend/PciRomProbe.hpp"

namespace Components
{
    RomSizeButton::RomSizeButton(const unsigned char *romAddress, const unsigned long romSize)
      : BasicImageButton(MUI::ImageOrBackground::PopFile, "Save ROM to file")
      , mRomAddress(const_cast<unsigned char *>(romAddress))
      , mRomSize(romSize)
    {
    }

    void RomSizeButton::SetRomData(const unsigned char *romAddress, const unsigned long romSize)
    {
        mRomAddress = const_cast<unsigned char *>(romAddress);
        mRomSize = romSize;

        if (verifyRomData())
            this->Enable();
        else
            this->Disable();
    }

    unsigned long RomSizeButton::OnClick()
    {
        if (!verifyRomData())
            return 0;

        AOS::ASL::FileRequesterScope fileRequester(AOS::ASL::FileRequesterTagsBuilder().tagInitialFile("romfile.bin").tagDoSaveMode(true));

        if (!fileRequester.request())
            return 0;

        const auto probe = Backend::ProbePciRom(reinterpret_cast<unsigned long>(mRomAddress), mRomSize);
        if (!probe.found)
        {
            MuiWarning("ROM device not found!");
            return 0;
        }

        if (probe.image.empty())
        {
            MuiWarning("ROM signature 0x55AA not found!");
            return 0;
        }

        const auto fullPath = fileRequester.FullPath();
        if (fullPath.has_value())
            saveBufferToFile(fullPath.value(), probe.image.data(), probe.image.size());

        return 0;
    }

    bool RomSizeButton::verifyRomData() const
    {
        // TODO: verify that the ROM data is valid (e.g., check for a valid header, checksum, etc.)
        return (mRomAddress != nullptr) && (mRomSize > 0); // for now, just check that the address is not null and size is greater than 0
    }

    void RomSizeButton::saveBufferToFile(const std::string &filename, const void *data, size_t len)
    {
        AOS::Dos::FileHandleScope file(filename, AOS::Dos::OpenMode::NewFile, false);

        auto bytesWritten = file.Write((void *)data, len);
        if (bytesWritten && bytesWritten != (LONG)len)
            MuiWarning("Write failed!");
        else
            MuiInfo("ROM saved to file: " + filename, "_Ok");
    }
}
