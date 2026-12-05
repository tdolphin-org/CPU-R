//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "AppContext.hpp"

#include "App.hpp"

#ifdef TRACE
#include "amiga_std_light/iostream.hpp"
#endif

AppContextCore::AppContextCore()
{
#ifdef TRACE
    std::cout << __PRETTY_FUNCTION__ << std::endl;
#endif
}

AppContextCore::~AppContextCore()
{
#ifdef TRACE
    std::cout << __PRETTY_FUNCTION__ << std::endl;
#endif
}

ArosBaseScope &AppContextCore::getArosBase() const
{
    return App::instance().arosBaseScope;
}

OpenURLBaseScope &AppContextCore::getOpenURLBase() const
{
    return App::instance().openUrlBaseScope;
}

IntuitionBaseScope &AppContextCore::getIntuitionBase() const
{
    return App::instance().intuitionBaseScope;
}

OopBaseScope &AppContextCore::getOopBase() const
{
    return App::instance().oopBaseScope;
}

GraphicsBaseScope &AppContextCore::getGraphicsBase() const
{
    return App::instance().graphicsBaseScope;
}
