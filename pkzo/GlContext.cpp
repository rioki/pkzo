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

#include "GlContext.h"

#include <cassert>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <utility>

#include <SDL3/SDL.h>
#include <magic_enum/magic_enum_iostream.hpp>

namespace pkzo
{
    GlContext::ProcResolver GlContext::get_proc_resolver()
    {
        return [](const char* name) -> Proc {
            return SDL_GL_GetProcAddress(name);
        };
    }

    GlContext::GlContext(SDL_Window* window)
    : window(window)
    {
        context = SDL_GL_CreateContext(window);
        if (context == nullptr)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    GlContext::~GlContext()
    {
        SDL_GL_DestroyContext(context);
    }

    void GlContext::make_current()
    {
        auto r = SDL_GL_MakeCurrent(window, context);
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    bool GlContext::is_current() const
    {
        return SDL_GL_GetCurrentContext() == context;
    }

    void GlContext::swap_buffers()
    {
        auto r = SDL_GL_SwapWindow(window);
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    GlContext::VSync to_vsync(int interval)
    {
        if (interval < 0)
        {
            return GlContext::VSync::ADAPTIVE;
        }

        if (interval > 0)
        {
            return GlContext::VSync::ENABLED;
        }

        return GlContext::VSync::DISABLED;
    }

    GlContext::VSync GlContext::get_vsync() const
    {
        auto interval = 0;
        auto r = SDL_GL_GetSwapInterval(&interval);
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }

        return to_vsync(interval);
    }

    auto to_interval(GlContext::VSync vsync)
    {
        switch (vsync)
        {
            case GlContext::VSync::DISABLED:
                return 0;
            case GlContext::VSync::ENABLED:
                return 1;
            case GlContext::VSync::ADAPTIVE:
                return -1;
            default:
                std::unreachable();
        }
    }

    void GlContext::set_vsync(VSync vsync)
    {
        auto interval = to_interval(vsync);
        auto r = SDL_GL_SetSwapInterval(interval);
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    std::ostream& operator << (std::ostream& stream, GlContext::VSync value)
    {
        return magic_enum::ostream_operators::operator<<(stream, value);
    }

    std::istream& operator >> (std::istream& stream, GlContext::VSync& value)
    {
        return magic_enum::istream_operators::operator>>(stream, value);
    }
}
