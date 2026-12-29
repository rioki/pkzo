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

#include "Mouse.h"

#include <utility>

#include <SDL3/SDL.h>

#include "events.h"

namespace pkzo
{
    Mouse::Mouse()
    {
        input_slot = on_event([this] (const SDL_Event& event) {
            switch (event.type)
            {
                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    button_down_signal.emit({ event.button.x, event.button.y }, static_cast<MouseButton>(event.button.button));
                    break;
                case SDL_EVENT_MOUSE_BUTTON_UP:
                    button_up_signal.emit({ event.button.x, event.button.y }, static_cast<MouseButton>(event.button.button));
                    break;
                case SDL_EVENT_MOUSE_MOTION:
                    move_signal.emit({ event.motion.x, event.motion.y }, { event.motion.xrel, event.motion.yrel });
                    break;
                case SDL_EVENT_MOUSE_WHEEL:
                    wheel_signal.emit({ event.wheel.x, event.wheel.y });
                    break;
                default:
                    // not for me
            }
        });
    }

    Mouse::~Mouse() = default;

    bool Mouse::is_pressed(MouseButton button) const
    {
        auto index = std::to_underlying(button);
        if (index < 1 || index > 32)
        {
            return false;
        }

        auto state = SDL_GetMouseState(nullptr, nullptr);
        return (state & SDL_BUTTON_MASK(index)) != 0;
    }

    glm::vec2 Mouse::get_position() const
    {
        auto position = glm::vec2{};
        SDL_GetMouseState(&position.x, &position.y);
        return position;
    }

    rsig::connection Mouse::on_move(const std::function<void (glm::vec2, glm::vec2)>& handler)
    {
        return move_signal.connect(handler);
    }

    rsig::connection Mouse::on_button_down(const std::function<void (glm::vec2, MouseButton)>& handler)
    {
        return button_down_signal.connect(handler);
    }

    rsig::connection Mouse::on_button_up(const std::function<void (glm::vec2, MouseButton)>& handler)
    {
        return button_up_signal.connect(handler);
    }

    rsig::connection Mouse::on_wheel(const std::function<void (glm::vec2)>& handler)
    {
        return wheel_signal.connect(handler);
    }
}
