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

#include "Display.h"

#include <SDL3/SDL.h>
#include <stdexcept>

#include "stdng.h"

namespace pkzo
{
    Display::Display(std::uint32_t value)
    : id(value)
    {
        if (id == 0)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    std::vector<Display> Display::get_displays()
    {
        auto count = 0;
        auto displays = SDL_GetDisplays(&count);
        if (displays == nullptr)
        {
            throw std::runtime_error(SDL_GetError());
        }
        auto cleanup = stdng::scope_exit([&] {
            SDL_free(displays);
        });

        auto result = std::vector<Display>{};
        result.reserve(count);
        for (auto i = 0; i < count; ++i)
        {
            result.push_back(Display(displays[i]));
        }
        return result;
    }

    Display Display::get_primary()
    {
        return Display(SDL_GetPrimaryDisplay());
    }

    std::string Display::get_name() const
    {
        auto name = SDL_GetDisplayName(id);
        if (name == nullptr)
        {
            throw std::runtime_error(SDL_GetError());
        }
        return name;
    }

    Display::Bounds Display::get_bounds() const
    {
        auto bounds = SDL_Rect{};
        if (!SDL_GetDisplayBounds(id, &bounds))
        {
            throw std::runtime_error(SDL_GetError());
        }
        return {{bounds.x, bounds.y}, {bounds.w, bounds.h}};
    }

    Display::Bounds Display::get_usable_bounds() const
    {
        auto bounds = SDL_Rect{};
        if (!SDL_GetDisplayUsableBounds(id, &bounds))
        {
            throw std::runtime_error(SDL_GetError());
        }
        return {{bounds.x, bounds.y}, {bounds.w, bounds.h}};
    }

    float Display::get_content_scale() const
    {
        auto scale = SDL_GetDisplayContentScale(id);
        if (scale == 0.0f)
        {
            throw std::runtime_error(SDL_GetError());
        }
        return scale;
    }
}
