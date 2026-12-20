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

#include <functional>
#include <iosfwd>
#include <memory>

#include <glm/glm.hpp>
#include <rsig/rsig.h>

#include "sdl_fwd.h"
#include "SdlSentry.h"
#include "Display.h"

namespace pkzo
{
    class GlContext;

    class PKZO_API Window
    {
    public:
        static constexpr auto CENTER_POSITION    = glm::ivec2(std::numeric_limits<int>::min());
        static constexpr auto UNDEFINED_POSITION = glm::ivec2(std::numeric_limits<int>::min() + 1);

        enum class State
        {
            WINDOW,
            FULLSCREEN,
            MINIMIZED,
            MAXIMIZED
        };

        enum class Api
        {
            OPENGL
        };

        struct Specs
        {
            std::string title      = "Pkzo";
            glm::uvec2  size       = glm::uvec2(800u, 600u);
            glm::ivec2  position   = UNDEFINED_POSITION;
            State       state      = State::WINDOW;
            bool        resizable  = true;
            bool        borderless = false;
            bool        visible    = true;
            Api         api        = Api::OPENGL;
        };

        Window(Specs specs);

        ~Window();

        std::string get_title() const;
        void set_title(const std::string& value);

        glm::uvec2 get_size() const;
        void set_size(glm::uvec2 value);

        glm::uvec2 get_resolution() const;
        Display get_display() const;
        float get_display_scale() const;
        float get_pixel_density() const;

        glm::ivec2 get_position() const;
        void set_position(glm::ivec2 value);

        State get_state() const;
        void set_state(State value);

        bool is_resizable() const;
        void set_resizable(bool value);

        bool is_borderless() const;
        void set_borderless(bool value);

        bool is_visible() const;
        void set_visible(bool value);

        bool has_focus() const;
        void raise();

        void sync();

        GlContext& get_gl_context();
        const GlContext& get_gl_context() const;
        rsig::connection on_draw(const std::function<void ()>& cb);
        void draw();

    private:
        SdlSentry                  sdl_sentry = SdlSentry{SdlSentry::Subsystem::VIDEO | SdlSentry::Subsystem::EVENTS};
        SDL_Window*                window     = nullptr;
        std::unique_ptr<GlContext> gl_context;

        rsig::signal<>             draw_signal;

        Window(const Window&) = delete;
        Window& operator = (const Window&) = delete;
    };

    PKZO_API std::ostream& operator << (std::ostream& stream, Window::State value);
    PKZO_API std::istream& operator >> (std::istream& stream, Window::State& value);

    PKZO_API std::ostream& operator << (std::ostream& stream, Window::Api value);
    PKZO_API std::istream& operator >> (std::istream& stream, Window::Api& value);
}
