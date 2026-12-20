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
#include <functional>

#include <glm/glm.hpp>
#include <rsig/rsig.h>

#include "enum_helpers.h"
#include "SdlSentry.h"

namespace pkzo
{
    class PKZO_API Mouse
    {
    public:
        enum class Button : std::uint8_t
        {
            LEFT = 1,
            MIDDLE,
            RIGHT,
            BUTTON4,
            BUTTON5,
            BUTTON6,
            BUTTON7,
            BUTTON8,
            BUTTON9,
            BUTTON10,
            BUTTON11,
            BUTTON12,
            BUTTON13,
            BUTTON14,
            BUTTON15,
            BUTTON16,
            BUTTON17,
            BUTTON18,
            BUTTON19,
            BUTTON20,
            BUTTON21,
            BUTTON22,
            BUTTON23,
            BUTTON24,
            BUTTON25,
            BUTTON26,
            BUTTON27,
            BUTTON28,
            BUTTON29,
            BUTTON30,
            BUTTON31,
            BUTTON32
        };

        Mouse();
        ~Mouse();

        bool is_pressed(Button button) const;
        glm::vec2 get_position() const;

        rsig::connection on_move(const std::function<void (glm::vec2, glm::vec2)>& handler);
        rsig::connection on_button_down(const std::function<void (glm::vec2, Button)>& handler);
        rsig::connection on_button_up(const std::function<void (glm::vec2, Button)>& handler);
        rsig::connection on_wheel(const std::function<void (glm::vec2)>& handler);

    private:
        SdlSentry                               sdl_sentry = SdlSentry{SdlSentry::Subsystem::EVENTS};

        rsig::slot                              input_slot;

        rsig::signal<glm::vec2, glm::vec2>     move_signal;
        rsig::signal<glm::vec2, Button>        button_down_signal;
        rsig::signal<glm::vec2, Button>        button_up_signal;
        rsig::signal<glm::vec2>                wheel_signal;

        Mouse(const Mouse&) = delete;
        Mouse& operator = (const Mouse&) = delete;
    };
}
