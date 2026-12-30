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

#include <iosfwd>

namespace pkzo
{
    template <typename INT>
    constexpr INT bit(INT offset)
    {
        return 1 << offset;
    }

    enum class WindowState
    {
        WINDOW,
        FULLSCREEN,
        MINIMIZED,
        MAXIMIZED
    };
    PKZO_API std::ostream& operator << (std::ostream& stream, WindowState value);
    PKZO_API std::istream& operator >> (std::istream& stream, WindowState& value);

    enum class GraphicsApi
    {
        OPENGL
    };
    PKZO_API std::ostream& operator << (std::ostream& stream, GraphicsApi value);
    PKZO_API std::istream& operator >> (std::istream& stream, GraphicsApi& value);

    enum class VSync
    {
        DISABLED,
        ENABLED,
        ADAPTIVE
    };
    PKZO_API std::ostream& operator << (std::ostream& stream, VSync value);
    PKZO_API std::istream& operator >> (std::istream& stream, VSync& value);

    enum class KeyMod : std::uint8_t
    {
        NONE  = 0,
        SHIFT = bit(1),
        CTRL  = bit(2),
        ALT   = bit(3),
        SUPER = bit(4)
    };
    PKZO_API std::ostream& operator << (std::ostream& stream, KeyMod value);
    PKZO_API std::istream& operator >> (std::istream& stream, KeyMod& value);
    PKZO_API KeyMod operator ~ (KeyMod value);
    PKZO_API KeyMod operator | (KeyMod lhs, KeyMod rhs);
    PKZO_API KeyMod operator & (KeyMod lhs, KeyMod rhs);
    PKZO_API KeyMod operator ^ (KeyMod lhs, KeyMod rhs);
    PKZO_API KeyMod& operator |= (KeyMod& lhs, KeyMod rhs);
    PKZO_API KeyMod& operator &= (KeyMod& lhs, KeyMod rhs);
    PKZO_API KeyMod& operator ^= (KeyMod& lhs, KeyMod rhs);

    enum class Key : std::uint16_t
    {
        UNKNOWN = 0,

        // Letters
        A, B, C, D, E, F, G, H, I, J, K, L, M,
        N, O, P, Q, R, S, T, U, V, W, X, Y, Z,

        // Digits
        ZERO, ONE, TWO, THREE, FOUR,
        FIVE, SIX, SEVEN, EIGHT, NINE,

        // Punctuation
        GRAVE,
        MINUS,
        EQUALS,
        LEFTBRACKET,
        RIGHTBRACKET,
        BACKSLASH,
        SEMICOLON,
        APOSTROPHE,
        COMMA,
        PERIOD,
        SLASH,

        // Additional logical symbols
        EXCLAIM,
        QUESTION,
        AT,
        HASH,
        DOLLAR,
        PERCENT,
        CARET,
        AMPERSAND,
        ASTERISK,
        LEFTPAREN,
        RIGHTPAREN,
        UNDERSCORE,
        PLUS,
        LEFTBRACE,
        RIGHTBRACE,
        PIPE,
        COLON,
        QUOTE,
        LESS,
        GREATER,
        TILDE,

        // Control keys
        ESCAPE,
        TAB,
        CAPSLOCK,
        SPACE,
        ENTER,
        BACKSPACE,

        // Modifier keys
        LSHIFT,
        RSHIFT,
        LCTRL,
        RCTRL,
        LALT,
        RALT,
        LSUPER,
        RSUPER,
        MENU,

        // Function keys
        F1, F2, F3, F4, F5, F6,
        F7, F8, F9, F10, F11, F12,

        // System keys
        PRINTSCREEN,
        SCROLLLOCK,
        PAUSE,

        // Navigation
        INSERT,
        DELETE,
        HOME,
        END,
        PAGEUP,
        PAGEDOWN,
        LEFT,
        RIGHT,
        UP,
        DOWN,

        // Numeric keypad
        NUMLOCK,
        KP_0, KP_1, KP_2, KP_3, KP_4,
        KP_5, KP_6, KP_7, KP_8, KP_9,
        KP_DIVIDE,
        KP_MULTIPLY,
        KP_MINUS,
        KP_PLUS,
        KP_ENTER,
        KP_PERIOD,

        // Multimedia
        VOLUMEUP,
        VOLUMEDOWN,
        MUTE,
        MEDIA_PLAY,
        MEDIA_PAUSE,
        MEDIA_PLAY_PAUSE,
        MEDIA_STOP,
        MEDIA_NEXT_TRACK,
        MEDIA_PREVIOUS_TRACK,

        // Browser keys
        BROWSER_BACK,
        BROWSER_FORWARD,
        BROWSER_HOME,
        BROWSER_REFRESH,
        BROWSER_SEARCH
    };
    PKZO_API std::ostream& operator << (std::ostream& stream, Key value);
    PKZO_API std::istream& operator >> (std::istream& stream, Key& value);

    enum class MouseButton : std::uint8_t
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
    PKZO_API std::ostream& operator << (std::ostream& stream, MouseButton value);
    PKZO_API std::istream& operator >> (std::istream& stream, MouseButton& value);

    enum class SdlSubsystem
    {
        AUDIO    = bit(0),
        VIDEO    = bit(1),
        JOYSTICK = bit(2),
        HAPTIC   = bit(3),
        GAMEPAD  = bit(4),
        EVENTS   = bit(5),
        SENSOR   = bit(6),
        CAMERA   = bit(7)
    };

    PKZO_API std::ostream& operator << (std::ostream& stream, SdlSubsystem value);
    PKZO_API std::istream& operator >> (std::istream& stream, SdlSubsystem& value);
    PKZO_API SdlSubsystem operator ~ (SdlSubsystem value);
    PKZO_API SdlSubsystem operator | (SdlSubsystem lhs, SdlSubsystem rhs);
    PKZO_API SdlSubsystem operator & (SdlSubsystem lhs, SdlSubsystem rhs);
    PKZO_API SdlSubsystem operator ^ (SdlSubsystem lhs, SdlSubsystem rhs);
    PKZO_API SdlSubsystem& operator |= (SdlSubsystem& lhs, SdlSubsystem rhs);
    PKZO_API SdlSubsystem& operator &= (SdlSubsystem& lhs, SdlSubsystem rhs);
    PKZO_API SdlSubsystem& operator ^= (SdlSubsystem& lhs, SdlSubsystem rhs);
}
