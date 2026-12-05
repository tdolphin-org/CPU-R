//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#pragma once

#include "AOS/Aros/ArosBaseScope.hpp"
#include "AOS/Graphics/GraphicsBaseScope.hpp"
#include "AOS/Intuition/IntuitionBaseScope.hpp"
#include "AOS/Oop/OopBaseScope.hpp"
#include "AOS/OpenURL/OpenURLBaseScope.hpp"
#include "Core/Singleton.hpp"

class AppContextCore
{
    friend class td::Singleton<AppContextCore>;

    AppContextCore();
    ~AppContextCore();

  public:
    ArosBaseScope &getArosBase() const;
    OpenURLBaseScope &getOpenURLBase() const;
    IntuitionBaseScope &getIntuitionBase() const;
    GraphicsBaseScope &getGraphicsBase() const;
    OopBaseScope &getOopBase() const;
};

/// @brief main AppContext (singleton) object
typedef class td::Singleton<AppContextCore> AppContext;
