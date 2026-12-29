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

    const auto sdl_subsystem_mapping = std::map<SdlSubsystem, std::string>{
        {SdlSubsystem::AUDIO,    "AUDIO" },
        {SdlSubsystem::VIDEO,    "VIDEO"},
        {SdlSubsystem::JOYSTICK, "JOYSTICK" },
        {SdlSubsystem::HAPTIC,   "HAPTIC"  },
        {SdlSubsystem::GAMEPAD,  "GAMEPAD"},
        {SdlSubsystem::EVENTS,   "EVENTS"},
        {SdlSubsystem::SENSOR,   "SENSOR"},
        {SdlSubsystem::CAMERA,   "CAMERA"},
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
