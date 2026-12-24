#pragma once

#ifdef KUBIK_PLATFORM_LL_EXPORTS
    #define KUBIK_PLATFORM_LL __declspec(dllexport)
#else
    #define KUBIK_PLATFORM_LL __declspec(dllimport)
#endif