//
//  CPU-R
//
//  (c) 2026 TDolphin
//

#include "Main.hpp"

#include "App.hpp"

#include "AOS/Dos/Library.hpp"

#include "amiga_std_light/iostream.hpp"
#include <proto/dos.h>
#include <proto/exec.h>
#include <stdexcept>
#include <workbench/startup.h>

using namespace std;

std::string ProgName;

int main(int argc, char **argv)
{
#ifdef TRACE
    std::cout << __PRETTY_FUNCTION__ << std::endl;
#endif

    char *path;
    if (argc == 0)
        path = (char *)((struct WBStartup *)argv)->sm_ArgList[0].wa_Name;
    else
        path = argv[0];

    try
    {
        ProgName = AOS::Dos::Library::libFilePart(path);
        App::instance().Run();
    }
    catch (const runtime_error &e)
    {
        cerr << "Runtime exception: " << e.what() << endl;
        return -1;
    }
    catch (const exception &e)
    {
        cerr << "Exception: " << e.what() << endl;
        return RETURN_FAIL;
    }
    catch (...)
    {
        cerr << "Unknown exception (...)" << endl;
        return RETURN_FAIL;
    }

    return RETURN_OK;
}
