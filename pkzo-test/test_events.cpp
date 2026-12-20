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
#include <pkzo/SdlSentry.h>
#include <pkzo/events.h>

#include <vector>

TEST(events, quit)
{
    pkzo::SdlSentry sdl_sentry{pkzo::SdlSentry::Subsystem::EVENTS};

    auto calls = 0u;
    auto slot = rsig::slot{pkzo::on_quit([&] {
        calls++;
    })};

    auto event = SDL_Event{};
    event.type = SDL_EVENT_QUIT;
    ASSERT_TRUE(SDL_PushEvent(&event)) << SDL_GetError();

    EXPECT_EQ(calls, 0);
    pkzo::route_events();
    EXPECT_EQ(calls, 1);

    pkzo::route_events();
    EXPECT_EQ(calls, 1);
}

TEST(events, no_quit_does_not_quit)
{
    pkzo::SdlSentry sdl_sentry{pkzo::SdlSentry::Subsystem::EVENTS};

    auto calls = 0u;
    auto slot = rsig::slot{pkzo::on_quit([&] {
        calls++;
    })};

    auto event = SDL_Event{};
    event.type = SDL_EVENT_MOUSE_MOTION;
    ASSERT_TRUE(SDL_PushEvent(&event)) << SDL_GetError();

    pkzo::route_events();
    EXPECT_EQ(calls, 0);
}


TEST(events, quit_is_also_in_raw_events)
{
    pkzo::SdlSentry sdl_sentry{pkzo::SdlSentry::Subsystem::EVENTS};

    auto calls = 0u;
    auto slot = rsig::slot{pkzo::on_event([&] (auto event) {
        if (event.type == SDL_EVENT_QUIT)
        {
            calls++;
        }
    })};

    auto event = SDL_Event{};
    event.type = SDL_EVENT_QUIT;
    ASSERT_TRUE(SDL_PushEvent(&event)) << SDL_GetError();

    EXPECT_EQ(calls, 0);
    pkzo::route_events();
    EXPECT_EQ(calls, 1);

    pkzo::route_events();
    EXPECT_EQ(calls, 1);
}
