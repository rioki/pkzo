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

#include <gtest/gtest.h>

#include <limits>
#include <sstream>
#include <string>
#include <type_traits>

#include <pkzo/Window.h>
#include <pkzo/GlContext.h>

#include "glm_gtest.h"

namespace
{
    using pkzo::Window;

    TEST(WindowTest, state_stream_operators)
    {
        auto stream = std::stringstream{};
        EXPECT_EQ(&(stream << Window::State::WINDOW << ' '
                           << Window::State::FULLSCREEN << ' '
                           << Window::State::MINIMIZED << ' '
                           << Window::State::MAXIMIZED), &stream);
        EXPECT_EQ(stream.str(), "WINDOW FULLSCREEN MINIMIZED MAXIMIZED");

        for (const auto expected : {Window::State::WINDOW, Window::State::FULLSCREEN,
                                    Window::State::MINIMIZED, Window::State::MAXIMIZED})
        {
            auto value = Window::State{};
            EXPECT_EQ(&(stream >> value), &stream);
            EXPECT_FALSE(stream.fail());
            EXPECT_EQ(value, expected);
        }
    }

    TEST(WindowTest, api_stream_operators)
    {
        auto stream = std::stringstream{};
        EXPECT_EQ(&(stream << Window::Api::OPENGL), &stream);
        EXPECT_EQ(stream.str(), "OPENGL");

        auto value = Window::Api{};
        EXPECT_EQ(&(stream >> value), &stream);
        EXPECT_FALSE(stream.fail());
        EXPECT_EQ(value, Window::Api::OPENGL);
    }

    TEST(WindowTest, invalid_enum_input)
    {
        for (const auto* input : {"UNKNOWN", "window", "0", ""})
        {
            auto state_stream = std::istringstream{input};
            auto state = Window::State::MAXIMIZED;
            state_stream >> state;
            EXPECT_TRUE(state_stream.fail());
            EXPECT_EQ(state, Window::State::MAXIMIZED);

            auto api_stream = std::istringstream{input};
            auto api = Window::Api::OPENGL;
            api_stream >> api;
            EXPECT_TRUE(api_stream.fail());
            EXPECT_EQ(api, Window::Api::OPENGL);
        }
    }

    TEST(WindowTest, construct_with_specs)
    {
        const auto specs = Window::Specs{
            .title = "Window test",
            .size = {320, 240},
            .resizable = false,
            .borderless = true,
            .visible = false
        };

        const auto window = Window(specs);

        EXPECT_EQ(window.get_title(), specs.title);
        EXPECT_GLM_EQ(window.get_size(), specs.size);
        EXPECT_EQ(window.get_state(), specs.state);
        EXPECT_EQ(window.is_resizable(), specs.resizable);
        EXPECT_EQ(window.is_borderless(), specs.borderless);
        EXPECT_EQ(window.is_visible(), specs.visible);
    }

    TEST(WindowTest, set_title)
    {
        auto window = Window({.visible = false});

        window.set_title("New title");

        EXPECT_EQ(window.get_title(), "New title");
    }

    TEST(WindowTest, empty_title)
    {
        auto window = Window({.title = "Initial title", .visible = false});

        window.set_title("");

        EXPECT_TRUE(window.get_title().empty());
    }

    TEST(WindowTest, set_size)
    {
        auto window = Window({.size = {320, 240}});
        const auto size = glm::uvec2(480, 360);

        window.set_size(size);
        window.sync();

        EXPECT_GLM_EQ(window.get_size(), size);
    }

    TEST(WindowTest, resolution_and_scaling)
    {
        const auto window = Window({.visible = false});

        const auto size = window.get_size();
        const auto resolution = window.get_resolution();
        const auto density = window.get_pixel_density();
        const auto scale = window.get_display_scale();

        ASSERT_GT(size.x, 0u);
        ASSERT_GT(size.y, 0u);
        EXPECT_GT(resolution.x, 0u);
        EXPECT_GT(resolution.y, 0u);
        EXPECT_GT(density, 0.0f);
        EXPECT_GT(scale, 0.0f);
        // Allow one pixel of rounding for fractional densities.
        EXPECT_NEAR(resolution.x, size.x * density, 1.0);
        EXPECT_NEAR(resolution.y, size.y * density, 1.0);
    }

    TEST(WindowTest, set_resizable)
    {
        auto window = Window({.visible = false});

        window.set_resizable(false);
        EXPECT_FALSE(window.is_resizable());

        window.set_resizable(true);
        EXPECT_TRUE(window.is_resizable());
    }

    TEST(WindowTest, set_borderless)
    {
        auto window = Window({.visible = false});

        window.set_borderless(true);
        EXPECT_TRUE(window.is_borderless());

        window.set_borderless(false);
        EXPECT_FALSE(window.is_borderless());
    }

    TEST(WindowTest, set_visible)
    {
        auto window = Window({.visible = false});

        window.set_visible(true);
        window.sync();
        EXPECT_TRUE(window.is_visible());

        window.set_visible(false);
        EXPECT_FALSE(window.is_visible());
    }

    TEST(WindowTest, get_gl_context)
    {
        auto window = Window({.visible = false});
        const auto& const_window = window;

        auto& context = window.get_gl_context();

        EXPECT_EQ(&context, &window.get_gl_context());
        EXPECT_EQ(&context, &const_window.get_gl_context());
    }

    TEST(WindowTest, draw)
    {
        auto window = Window({.visible = false});
        auto count = 0;
        auto connection = window.on_draw([&] { ++count; });

        window.draw();
        window.draw();

        EXPECT_EQ(count, 2);
    }

    TEST(WindowTest, draw_multiple_handlers)
    {
        auto window = Window({.visible = false});
        auto first = 0;
        auto second = 0;
        auto first_connection = window.on_draw([&] { ++first; });
        auto second_connection = window.on_draw([&] { ++second; });

        window.draw();

        EXPECT_EQ(first, 1);
        EXPECT_EQ(second, 1);
    }

    TEST(WindowTest, draw_without_handlers)
    {
        auto window = Window({.visible = false});

        EXPECT_NO_THROW(window.draw());
    }

    // These require a cooperative desktop window manager. Run explicitly with
    // --gtest_also_run_disabled_tests --gtest_filter=WindowTest.DISABLED_*
    TEST(WindowTest, set_position)
    {
        auto window = Window({.size = {320, 240}});
        const auto position = glm::ivec2(100, 100);

        window.set_position(position);
        window.sync();

        EXPECT_GLM_EQ(window.get_position(), position);
    }

    TEST(WindowTest, DISABLED_center_position)
    {
        auto window = Window({.size = {320, 240}});

        window.set_position(Window::CENTER_POSITION);
        window.sync();

        const auto bounds = window.get_display().get_bounds();
        const auto size = window.get_size();
        const auto expected = glm::ivec2(
            bounds.position.x + (static_cast<int>(bounds.size.x) - static_cast<int>(size.x)) / 2,
            bounds.position.y + (static_cast<int>(bounds.size.y) - static_cast<int>(size.y)) / 2);
        const auto actual = window.get_position();
        EXPECT_NEAR(actual.x, expected.x, 1);
        EXPECT_NEAR(actual.y, expected.y, 1);
    }

    TEST(WindowTest, set_state)
    {
        auto window = Window({.size = {320, 240}});

        for (auto state : {Window::State::MAXIMIZED,
                           Window::State::WINDOW,
                           Window::State::FULLSCREEN,
                           Window::State::WINDOW,
                           Window::State::MINIMIZED,
                           Window::State::WINDOW})
        {
            window.set_state(state);
            window.sync();
            EXPECT_EQ(window.get_state(), state);
        }
    }

    TEST(WindowTest, raise)
    {
        auto window = Window({.size = {320, 240}});

        window.raise();
        window.sync();

        EXPECT_TRUE(window.has_focus());
    }
}
