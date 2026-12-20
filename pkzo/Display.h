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

#include <cstdint>
#include <string>
#include <vector>

#include <glm/glm.hpp>

namespace pkzo
{
    class Window;

    // A non-owning display handle. Keep the video subsystem initialized (using
    // a Window or SdlSentry) while querying displays, and query on the main thread.
    // Handles become invalid when their display is disconnected or video quits.
    class PKZO_API Display
    {
    public:
        struct Bounds
        {
            glm::ivec2 position;
            glm::uvec2 size;
        };

        static std::vector<Display> get_displays();
        static Display get_primary();

        std::string get_name() const;
        Bounds get_bounds() const;
        Bounds get_usable_bounds() const;
        float get_content_scale() const;

        bool operator == (const Display&) const = default;

    private:
        friend class Window;

        explicit Display(std::uint32_t id);

        std::uint32_t id;
    };
}
