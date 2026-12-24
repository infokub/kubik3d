#pragma once

#include "platform/export.h"

namespace Kubik::LowLevel::Platform
{
    class KUBIK_PLATFORM_LL Window
    {
    public:
        virtual ~Window() = default;

        virtual bool init(int width, int height, const char* title) = 0;
        virtual void pollEvents() = 0;

        virtual bool isOpen() const = 0;
        virtual void* getNativeHandle() const = 0;

        virtual int width() const = 0;
        virtual int height() const = 0;
    };
}