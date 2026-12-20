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

#include "Window.h"

#include <istream>
#include <ostream>

#include <SDL3/SDL.h>
#include <magic_enum/magic_enum_iostream.hpp>
#include <rsig/rsig.h>
#include <tinyformat.h>

#include "stdng.h"
#include "GlContext.h"

namespace pkzo
{
    int to_sdl_position(int position)
    {
        if (position == Window::CENTER_POSITION.x)
        {
            return SDL_WINDOWPOS_CENTERED;
        }

        if (position == Window::UNDEFINED_POSITION.x)
        {
            return SDL_WINDOWPOS_UNDEFINED;
        }

        return position;
    }

    Window::Window(Specs specs)
    {
        auto props = SDL_CreateProperties();
        if (props == 0)
        {
            throw std::runtime_error(SDL_GetError());
        }
        auto props_cleanup = stdng::scope_exit([&] {
            SDL_DestroyProperties(props);
        });

        SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING,                specs.title.c_str());
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER,                specs.size.x);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER,               specs.size.y);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X_NUMBER,                    to_sdl_position(specs.position.x));
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_Y_NUMBER,                    to_sdl_position(specs.position.y));

        SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_RESIZABLE_BOOLEAN,          specs.resizable);
        SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_BORDERLESS_BOOLEAN,         specs.borderless);
        SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_HIDDEN_BOOLEAN,             !specs.visible);
        SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_HIGH_PIXEL_DENSITY_BOOLEAN, true);

        SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_FULLSCREEN_BOOLEAN,         specs.state == State::FULLSCREEN);
        SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_MINIMIZED_BOOLEAN,          specs.state == State::MINIMIZED);
        SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_MAXIMIZED_BOOLEAN,          specs.state == State::MAXIMIZED);

        SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_OPENGL_BOOLEAN,             specs.api == Api::OPENGL);

        window = SDL_CreateWindowWithProperties(props);
        if (window == nullptr)
        {
            throw std::runtime_error(SDL_GetError());
        }

        auto window_cleanup = stdng::scope_fail([&] {
            SDL_DestroyWindow(window);
        });

        if (specs.api == Api::OPENGL)
        {
            gl_context = std::make_unique<GlContext>(window);
        }
    }

    Window::~Window()
    {
        gl_context = nullptr;
        SDL_DestroyWindow(window);
    }

    std::string Window::get_title() const
    {
        return SDL_GetWindowTitle(window);
    }

    void Window::set_title(const std::string& title)
    {
        auto r = SDL_SetWindowTitle(window, title.c_str());
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    glm::uvec2 Window::get_size() const
    {
        auto size = glm::ivec2{};
        auto r = SDL_GetWindowSize(window, &size.x, &size.y);
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
        return glm::uvec2(size);
    }

    void Window::set_size(glm::uvec2 value)
    {
        auto r = SDL_SetWindowSize(window, value.x, value.y);
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    glm::uvec2 Window::get_resolution() const
    {
        auto size = glm::ivec2{};
        auto r = SDL_GetWindowSizeInPixels(window, &size.x, &size.y);
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
        return glm::uvec2(size);
    }

    float Window::get_display_scale() const
    {
        auto scale = SDL_GetWindowDisplayScale(window);
        if (scale < 0.0f)
        {
            throw std::runtime_error(SDL_GetError());
        }
        return scale;
    }

    float Window::get_pixel_density() const
    {
        auto density = SDL_GetWindowPixelDensity(window);
        if (density < 0.0f)
        {
            throw std::runtime_error(SDL_GetError());
        }
        return density;
    }

    Display Window::get_display() const
    {
        return Display(SDL_GetDisplayForWindow(window));
    }

    glm::ivec2 Window::get_position() const
    {
        auto position = glm::ivec2{};
        auto r = SDL_GetWindowPosition(window, &position.x, &position.y);
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
        return position;
    }

    void Window::set_position(glm::ivec2 value)
    {
        auto r = SDL_SetWindowPosition(window, to_sdl_position(value.x), to_sdl_position(value.y));
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    Window::State Window::get_state() const
    {
        auto flags = SDL_GetWindowFlags(window);

        if (flags & SDL_WINDOW_MINIMIZED)
        {
            return State::MINIMIZED;
        }

        if (flags & SDL_WINDOW_FULLSCREEN)
        {
            return State::FULLSCREEN;
        }

        if (flags & SDL_WINDOW_MAXIMIZED)
        {
            return State::MAXIMIZED;
        }

        return State::WINDOW;
    }

    void Window::set_state(State state)
    {
        if (get_state() == state)
        {
            return;
        }

        if (state == State::FULLSCREEN)
        {
            auto r = SDL_SetWindowFullscreen(window, true);
            if (!r)
            {
                throw std::runtime_error(SDL_GetError());
            }
            return;
        }

        if (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN)
        {
            auto r = SDL_SetWindowFullscreen(window, false);
            if (!r)
            {
                throw std::runtime_error(SDL_GetError());
            }
            r = SDL_SyncWindow(window);
            if (!r)
            {
                throw std::runtime_error(SDL_GetError());
            }
        }

        switch (state)
        {
            case State::WINDOW:
            {
                auto r = SDL_RestoreWindow(window);
                if (!r)
                {
                    throw std::runtime_error(SDL_GetError());
                }
                break;
            }
            case State::MINIMIZED:
            {
                auto r = SDL_MinimizeWindow(window);
                if (!r)
                {
                    throw std::runtime_error(SDL_GetError());
                }
                break;
            }
            case State::MAXIMIZED:
            {
                auto r = SDL_MaximizeWindow(window);
                if (!r)
                {
                    throw std::runtime_error(SDL_GetError());
                }
                break;
            }
            case State::FULLSCREEN:
                std::unreachable();
        }
    }

    bool Window::is_resizable() const
    {
        return (SDL_GetWindowFlags(window) & SDL_WINDOW_RESIZABLE) != 0;
    }

    void Window::set_resizable(bool value)
    {
        auto r = SDL_SetWindowResizable(window, value);
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    bool Window::is_borderless() const
    {
        return (SDL_GetWindowFlags(window) & SDL_WINDOW_BORDERLESS) != 0;
    }

    void Window::set_borderless(bool value)
    {
        auto r = SDL_SetWindowBordered(window, !value);
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    bool Window::is_visible() const
    {
        return (SDL_GetWindowFlags(window) & SDL_WINDOW_HIDDEN) == 0;
    }

    void Window::set_visible(bool visible)
    {
        auto r = visible ? SDL_ShowWindow(window) : SDL_HideWindow(window);
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    bool Window::has_focus() const
    {
        return (SDL_GetWindowFlags(window) & SDL_WINDOW_INPUT_FOCUS) != 0;
    }

    void Window::raise()
    {
        auto r = SDL_RaiseWindow(window);
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    void Window::sync()
    {
        auto r = SDL_SyncWindow(window);
        if (!r)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    GlContext& Window::get_gl_context()
    {
        assert(gl_context);
        return *gl_context;
    }

    const GlContext& Window::get_gl_context() const
    {
        assert(gl_context);
        return *gl_context;
    }

    rsig::connection Window::on_draw(const std::function<void ()>& cb)
    {
        return draw_signal.connect(cb);
    }

    void Window::draw()
    {
        draw_signal.emit();
        if (gl_context) gl_context->swap_buffers();
    }

    std::ostream& operator << (std::ostream& stream, Window::State value)
    {
        return magic_enum::ostream_operators::operator<<(stream, value);
    }

    std::istream& operator >> (std::istream& stream, Window::State& value)
    {
        return magic_enum::istream_operators::operator>>(stream, value);
    }

    std::ostream& operator << (std::ostream& stream, Window::Api value)
    {
        return magic_enum::ostream_operators::operator<<(stream, value);
    }

    std::istream& operator >> (std::istream& stream, Window::Api& value)
    {
        return magic_enum::istream_operators::operator>>(stream, value);
    }
}
