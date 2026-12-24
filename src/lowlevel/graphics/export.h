#pragma once

#ifdef KUBIK_GRAPHICS_LL_EXPORTS
    #define KUBIK_GRAPHICS_LL __declspec(dllexport)
#else
    #define KUBIK_GRAPHICS_LL __declspec(dllimport)
#endif