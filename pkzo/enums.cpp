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

#include "enums.h"

#include <iostream>
#include <map>
#include <string_view>
#include <string>
#include <ranges>

#include <tinyformat.h>

namespace pkzo
{
    template <typename Enum>
    void write_enum(std::ostream& stream, Enum value, const std::map<Enum, std::string>& mapping)
    {
        auto it = mapping.find(value);
        if (it == mapping.end())
        {
            stream.setstate(std::ios::failbit);
            return;
        }

        stream << it->second;
    }

    template <typename Enum>
    void read_enum(std::istream& stream, Enum& value, const std::map<Enum, std::string>& mapping)
    {
        auto word = std::string{};
        stream >> word;
        if (!stream)
        {
            return;
        }

        auto it = std::ranges::find_if(mapping, [&] (const auto& entry) {
            return entry.second == word;
        });

        if (it == mapping.end())
        {
            stream.setstate(std::ios::failbit);
            return;
        }

        value = it->first;
    }

    template <typename Enum>
    std::string_view zero_flag_label(const std::map<Enum, std::string>& mapping)
    {
        auto it = mapping.find(Enum{});
        return it != mapping.end() ? std::string_view{it->second} : "None";
    }

    template <typename Enum>
    void write_flags(std::ostream& stream, Enum value, const std::map<Enum, std::string>& mapping)
    {
        if (value == Enum{})
        {
            stream << zero_flag_label(mapping);
            return;
        }

        auto separator = std::string_view{};
        for (const auto& [sym, label] : mapping)
        {
            if (sym != Enum{} && (value & sym) == sym)
            {
                stream << separator << label;
                separator = "|";
            }
        }
    }

    template <typename Enum>
    void read_flags(std::istream& stream, Enum& value, const std::map<Enum, std::string>& mapping)
    {
        auto word = std::string{};
        stream >> word;
        if (!stream)
        {
            return;
        }

        if (word == zero_flag_label(mapping))
        {
            value = Enum{};
            return;
        }

        auto result = Enum{};
        for (auto part : std::views::split(word, '|'))
        {
            auto label = std::string_view{part};
            auto it = std::ranges::find_if(mapping, [label](const auto& entry) {
                return entry.second == label;
            });

            if (it == mapping.end() || it->first == Enum{})
            {
                stream.setstate(std::ios::failbit);
                return;
            }

            result |= it->first;
        }

        value = result;
    }

    template <typename Enum>
    Enum flag_not(Enum rhs)
    {
        using U = std::underlying_type_t<Enum>;
        return static_cast<Enum>(~static_cast<U>(rhs));
    }

    template <typename Enum>
    Enum flag_or(Enum lhs, Enum rhs)
    {
        using U = std::underlying_type_t<Enum>;
        return static_cast<Enum>(static_cast<U>(lhs) | static_cast<U>(rhs));
    }

    template <typename Enum>
    Enum flag_and(Enum lhs, Enum rhs)
    {
        using U = std::underlying_type_t<Enum>;
        return static_cast<Enum>(static_cast<U>(lhs) & static_cast<U>(rhs));
    }

    template <typename Enum>
    Enum flag_xor(Enum lhs, Enum rhs)
    {
        using U = std::underlying_type_t<Enum>;
        return static_cast<Enum>(static_cast<U>(lhs) ^ static_cast<U>(rhs));
    }

    const auto window_state_labels = std::map<WindowState, std::string>{
        {WindowState::WINDOW,     "WINDOW"},
        {WindowState::FULLSCREEN, "FULLSCREEN"},
        {WindowState::MINIMIZED,  "MINIMIZED"},
        {WindowState::MAXIMIZED,  "MAXIMIZED"},
    };

    std::ostream& operator << (std::ostream& stream, WindowState value)
    {
        write_enum(stream, value, window_state_labels);
        return stream;
    }

    std::istream& operator >> (std::istream& stream, WindowState& value)
    {
        read_enum(stream, value, window_state_labels);
        return stream;
    }

    const auto graphics_api_labels = std::map<GraphicsApi, std::string>{
        {GraphicsApi::OPENGL, "OPENGL"}
    };

    std::ostream& operator << (std::ostream& stream, GraphicsApi value)
    {
        write_enum(stream, value, graphics_api_labels);
        return stream;
    }

    std::istream& operator >> (std::istream& stream, GraphicsApi& value)
    {
        read_enum(stream, value, graphics_api_labels);
        return stream;
    }

    const auto vsync_labels = std::map<VSync, std::string>{
        {VSync::DISABLED, "DISABLED"},
        {VSync::ENABLED,  "ENABLED"},
        {VSync::ADAPTIVE, "ADAPTIVE"},
    };

    std::ostream& operator << (std::ostream& stream, VSync value)
    {
        write_enum(stream, value, vsync_labels);
        return stream;
    }

    std::istream& operator >> (std::istream& stream, VSync& value)
    {
        read_enum(stream, value, vsync_labels);
        return stream;
    }

    const auto key_mod_mapping = std::map<KeyMod, std::string>{
        {KeyMod::NONE,  "NONE" },
        {KeyMod::SHIFT, "SHIFT"},
        {KeyMod::CTRL,  "CTRL" },
        {KeyMod::ALT,   "ALT"  },
        {KeyMod::SUPER, "SUPER"}
    };

    PKZO_API std::ostream& operator << (std::ostream& stream, KeyMod value)
    {
        write_flags(stream, value, key_mod_mapping);
        return stream;
    }

    PKZO_API std::istream& operator >> (std::istream& stream, KeyMod& value)
    {
        read_flags(stream, value, key_mod_mapping);
        return stream;
    }

    KeyMod operator ~ (KeyMod rhs)
    {
        return flag_not(rhs);
    }

    KeyMod operator | (KeyMod lhs, KeyMod rhs)
    {
        return flag_or(lhs, rhs);
    }

    KeyMod operator & (KeyMod lhs, KeyMod rhs)
    {
        return flag_and(lhs, rhs);;
    }

    KeyMod operator ^ (KeyMod lhs, KeyMod rhs)
    {
        return flag_xor(lhs, rhs);
    }

    KeyMod& operator |= (KeyMod& lhs, KeyMod rhs)
    {
        return lhs = (lhs | rhs);
    }

    KeyMod& operator &= (KeyMod& lhs, KeyMod rhs)
    {
        return lhs = (lhs & rhs);
    }

    KeyMod& operator ^= (KeyMod& lhs, KeyMod rhs)
    {
        return lhs = (lhs ^ rhs);
    }

    const auto key_labels = std::map<Key, std::string>{
        {Key::UNKNOWN, "UNKNOWN"},
        {Key::A, "A"},
        {Key::B, "B"},
        {Key::C, "C"},
        {Key::D, "D"},
        {Key::E, "E"},
        {Key::F, "F"},
        {Key::G, "G"},
        {Key::H, "H"},
        {Key::I, "I"},
        {Key::J, "J"},
        {Key::K, "K"},
        {Key::L, "L"},
        {Key::M, "M"},
        {Key::N, "N"},
        {Key::O, "O"},
        {Key::P, "P"},
        {Key::Q, "Q"},
        {Key::R, "R"},
        {Key::S, "S"},
        {Key::T, "T"},
        {Key::U, "U"},
        {Key::V, "V"},
        {Key::W, "W"},
        {Key::X, "X"},
        {Key::Y, "Y"},
        {Key::Z, "Z"},
        {Key::ZERO, "ZERO"},
        {Key::ONE, "ONE"},
        {Key::TWO, "TWO"},
        {Key::THREE, "THREE"},
        {Key::FOUR, "FOUR"},
        {Key::FIVE, "FIVE"},
        {Key::SIX, "SIX"},
        {Key::SEVEN, "SEVEN"},
        {Key::EIGHT, "EIGHT"},
        {Key::NINE, "NINE"},
        {Key::GRAVE, "GRAVE"},
        {Key::MINUS, "MINUS"},
        {Key::EQUALS, "EQUALS"},
        {Key::LEFTBRACKET, "LEFTBRACKET"},
        {Key::RIGHTBRACKET, "RIGHTBRACKET"},
        {Key::BACKSLASH, "BACKSLASH"},
        {Key::SEMICOLON, "SEMICOLON"},
        {Key::APOSTROPHE, "APOSTROPHE"},
        {Key::COMMA, "COMMA"},
        {Key::PERIOD, "PERIOD"},
        {Key::SLASH, "SLASH"},
        {Key::EXCLAIM, "EXCLAIM"},
        {Key::QUESTION, "QUESTION"},
        {Key::AT, "AT"},
        {Key::HASH, "HASH"},
        {Key::DOLLAR, "DOLLAR"},
        {Key::PERCENT, "PERCENT"},
        {Key::CARET, "CARET"},
        {Key::AMPERSAND, "AMPERSAND"},
        {Key::ASTERISK, "ASTERISK"},
        {Key::LEFTPAREN, "LEFTPAREN"},
        {Key::RIGHTPAREN, "RIGHTPAREN"},
        {Key::UNDERSCORE, "UNDERSCORE"},
        {Key::PLUS, "PLUS"},
        {Key::LEFTBRACE, "LEFTBRACE"},
        {Key::RIGHTBRACE, "RIGHTBRACE"},
        {Key::PIPE, "PIPE"},
        {Key::COLON, "COLON"},
        {Key::QUOTE, "QUOTE"},
        {Key::LESS, "LESS"},
        {Key::GREATER, "GREATER"},
        {Key::TILDE, "TILDE"},
        {Key::ESCAPE, "ESCAPE"},
        {Key::TAB, "TAB"},
        {Key::CAPSLOCK, "CAPSLOCK"},
        {Key::SPACE, "SPACE"},
        {Key::ENTER, "ENTER"},
        {Key::BACKSPACE, "BACKSPACE"},
        {Key::LSHIFT, "LSHIFT"},
        {Key::RSHIFT, "RSHIFT"},
        {Key::LCTRL, "LCTRL"},
        {Key::RCTRL, "RCTRL"},
        {Key::LALT, "LALT"},
        {Key::RALT, "RALT"},
        {Key::LSUPER, "LSUPER"},
        {Key::RSUPER, "RSUPER"},
        {Key::MENU, "MENU"},
        {Key::F1, "F1"},
        {Key::F2, "F2"},
        {Key::F3, "F3"},
        {Key::F4, "F4"},
        {Key::F5, "F5"},
        {Key::F6, "F6"},
        {Key::F7, "F7"},
        {Key::F8, "F8"},
        {Key::F9, "F9"},
        {Key::F10, "F10"},
        {Key::F11, "F11"},
        {Key::F12, "F12"},
        {Key::PRINTSCREEN, "PRINTSCREEN"},
        {Key::SCROLLLOCK, "SCROLLLOCK"},
        {Key::PAUSE, "PAUSE"},
        {Key::INSERT, "INSERT"},
        {Key::DELETE, "DELETE"},
        {Key::HOME, "HOME"},
        {Key::END, "END"},
        {Key::PAGEUP, "PAGEUP"},
        {Key::PAGEDOWN, "PAGEDOWN"},
        {Key::LEFT, "LEFT"},
        {Key::RIGHT, "RIGHT"},
        {Key::UP, "UP"},
        {Key::DOWN, "DOWN"},
        {Key::NUMLOCK, "NUMLOCK"},
        {Key::KP_0, "KP_0"},
        {Key::KP_1, "KP_1"},
        {Key::KP_2, "KP_2"},
        {Key::KP_3, "KP_3"},
        {Key::KP_4, "KP_4"},
        {Key::KP_5, "KP_5"},
        {Key::KP_6, "KP_6"},
        {Key::KP_7, "KP_7"},
        {Key::KP_8, "KP_8"},
        {Key::KP_9, "KP_9"},
        {Key::KP_DIVIDE, "KP_DIVIDE"},
        {Key::KP_MULTIPLY, "KP_MULTIPLY"},
        {Key::KP_MINUS, "KP_MINUS"},
        {Key::KP_PLUS, "KP_PLUS"},
        {Key::KP_ENTER, "KP_ENTER"},
        {Key::KP_PERIOD, "KP_PERIOD"},
        {Key::VOLUMEUP, "VOLUMEUP"},
        {Key::VOLUMEDOWN, "VOLUMEDOWN"},
        {Key::MUTE, "MUTE"},
        {Key::MEDIA_PLAY, "MEDIA_PLAY"},
        {Key::MEDIA_PAUSE, "MEDIA_PAUSE"},
        {Key::MEDIA_PLAY_PAUSE, "MEDIA_PLAY_PAUSE"},
        {Key::MEDIA_STOP, "MEDIA_STOP"},
        {Key::MEDIA_NEXT_TRACK, "MEDIA_NEXT_TRACK"},
        {Key::MEDIA_PREVIOUS_TRACK, "MEDIA_PREVIOUS_TRACK"},
        {Key::BROWSER_BACK, "BROWSER_BACK"},
        {Key::BROWSER_FORWARD, "BROWSER_FORWARD"},
        {Key::BROWSER_HOME, "BROWSER_HOME"},
        {Key::BROWSER_REFRESH, "BROWSER_REFRESH"},
        {Key::BROWSER_SEARCH, "BROWSER_SEARCH"},
    };

    std::ostream& operator << (std::ostream& stream, Key value)
    {
        write_enum(stream, value, key_labels);
        return stream;
    }

    std::istream& operator >> (std::istream& stream, Key& value)
    {
        read_enum(stream, value, key_labels);
        return stream;
    }

    const auto mouse_button_labels = std::map<MouseButton, std::string>{
        {MouseButton::LEFT,     "LEFT"    },
        {MouseButton::MIDDLE,   "MIDDLE"  },
        {MouseButton::RIGHT,    "RIGHT"   },
        {MouseButton::BUTTON4,  "BUTTON4" },
        {MouseButton::BUTTON5,  "BUTTON5" },
        {MouseButton::BUTTON6,  "BUTTON6" },
        {MouseButton::BUTTON7,  "BUTTON7" },
        {MouseButton::BUTTON8,  "BUTTON8" },
        {MouseButton::BUTTON9,  "BUTTON9" },
        {MouseButton::BUTTON10, "BUTTON10"},
        {MouseButton::BUTTON11, "BUTTON11"},
        {MouseButton::BUTTON12, "BUTTON12"},
        {MouseButton::BUTTON13, "BUTTON13"},
        {MouseButton::BUTTON14, "BUTTON14"},
        {MouseButton::BUTTON15, "BUTTON15"},
        {MouseButton::BUTTON16, "BUTTON16"},
        {MouseButton::BUTTON17, "BUTTON17"},
        {MouseButton::BUTTON18, "BUTTON18"},
        {MouseButton::BUTTON19, "BUTTON19"},
        {MouseButton::BUTTON20, "BUTTON20"},
        {MouseButton::BUTTON21, "BUTTON21"},
        {MouseButton::BUTTON22, "BUTTON22"},
        {MouseButton::BUTTON23, "BUTTON23"},
        {MouseButton::BUTTON24, "BUTTON24"},
        {MouseButton::BUTTON25, "BUTTON25"},
        {MouseButton::BUTTON26, "BUTTON26"},
        {MouseButton::BUTTON27, "BUTTON27"},
        {MouseButton::BUTTON28, "BUTTON28"},
        {MouseButton::BUTTON29, "BUTTON29"},
        {MouseButton::BUTTON30, "BUTTON30"},
        {MouseButton::BUTTON31, "BUTTON31"},
        {MouseButton::BUTTON32, "BUTTON32"},
    };

    std::ostream& operator << (std::ostream& stream, MouseButton value)
    {
        write_enum(stream, value, mouse_button_labels);
        return stream;
    }

    std::istream& operator >> (std::istream& stream, MouseButton& value)
    {
        read_enum(stream, value, mouse_button_labels);
        return stream;
    }

    const auto sdl_subsystem_mapping = std::map<SdlSubsystem, std::string>{
        {SdlSubsystem::AUDIO,    "AUDIO"   },
        {SdlSubsystem::VIDEO,    "VIDEO"   },
        {SdlSubsystem::JOYSTICK, "JOYSTICK"},
        {SdlSubsystem::HAPTIC,   "HAPTIC"  },
        {SdlSubsystem::GAMEPAD,  "GAMEPAD" },
        {SdlSubsystem::EVENTS,   "EVENTS"  },
        {SdlSubsystem::SENSOR,   "SENSOR"  },
        {SdlSubsystem::CAMERA,   "CAMERA"  },
    };

    PKZO_API std::ostream& operator << (std::ostream& stream, SdlSubsystem value)
    {
        write_flags(stream, value, sdl_subsystem_mapping);
        return stream;
    }

    PKZO_API std::istream& operator >> (std::istream& stream, SdlSubsystem& value)
    {
        read_flags(stream, value, sdl_subsystem_mapping);
        return stream;
    }

    SdlSubsystem operator ~ (SdlSubsystem rhs)
    {
        return flag_not(rhs);
    }

    SdlSubsystem operator | (SdlSubsystem lhs, SdlSubsystem rhs)
    {
        return flag_or(lhs, rhs);
    }

    SdlSubsystem operator & (SdlSubsystem lhs, SdlSubsystem rhs)
    {
        return flag_and(lhs, rhs);;
    }

    SdlSubsystem operator ^ (SdlSubsystem lhs, SdlSubsystem rhs)
    {
        return flag_xor(lhs, rhs);
    }

    SdlSubsystem& operator |= (SdlSubsystem& lhs, SdlSubsystem rhs)
    {
        return lhs = (lhs | rhs);
    }

    SdlSubsystem& operator &= (SdlSubsystem& lhs, SdlSubsystem rhs)
    {
        return lhs = (lhs & rhs);
    }

    SdlSubsystem& operator ^= (SdlSubsystem& lhs, SdlSubsystem rhs)
    {
        return lhs = (lhs ^ rhs);
    }
}
