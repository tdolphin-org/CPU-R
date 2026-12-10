//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#pragma once

#include <cstring>

// expansion reference structure for MUI list
struct BoardRef
{
    char vendor[64 + 9]; // prefix: "[0xffff] ".size()
    char device[64 + 7]; // prefix: "[0xff] ".size()
    char deviceClass[64];
    char additionalInfo[64];

    BoardRef()
    {
        vendor[0] = 0;
        device[0] = 0;
        deviceClass[0] = 0;
        additionalInfo[0] = 0;
    }

    BoardRef(const std::string &vendor, const std::string &device, const std::string &deviceClass,
                 const std::string &additionalInfo)
    {
        strncpy(this->vendor, vendor.c_str(), sizeof(this->vendor));
        strncpy(this->device, device.c_str(), sizeof(this->device));
        strncpy(this->deviceClass, deviceClass.c_str(), sizeof(this->deviceClass));
        strncpy(this->additionalInfo, additionalInfo.c_str(), sizeof(this->additionalInfo));
    }
};
