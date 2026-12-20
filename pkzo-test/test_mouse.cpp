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

#include <SDL3/SDL.h>
#include <pkzo/Mouse.h>
#include <pkzo/events.h>

#include <utility>
#include <vector>

namespace
{
    using pkzo::Mouse;
    using Button = Mouse::Button;

    auto button_event(SDL_EventType type, Button button, float x, float y)
    {
        auto event = SDL_Event{};
        event.button.type = type;
        event.button.button = std::to_underlying(button);
        event.button.down = type == SDL_EVENT_MOUSE_BUTTON_DOWN;
        event.button.x = x;
        event.button.y = y;
        return event;
    }

    auto motion_event(float x, float y, float dx, float dy)
    {
        auto event = SDL_Event{};
        event.motion.type = SDL_EVENT_MOUSE_MOTION;
        event.motion.x = x;
        event.motion.y = y;
        event.motion.xrel = dx;
        event.motion.yrel = dy;
        return event;
    }

    auto wheel_event(float x, float y)
    {
        auto event = SDL_Event{};
        event.wheel.type = SDL_EVENT_MOUSE_WHEEL;
        event.wheel.x = x;
        event.wheel.y = y;
        event.wheel.direction = SDL_MOUSEWHEEL_NORMAL;
        return event;
    }

    TEST(Mouse, move)
    {
        Mouse mouse;

        auto calls = 0;
        auto slot = rsig::slot{};
        slot = mouse.on_move([&] (auto position, auto relative) {
            ++calls;
            EXPECT_EQ(position.x, 120);
            EXPECT_EQ(position.y, 240);
            EXPECT_EQ(relative.x, -3);
            EXPECT_EQ(relative.y, 7);
        });

        auto event = motion_event(120, 240, -3, 7);
        ASSERT_TRUE(SDL_PushEvent(&event)) << SDL_GetError();
        EXPECT_EQ(calls, 0);

        pkzo::route_events();
        EXPECT_EQ(calls, 1);

        pkzo::route_events();
        EXPECT_EQ(calls, 1);
    }

    TEST(Mouse, all_buttons)
    {
        Mouse mouse;

        auto pressed = std::vector<Button>{};
        auto released = std::vector<Button>{};
        auto down_slot = rsig::slot{};
        auto up_slot = rsig::slot{};

        down_slot = mouse.on_button_down([&] (auto position, Button button) {
            EXPECT_EQ(position.x, 31);
            EXPECT_EQ(position.y, 42);
            pressed.push_back(button);
        });

        up_slot = mouse.on_button_up([&] (auto position, Button button) {
            EXPECT_EQ(position.x, 51);
            EXPECT_EQ(position.y, 62);
            released.push_back(button);
        });

        auto expected = std::vector<Button>{};
        for (auto i = 1u; i <= 32; ++i)
        {
            auto button = static_cast<Button>(i);
            expected.push_back(button);

            auto down = button_event(SDL_EVENT_MOUSE_BUTTON_DOWN, button, 31, 42);
            auto up = button_event(SDL_EVENT_MOUSE_BUTTON_UP, button, 51, 62);
            ASSERT_TRUE(SDL_PushEvent(&down)) << SDL_GetError();
            ASSERT_TRUE(SDL_PushEvent(&up)) << SDL_GetError();
        }

        pkzo::route_events();

        EXPECT_EQ(pressed, expected);
        EXPECT_EQ(released, expected);
    }

    TEST(Mouse, wheel)
    {
        Mouse mouse;

        auto calls = 0;
        auto slot = rsig::slot{};
        slot = mouse.on_wheel([&] (auto relative) {
            ++calls;
            EXPECT_EQ(relative.x, -2);
            EXPECT_EQ(relative.y, 3);
        });

        auto event = wheel_event(-2, 3);
        ASSERT_TRUE(SDL_PushEvent(&event)) << SDL_GetError();

        pkzo::route_events();
        EXPECT_EQ(calls, 1);
    }

    TEST(Mouse, mixeD_events)
    {
        Mouse mouse;

        auto observed = std::vector<Uint32>{};
        auto move_slot = rsig::slot{};
        auto down_slot = rsig::slot{};
        auto up_slot = rsig::slot{};
        auto wheel_slot = rsig::slot{};

        move_slot = mouse.on_move([&] (auto, auto) {
            observed.push_back(SDL_EVENT_MOUSE_MOTION);
        });
        down_slot = mouse.on_button_down([&] (auto, Button) {
            observed.push_back(SDL_EVENT_MOUSE_BUTTON_DOWN);
        });
        up_slot = mouse.on_button_up([&] (auto, Button) {
            observed.push_back(SDL_EVENT_MOUSE_BUTTON_UP);
        });
        wheel_slot = mouse.on_wheel([&] (auto) {
            observed.push_back(SDL_EVENT_MOUSE_WHEEL);
        });

        auto down = button_event(SDL_EVENT_MOUSE_BUTTON_DOWN, Button::LEFT, 10, 20);
        auto motion = motion_event(12, 21, 2, 1);
        auto wheel = wheel_event(0, -1);
        auto up = button_event(SDL_EVENT_MOUSE_BUTTON_UP, Button::LEFT, 12, 21);
        auto unrelated = SDL_Event{};
        unrelated.type = SDL_EVENT_KEY_DOWN;

        ASSERT_TRUE(SDL_PushEvent(&down)) << SDL_GetError();
        ASSERT_TRUE(SDL_PushEvent(&unrelated)) << SDL_GetError();
        ASSERT_TRUE(SDL_PushEvent(&motion)) << SDL_GetError();
        ASSERT_TRUE(SDL_PushEvent(&wheel)) << SDL_GetError();
        ASSERT_TRUE(SDL_PushEvent(&up)) << SDL_GetError();

        pkzo::route_events();

        auto expected = std::vector<Uint32>{
            SDL_EVENT_MOUSE_BUTTON_DOWN,
            SDL_EVENT_MOUSE_MOTION,
            SDL_EVENT_MOUSE_WHEEL,
            SDL_EVENT_MOUSE_BUTTON_UP
        };
        EXPECT_EQ(observed, expected);
    }

    TEST(Mouse, destroy_mouse_disconnects)
    {
        // keep SDL alive for longer than the mouse.
        pkzo::SdlSentry sdl_sentry{pkzo::SdlSentry::Subsystem::EVENTS};

        auto calls = 0;
        auto slot = rsig::slot{};
        {
            auto mouse = Mouse{};
            slot = mouse.on_move([&] (auto, auto) { ++calls; });

            auto event = motion_event(10, 20, 1, 2);
            ASSERT_TRUE(SDL_PushEvent(&event)) << SDL_GetError();
            pkzo::route_events();
        }
        EXPECT_EQ(calls, 1);

        auto event = motion_event(20, 40, 10, 20);
        ASSERT_TRUE(SDL_PushEvent(&event)) << SDL_GetError();
        pkzo::route_events();

        EXPECT_EQ(calls, 1);
    }

    TEST(Mouse, position)
    {
        Mouse mouse;

        auto x = 0.0f;
        auto y = 0.0f;
        SDL_GetMouseState(&x, &y);

        auto position = mouse.get_position();

        EXPECT_FLOAT_EQ(position.x, x);
        EXPECT_FLOAT_EQ(position.y, y);
    }

    TEST(Mouse, button_state)
    {
        Mouse mouse;

        auto state = SDL_GetMouseState(nullptr, nullptr);
        for (auto i = 1u; i <= 32; ++i)
        {
            SCOPED_TRACE(i);
            EXPECT_EQ(mouse.is_pressed(static_cast<Button>(i)), (state & SDL_BUTTON_MASK(i)) != 0);
        }
    }
}
