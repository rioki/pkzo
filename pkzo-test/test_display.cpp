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

#include <algorithm>
#include <type_traits>

#include <pkzo/Display.h>
#include <pkzo/SdlSentry.h>
#include <pkzo/Window.h>

#include "glm_gtest.h"

namespace
{
    using pkzo::Display;

    static_assert(std::is_trivially_copyable_v<Display>);

    class DisplayTest : public testing::Test
    {
    protected:
        pkzo::SdlSentry sdl{pkzo::SdlSentry::Subsystem::VIDEO};
    };

    TEST_F(DisplayTest, enumerate)
    {
        const auto displays = Display::get_displays();

        ASSERT_FALSE(displays.empty());
        EXPECT_EQ(displays.front(), Display::get_primary());
        for (const auto& display : displays)
        {
            EXPECT_FALSE(display.get_name().empty());
            EXPECT_GT(display.get_content_scale(), 0.0f);
            const auto bounds = display.get_bounds();
            EXPECT_GT(bounds.size.x, 0u);
            EXPECT_GT(bounds.size.y, 0u);
        }
    }

    TEST_F(DisplayTest, usable_bounds)
    {
        const auto display = Display::get_primary();
        const auto bounds = display.get_bounds();
        const auto usable = display.get_usable_bounds();

        EXPECT_GT(usable.size.x, 0u);
        EXPECT_GT(usable.size.y, 0u);
        EXPECT_GE(usable.position.x, bounds.position.x);
        EXPECT_GE(usable.position.y, bounds.position.y);
        EXPECT_LE(usable.position.x + static_cast<int>(usable.size.x),
                  bounds.position.x + static_cast<int>(bounds.size.x));
        EXPECT_LE(usable.position.y + static_cast<int>(usable.size.y),
                  bounds.position.y + static_cast<int>(bounds.size.y));
    }

    TEST_F(DisplayTest, copy_and_assign)
    {
        const auto original = Display::get_primary();
        auto copy = original;
        auto assigned = Display::get_displays().front();
        assigned = copy;

        EXPECT_EQ(copy, original);
        EXPECT_EQ(assigned, original);
        EXPECT_EQ(copy.get_name(), original.get_name());
        EXPECT_GLM_EQ(assigned.get_bounds().position, original.get_bounds().position);
        EXPECT_GLM_EQ(assigned.get_bounds().size, original.get_bounds().size);
    }

    TEST_F(DisplayTest, window_display)
    {
        const auto window = pkzo::Window({.visible = false});
        const auto display = window.get_display();
        const auto displays = Display::get_displays();

        EXPECT_NE(std::find(displays.begin(), displays.end(), display), displays.end());
        EXPECT_FALSE(display.get_name().empty());
    }

    TEST_F(DisplayTest, handle_outlives_window)
    {
        const auto display = [] {
            const auto window = pkzo::Window({.visible = false});
            return window.get_display();
        }();

        EXPECT_FALSE(display.get_name().empty());
        EXPECT_GT(display.get_bounds().size.x, 0u);
    }
}
