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

#include "SdlSentry.h"

#include <SDL3/SDL.h>

#include <stdexcept>
#include <utility>

namespace pkzo
{
    auto to_sdl(SdlSubsystem subsystem)
    {
        auto flags = SDL_InitFlags{0};

        if ((subsystem & SdlSubsystem::AUDIO)    == SdlSubsystem::AUDIO)    flags |= SDL_INIT_AUDIO;
        if ((subsystem & SdlSubsystem::VIDEO)    == SdlSubsystem::VIDEO)    flags |= SDL_INIT_VIDEO;
        if ((subsystem & SdlSubsystem::JOYSTICK) == SdlSubsystem::JOYSTICK) flags |= SDL_INIT_JOYSTICK;
        if ((subsystem & SdlSubsystem::HAPTIC)   == SdlSubsystem::HAPTIC)   flags |= SDL_INIT_HAPTIC;
        if ((subsystem & SdlSubsystem::GAMEPAD)  == SdlSubsystem::GAMEPAD)  flags |= SDL_INIT_GAMEPAD;
        if ((subsystem & SdlSubsystem::EVENTS)   == SdlSubsystem::EVENTS)   flags |= SDL_INIT_EVENTS;
        if ((subsystem & SdlSubsystem::SENSOR)   == SdlSubsystem::SENSOR)   flags |= SDL_INIT_SENSOR;
        if ((subsystem & SdlSubsystem::CAMERA)   == SdlSubsystem::CAMERA)   flags |= SDL_INIT_CAMERA;

        return flags;
    }

    SdlSentry::SdlSentry(SdlSubsystem s)
    : subsystem(s)
    {
        auto result = SDL_InitSubSystem(to_sdl(subsystem));
        if (result == false)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    SdlSentry::~SdlSentry()
    {
        SDL_QuitSubSystem(to_sdl(subsystem));
    }
}
