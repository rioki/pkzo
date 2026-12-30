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

#include <stdexcept>
#include <sstream>
#include <type_traits>

#include <pkzo/Window.h>
#include <pkzo/GlContext.h>

namespace
{
    using pkzo::Window;
    using pkzo::GlContext;
    using pkzo::VSync;

    static_assert(!std::is_copy_constructible_v<GlContext>);
    static_assert(!std::is_copy_assignable_v<GlContext>);

    TEST(GlContextTest, vsync_stream_operators)
    {
        auto stream = std::stringstream{};
        EXPECT_EQ(&(stream << VSync::DISABLED << ' '
                           << VSync::ENABLED << ' '
                           << VSync::ADAPTIVE), &stream);
        EXPECT_EQ(stream.str(), "DISABLED ENABLED ADAPTIVE");

        for (const auto expected : {VSync::DISABLED, VSync::ENABLED,
                                    VSync::ADAPTIVE})
        {
            auto value = VSync{};
            EXPECT_EQ(&(stream >> value), &stream);
            EXPECT_FALSE(stream.fail());
            EXPECT_EQ(value, expected);
        }
    }

    TEST(GlContextTest, invalid_vsync_input)
    {
        for (const auto* input : {"UNKNOWN", "enabled", "0", ""})
        {
            auto stream = std::istringstream{input};
            auto value = VSync::ADAPTIVE;
            stream >> value;
            EXPECT_TRUE(stream.fail());
            EXPECT_EQ(value, VSync::ADAPTIVE);
        }
    }

    TEST(GlContextTest, invalid_vsync_output)
    {
        auto stream = std::ostringstream{};
        EXPECT_EQ(&(stream << static_cast<VSync>(-1)), &stream);
        EXPECT_TRUE(stream.fail());
        EXPECT_TRUE(stream.str().empty());
    }

    TEST(GlContextTest, failed_vsync_input_preserves_value)
    {
        auto stream = std::istringstream{"ENABLED"};
        stream.setstate(std::ios::failbit);
        auto value = VSync::ADAPTIVE;
        EXPECT_EQ(&(stream >> value), &stream);
        EXPECT_TRUE(stream.fail());
        EXPECT_EQ(value, VSync::ADAPTIVE);
    }

    TEST(GlContextTest, make_current)
    {
        auto window = Window({.visible = false});
        auto& context = window.get_gl_context();

        context.make_current();

        EXPECT_TRUE(context.is_current());
    }

    TEST(GlContextTest, switch_context)
    {
        auto first = Window({.visible = false});
        auto second = Window({.visible = false});
        auto& first_context = first.get_gl_context();
        auto& second_context = second.get_gl_context();

        first_context.make_current();

        EXPECT_TRUE(first_context.is_current());
        EXPECT_FALSE(second_context.is_current());

        second_context.make_current();

        EXPECT_FALSE(first_context.is_current());
        EXPECT_TRUE(second_context.is_current());
    }

    TEST(GlContextTest, get_proc_resolver)
    {
        auto window = Window({.visible = false});
        auto& context = window.get_gl_context();
        context.make_current();

        const auto resolver = GlContext::get_proc_resolver();

        ASSERT_NE(resolver, nullptr);
        EXPECT_NE(resolver("glGetString"), nullptr);
        EXPECT_NE(resolver("glCreateBuffers"), nullptr);
    }

    TEST(GlContextTest, swap_buffers)
    {
        auto window = Window({.visible = false});
        auto& context = window.get_gl_context();
        context.make_current();

        EXPECT_NO_THROW(context.swap_buffers());
    }

    // Swap control is driver-dependent. Unsupported modes are not failures
    // of the wrapper, but a successful setter must round-trip correctly.
    class VSyncTest : public testing::TestWithParam<VSync> {};

    TEST_P(VSyncTest, round_trip)
    {
        auto window = Window({});
        auto& context = window.get_gl_context();
        context.make_current();
        const auto mode = GetParam();

        try
        {
            context.set_vsync(mode);
        }
        catch (const std::runtime_error& error)
        {
            GTEST_SKIP() << "Swap interval unavailable: " << error.what();
        }

        EXPECT_EQ(context.get_vsync(), mode);
    }

    INSTANTIATE_TEST_SUITE_P(GlContextTest, VSyncTest,
        testing::Values(VSync::DISABLED,
                        VSync::ENABLED,
                        VSync::ADAPTIVE));
}
