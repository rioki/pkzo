// pkzo
// Copyright 2010-2026 Sean Farrell
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files(the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions :
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#pragma once
#include <pkzo/config.h>

#include <magic_enum/magic_enum_bitwise.hpp>
#include "stdng.h"

struct SDL_Window;
struct SDL_GLContextState;
using SDL_GLContext = SDL_GLContextState*;
union SDL_Event;

namespace pkzo
{
    using namespace magic_enum::bitwise_operators;

    class PKZO_API SdlSentry
    {
    public:
        enum class Subsystem
        {
            AUDIO    = stdng::bit(0),
            VIDEO    = stdng::bit(1),
            JOYSTICK = stdng::bit(2),
            HAPTIC   = stdng::bit(3),
            GAMEPAD  = stdng::bit(4),
            EVENTS   = stdng::bit(5),
            SENSOR   = stdng::bit(6),
            CAMERA   = stdng::bit(7)
        };


        explicit SdlSentry(Subsystem subsystem);
        ~SdlSentry();

    private:
        Subsystem subsystem;

        SdlSentry(const SdlSentry&) = delete;
        SdlSentry& operator = (const SdlSentry&) = delete;
    };
}
