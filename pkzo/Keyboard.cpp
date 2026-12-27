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

#include "Keyboard.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>

#include "events.h"

namespace pkzo
{
    constexpr KeyMod to_mod(SDL_Keymod mod) noexcept
    {
        auto result = KeyMod::NONE;

        if (mod & SDL_KMOD_SHIFT) result |= KeyMod::SHIFT;
        if (mod & SDL_KMOD_CTRL)  result |= KeyMod::CTRL;
        if (mod & SDL_KMOD_ALT)   result |= KeyMod::ALT;
        if (mod & SDL_KMOD_GUI)   result |= KeyMod::SUPER;

        return result;
    }

    constexpr Key to_key(SDL_Keycode code) noexcept
    {
        switch (code)
        {
            case SDLK_A:                    return Key::A;
            case SDLK_B:                    return Key::B;
            case SDLK_C:                    return Key::C;
            case SDLK_D:                    return Key::D;
            case SDLK_E:                    return Key::E;
            case SDLK_F:                    return Key::F;
            case SDLK_G:                    return Key::G;
            case SDLK_H:                    return Key::H;
            case SDLK_I:                    return Key::I;
            case SDLK_J:                    return Key::J;
            case SDLK_K:                    return Key::K;
            case SDLK_L:                    return Key::L;
            case SDLK_M:                    return Key::M;
            case SDLK_N:                    return Key::N;
            case SDLK_O:                    return Key::O;
            case SDLK_P:                    return Key::P;
            case SDLK_Q:                    return Key::Q;
            case SDLK_R:                    return Key::R;
            case SDLK_S:                    return Key::S;
            case SDLK_T:                    return Key::T;
            case SDLK_U:                    return Key::U;
            case SDLK_V:                    return Key::V;
            case SDLK_W:                    return Key::W;
            case SDLK_X:                    return Key::X;
            case SDLK_Y:                    return Key::Y;
            case SDLK_Z:                    return Key::Z;
            case SDLK_0:                    return Key::ZERO;
            case SDLK_1:                    return Key::ONE;
            case SDLK_2:                    return Key::TWO;
            case SDLK_3:                    return Key::THREE;
            case SDLK_4:                    return Key::FOUR;
            case SDLK_5:                    return Key::FIVE;
            case SDLK_6:                    return Key::SIX;
            case SDLK_7:                    return Key::SEVEN;
            case SDLK_8:                    return Key::EIGHT;
            case SDLK_9:                    return Key::NINE;
            case SDLK_GRAVE:                return Key::GRAVE;
            case SDLK_MINUS:                return Key::MINUS;
            case SDLK_EQUALS:               return Key::EQUALS;
            case SDLK_LEFTBRACKET:          return Key::LEFTBRACKET;
            case SDLK_RIGHTBRACKET:         return Key::RIGHTBRACKET;
            case SDLK_BACKSLASH:            return Key::BACKSLASH;
            case SDLK_SEMICOLON:            return Key::SEMICOLON;
            case SDLK_APOSTROPHE:           return Key::APOSTROPHE;
            case SDLK_COMMA:                return Key::COMMA;
            case SDLK_PERIOD:               return Key::PERIOD;
            case SDLK_SLASH:                return Key::SLASH;
            case SDLK_EXCLAIM:              return Key::EXCLAIM;
            case SDLK_QUESTION:             return Key::QUESTION;
            case SDLK_AT:                   return Key::AT;
            case SDLK_HASH:                 return Key::HASH;
            case SDLK_DOLLAR:               return Key::DOLLAR;
            case SDLK_PERCENT:              return Key::PERCENT;
            case SDLK_CARET:                return Key::CARET;
            case SDLK_AMPERSAND:            return Key::AMPERSAND;
            case SDLK_ASTERISK:             return Key::ASTERISK;
            case SDLK_LEFTPAREN:            return Key::LEFTPAREN;
            case SDLK_RIGHTPAREN:           return Key::RIGHTPAREN;
            case SDLK_UNDERSCORE:           return Key::UNDERSCORE;
            case SDLK_PLUS:                 return Key::PLUS;
            case SDLK_LEFTBRACE:            return Key::LEFTBRACE;
            case SDLK_RIGHTBRACE:           return Key::RIGHTBRACE;
            case SDLK_PIPE:                 return Key::PIPE;
            case SDLK_COLON:                return Key::COLON;
            case SDLK_DBLAPOSTROPHE:        return Key::QUOTE;
            case SDLK_LESS:                 return Key::LESS;
            case SDLK_GREATER:              return Key::GREATER;
            case SDLK_TILDE:                return Key::TILDE;
            case SDLK_ESCAPE:               return Key::ESCAPE;
            case SDLK_TAB:                  return Key::TAB;
            case SDLK_CAPSLOCK:             return Key::CAPSLOCK;
            case SDLK_SPACE:                return Key::SPACE;
            case SDLK_RETURN:               return Key::ENTER;
            case SDLK_BACKSPACE:            return Key::BACKSPACE;
            case SDLK_LSHIFT:               return Key::LSHIFT;
            case SDLK_RSHIFT:               return Key::RSHIFT;
            case SDLK_LCTRL:                return Key::LCTRL;
            case SDLK_RCTRL:                return Key::RCTRL;
            case SDLK_LALT:                 return Key::LALT;
            case SDLK_RALT:                 return Key::RALT;
            case SDLK_LGUI:                 return Key::LSUPER;
            case SDLK_RGUI:                 return Key::RSUPER;
            case SDLK_APPLICATION:          return Key::MENU;
            case SDLK_MENU:                 return Key::MENU;
            case SDLK_F1:                   return Key::F1;
            case SDLK_F2:                   return Key::F2;
            case SDLK_F3:                   return Key::F3;
            case SDLK_F4:                   return Key::F4;
            case SDLK_F5:                   return Key::F5;
            case SDLK_F6:                   return Key::F6;
            case SDLK_F7:                   return Key::F7;
            case SDLK_F8:                   return Key::F8;
            case SDLK_F9:                   return Key::F9;
            case SDLK_F10:                  return Key::F10;
            case SDLK_F11:                  return Key::F11;
            case SDLK_F12:                  return Key::F12;
            case SDLK_PRINTSCREEN:          return Key::PRINTSCREEN;
            case SDLK_SCROLLLOCK:           return Key::SCROLLLOCK;
            case SDLK_PAUSE:                return Key::PAUSE;
            case SDLK_INSERT:               return Key::INSERT;
            case SDLK_DELETE:               return Key::DELETE;
            case SDLK_HOME:                 return Key::HOME;
            case SDLK_END:                  return Key::END;
            case SDLK_PAGEUP:               return Key::PAGEUP;
            case SDLK_PAGEDOWN:             return Key::PAGEDOWN;
            case SDLK_LEFT:                 return Key::LEFT;
            case SDLK_RIGHT:                return Key::RIGHT;
            case SDLK_UP:                   return Key::UP;
            case SDLK_DOWN:                 return Key::DOWN;
            case SDLK_NUMLOCKCLEAR:         return Key::NUMLOCK;
            case SDLK_KP_0:                 return Key::KP_0;
            case SDLK_KP_1:                 return Key::KP_1;
            case SDLK_KP_2:                 return Key::KP_2;
            case SDLK_KP_3:                 return Key::KP_3;
            case SDLK_KP_4:                 return Key::KP_4;
            case SDLK_KP_5:                 return Key::KP_5;
            case SDLK_KP_6:                 return Key::KP_6;
            case SDLK_KP_7:                 return Key::KP_7;
            case SDLK_KP_8:                 return Key::KP_8;
            case SDLK_KP_9:                 return Key::KP_9;
            case SDLK_KP_DIVIDE:            return Key::KP_DIVIDE;
            case SDLK_KP_MULTIPLY:          return Key::KP_MULTIPLY;
            case SDLK_KP_MINUS:             return Key::KP_MINUS;
            case SDLK_KP_PLUS:              return Key::KP_PLUS;
            case SDLK_KP_ENTER:             return Key::KP_ENTER;
            case SDLK_KP_PERIOD:            return Key::KP_PERIOD;
            case SDLK_KP_COMMA:             return Key::KP_PERIOD;
            case SDLK_VOLUMEUP:             return Key::VOLUMEUP;
            case SDLK_VOLUMEDOWN:           return Key::VOLUMEDOWN;
            case SDLK_MUTE:                 return Key::MUTE;
            case SDLK_MEDIA_PLAY:           return Key::MEDIA_PLAY;
            case SDLK_MEDIA_PAUSE:          return Key::MEDIA_PAUSE;
            case SDLK_MEDIA_PLAY_PAUSE:     return Key::MEDIA_PLAY_PAUSE;
            case SDLK_MEDIA_STOP:           return Key::MEDIA_STOP;
            case SDLK_MEDIA_NEXT_TRACK:     return Key::MEDIA_NEXT_TRACK;
            case SDLK_MEDIA_PREVIOUS_TRACK: return Key::MEDIA_PREVIOUS_TRACK;
            case SDLK_AC_BACK:              return Key::BROWSER_BACK;
            case SDLK_AC_FORWARD:           return Key::BROWSER_FORWARD;
            case SDLK_AC_HOME:              return Key::BROWSER_HOME;
            case SDLK_AC_REFRESH:           return Key::BROWSER_REFRESH;
            case SDLK_AC_SEARCH:            return Key::BROWSER_SEARCH;
            default:                        return Key::UNKNOWN;
        }
    }

    constexpr SDL_Keycode to_sdlk(Key key) noexcept
    {
        switch (key)
        {
            case Key::A:                    return SDLK_A;
            case Key::B:                    return SDLK_B;
            case Key::C:                    return SDLK_C;
            case Key::D:                    return SDLK_D;
            case Key::E:                    return SDLK_E;
            case Key::F:                    return SDLK_F;
            case Key::G:                    return SDLK_G;
            case Key::H:                    return SDLK_H;
            case Key::I:                    return SDLK_I;
            case Key::J:                    return SDLK_J;
            case Key::K:                    return SDLK_K;
            case Key::L:                    return SDLK_L;
            case Key::M:                    return SDLK_M;
            case Key::N:                    return SDLK_N;
            case Key::O:                    return SDLK_O;
            case Key::P:                    return SDLK_P;
            case Key::Q:                    return SDLK_Q;
            case Key::R:                    return SDLK_R;
            case Key::S:                    return SDLK_S;
            case Key::T:                    return SDLK_T;
            case Key::U:                    return SDLK_U;
            case Key::V:                    return SDLK_V;
            case Key::W:                    return SDLK_W;
            case Key::X:                    return SDLK_X;
            case Key::Y:                    return SDLK_Y;
            case Key::Z:                    return SDLK_Z;
            case Key::ZERO:                 return SDLK_0;
            case Key::ONE:                  return SDLK_1;
            case Key::TWO:                  return SDLK_2;
            case Key::THREE:                return SDLK_3;
            case Key::FOUR:                 return SDLK_4;
            case Key::FIVE:                 return SDLK_5;
            case Key::SIX:                  return SDLK_6;
            case Key::SEVEN:                return SDLK_7;
            case Key::EIGHT:                return SDLK_8;
            case Key::NINE:                 return SDLK_9;
            case Key::GRAVE:                return SDLK_GRAVE;
            case Key::MINUS:                return SDLK_MINUS;
            case Key::EQUALS:               return SDLK_EQUALS;
            case Key::LEFTBRACKET:          return SDLK_LEFTBRACKET;
            case Key::RIGHTBRACKET:         return SDLK_RIGHTBRACKET;
            case Key::BACKSLASH:            return SDLK_BACKSLASH;
            case Key::SEMICOLON:            return SDLK_SEMICOLON;
            case Key::APOSTROPHE:           return SDLK_APOSTROPHE;
            case Key::COMMA:                return SDLK_COMMA;
            case Key::PERIOD:               return SDLK_PERIOD;
            case Key::SLASH:                return SDLK_SLASH;
            case Key::EXCLAIM:              return SDLK_EXCLAIM;
            case Key::QUESTION:             return SDLK_QUESTION;
            case Key::AT:                   return SDLK_AT;
            case Key::HASH:                 return SDLK_HASH;
            case Key::DOLLAR:               return SDLK_DOLLAR;
            case Key::PERCENT:              return SDLK_PERCENT;
            case Key::CARET:                return SDLK_CARET;
            case Key::AMPERSAND:            return SDLK_AMPERSAND;
            case Key::ASTERISK:             return SDLK_ASTERISK;
            case Key::LEFTPAREN:            return SDLK_LEFTPAREN;
            case Key::RIGHTPAREN:           return SDLK_RIGHTPAREN;
            case Key::UNDERSCORE:           return SDLK_UNDERSCORE;
            case Key::PLUS:                 return SDLK_PLUS;
            case Key::LEFTBRACE:            return SDLK_LEFTBRACE;
            case Key::RIGHTBRACE:           return SDLK_RIGHTBRACE;
            case Key::PIPE:                 return SDLK_PIPE;
            case Key::COLON:                return SDLK_COLON;
            case Key::QUOTE:                return SDLK_DBLAPOSTROPHE;
            case Key::LESS:                 return SDLK_LESS;
            case Key::GREATER:              return SDLK_GREATER;
            case Key::TILDE:                return SDLK_TILDE;
            case Key::ESCAPE:               return SDLK_ESCAPE;
            case Key::TAB:                  return SDLK_TAB;
            case Key::CAPSLOCK:             return SDLK_CAPSLOCK;
            case Key::SPACE:                return SDLK_SPACE;
            case Key::ENTER:                return SDLK_RETURN;
            case Key::BACKSPACE:            return SDLK_BACKSPACE;
            case Key::LSHIFT:               return SDLK_LSHIFT;
            case Key::RSHIFT:               return SDLK_RSHIFT;
            case Key::LCTRL:                return SDLK_LCTRL;
            case Key::RCTRL:                return SDLK_RCTRL;
            case Key::LALT:                 return SDLK_LALT;
            case Key::RALT:                 return SDLK_RALT;
            case Key::LSUPER:               return SDLK_LGUI;
            case Key::RSUPER:               return SDLK_RGUI;
            case Key::MENU:                 return SDLK_APPLICATION;
            case Key::F1:                   return SDLK_F1;
            case Key::F2:                   return SDLK_F2;
            case Key::F3:                   return SDLK_F3;
            case Key::F4:                   return SDLK_F4;
            case Key::F5:                   return SDLK_F5;
            case Key::F6:                   return SDLK_F6;
            case Key::F7:                   return SDLK_F7;
            case Key::F8:                   return SDLK_F8;
            case Key::F9:                   return SDLK_F9;
            case Key::F10:                  return SDLK_F10;
            case Key::F11:                  return SDLK_F11;
            case Key::F12:                  return SDLK_F12;
            case Key::PRINTSCREEN:          return SDLK_PRINTSCREEN;
            case Key::SCROLLLOCK:           return SDLK_SCROLLLOCK;
            case Key::PAUSE:                return SDLK_PAUSE;
            case Key::INSERT:               return SDLK_INSERT;
            case Key::DELETE:               return SDLK_DELETE;
            case Key::HOME:                 return SDLK_HOME;
            case Key::END:                  return SDLK_END;
            case Key::PAGEUP:               return SDLK_PAGEUP;
            case Key::PAGEDOWN:             return SDLK_PAGEDOWN;
            case Key::LEFT:                 return SDLK_LEFT;
            case Key::RIGHT:                return SDLK_RIGHT;
            case Key::UP:                   return SDLK_UP;
            case Key::DOWN:                 return SDLK_DOWN;
            case Key::NUMLOCK:              return SDLK_NUMLOCKCLEAR;
            case Key::KP_0:                 return SDLK_KP_0;
            case Key::KP_1:                 return SDLK_KP_1;
            case Key::KP_2:                 return SDLK_KP_2;
            case Key::KP_3:                 return SDLK_KP_3;
            case Key::KP_4:                 return SDLK_KP_4;
            case Key::KP_5:                 return SDLK_KP_5;
            case Key::KP_6:                 return SDLK_KP_6;
            case Key::KP_7:                 return SDLK_KP_7;
            case Key::KP_8:                 return SDLK_KP_8;
            case Key::KP_9:                 return SDLK_KP_9;
            case Key::KP_DIVIDE:            return SDLK_KP_DIVIDE;
            case Key::KP_MULTIPLY:          return SDLK_KP_MULTIPLY;
            case Key::KP_MINUS:             return SDLK_KP_MINUS;
            case Key::KP_PLUS:              return SDLK_KP_PLUS;
            case Key::KP_ENTER:             return SDLK_KP_ENTER;
            case Key::KP_PERIOD:            return SDLK_KP_PERIOD;
            case Key::VOLUMEUP:             return SDLK_VOLUMEUP;
            case Key::VOLUMEDOWN:           return SDLK_VOLUMEDOWN;
            case Key::MUTE:                 return SDLK_MUTE;
            case Key::MEDIA_PLAY:           return SDLK_MEDIA_PLAY;
            case Key::MEDIA_PAUSE:          return SDLK_MEDIA_PAUSE;
            case Key::MEDIA_PLAY_PAUSE:     return SDLK_MEDIA_PLAY_PAUSE;
            case Key::MEDIA_STOP:           return SDLK_MEDIA_STOP;
            case Key::MEDIA_NEXT_TRACK:     return SDLK_MEDIA_NEXT_TRACK;
            case Key::MEDIA_PREVIOUS_TRACK: return SDLK_MEDIA_PREVIOUS_TRACK;
            case Key::BROWSER_BACK:         return SDLK_AC_BACK;
            case Key::BROWSER_FORWARD:      return SDLK_AC_FORWARD;
            case Key::BROWSER_HOME:         return SDLK_AC_HOME;
            case Key::BROWSER_REFRESH:      return SDLK_AC_REFRESH;
            case Key::BROWSER_SEARCH:       return SDLK_AC_SEARCH;
            default:                                  return SDLK_UNKNOWN;
        }
    }

    Keyboard::Keyboard()
    {
        event_slot = on_event([this] (const SDL_Event& event) {
            switch (event.type)
            {
                case SDL_EVENT_KEY_DOWN:
                    if (event.key.repeat == false)
                    {
                        key_down_signal.emit(to_mod(event.key.mod), to_key(event.key.key));
                    }
                    break;
                case SDL_EVENT_KEY_UP:
                    key_up_signal.emit(to_mod(event.key.mod), to_key(event.key.key));
                    break;
                default:
                    // not for me
            }
        });
    }

    Keyboard::~Keyboard() = default;

    bool Keyboard::is_pressed(Key key) const
    {
        auto code = to_sdlk(key);
        if (code == SDLK_UNKNOWN)
        {
            return false;
        }

        auto scan = SDL_GetScancodeFromKey(code, nullptr);
        if (scan == SDL_SCANCODE_UNKNOWN)
        {
            return false;
        }

        return SDL_GetKeyboardState(nullptr)[scan];
    }

    rsig::connection Keyboard::on_key_down(const std::function<void (KeyMod, Key)>& handler)
    {
        return key_down_signal.connect(handler);
    }

    rsig::connection Keyboard::on_key_up(const std::function<void (KeyMod, Key)>& handler)
    {
        return key_up_signal.connect(handler);
    }
}
