//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#pragma once

struct HiddSpec
{
    unsigned long vendorID;
    unsigned long deviceID;
    unsigned long classCode;
    unsigned long subClassCode;
    unsigned long subsystemVendorID;
    unsigned long subsystemID;
    unsigned long romBase;
    unsigned long romSize;
    unsigned long romBar;
};
