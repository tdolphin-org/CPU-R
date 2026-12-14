//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#pragma once

#include "DataInfo/HiddSpec.hpp"

#include <string>

struct BoardInfo
{
    std::string vendor;
    std::string device;
    std::string className;
    
    HiddSpec hiddSpec;
};
