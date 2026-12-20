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

#include <iosfwd>

struct SDL_Window;
struct SDL_GLContextState;

namespace pkzo
{
    class Window;

    class PKZO_API GlContext
    {
    public:
        using Proc = void (*)();
        using ProcResolver = Proc (*)(const char*);

        enum class VSync
        {
            DISABLED,
            ENABLED,
            ADAPTIVE
        };

        static ProcResolver get_proc_resolver();

        explicit GlContext(SDL_Window* window);
        ~GlContext();

        void make_current();
        bool is_current() const;

        void swap_buffers();

        VSync get_vsync() const;
        void set_vsync(VSync vsync);

    private:
        SDL_Window*         window = nullptr;
        SDL_GLContextState* context = nullptr;

        GlContext(const GlContext&) = delete;
        GlContext& operator = (const GlContext&) = delete;

        friend class Window;
    };

    PKZO_API std::ostream& operator << (std::ostream& stream, GlContext::VSync value);
    PKZO_API std::istream& operator >> (std::istream& stream, GlContext::VSync& value);
}
