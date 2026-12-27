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
#include <pkzo/Keyboard.h>
#include <pkzo/events.h>

#include <utility>
#include <vector>

using namespace magic_enum::iostream_operators;
using namespace magic_enum::bitwise_operators;

using KeyEvent = std::pair<pkzo::KeyMod, pkzo::Key>;

struct KeyMapping
{
    SDL_Keycode code;
    pkzo::Key key;
};

constexpr KeyMapping key_mappings[] =
{
    { SDLK_A,                         pkzo::Key::A                      },
    { SDLK_B,                         pkzo::Key::B                      },
    { SDLK_C,                         pkzo::Key::C                      },
    { SDLK_D,                         pkzo::Key::D                      },
    { SDLK_E,                         pkzo::Key::E                      },
    { SDLK_F,                         pkzo::Key::F                      },
    { SDLK_G,                         pkzo::Key::G                      },
    { SDLK_H,                         pkzo::Key::H                      },
    { SDLK_I,                         pkzo::Key::I                      },
    { SDLK_J,                         pkzo::Key::J                      },
    { SDLK_K,                         pkzo::Key::K                      },
    { SDLK_L,                         pkzo::Key::L                      },
    { SDLK_M,                         pkzo::Key::M                      },
    { SDLK_N,                         pkzo::Key::N                      },
    { SDLK_O,                         pkzo::Key::O                      },
    { SDLK_P,                         pkzo::Key::P                      },
    { SDLK_Q,                         pkzo::Key::Q                      },
    { SDLK_R,                         pkzo::Key::R                      },
    { SDLK_S,                         pkzo::Key::S                      },
    { SDLK_T,                         pkzo::Key::T                      },
    { SDLK_U,                         pkzo::Key::U                      },
    { SDLK_V,                         pkzo::Key::V                      },
    { SDLK_W,                         pkzo::Key::W                      },
    { SDLK_X,                         pkzo::Key::X                      },
    { SDLK_Y,                         pkzo::Key::Y                      },
    { SDLK_Z,                         pkzo::Key::Z                      },
    { SDLK_0,                         pkzo::Key::ZERO                   },
    { SDLK_1,                         pkzo::Key::ONE                    },
    { SDLK_2,                         pkzo::Key::TWO                    },
    { SDLK_3,                         pkzo::Key::THREE                  },
    { SDLK_4,                         pkzo::Key::FOUR                   },
    { SDLK_5,                         pkzo::Key::FIVE                   },
    { SDLK_6,                         pkzo::Key::SIX                    },
    { SDLK_7,                         pkzo::Key::SEVEN                  },
    { SDLK_8,                         pkzo::Key::EIGHT                  },
    { SDLK_9,                         pkzo::Key::NINE                   },
    { SDLK_GRAVE,                     pkzo::Key::GRAVE                  },
    { SDLK_MINUS,                     pkzo::Key::MINUS                  },
    { SDLK_EQUALS,                    pkzo::Key::EQUALS                 },
    { SDLK_LEFTBRACKET,               pkzo::Key::LEFTBRACKET            },
    { SDLK_RIGHTBRACKET,              pkzo::Key::RIGHTBRACKET           },
    { SDLK_BACKSLASH,                 pkzo::Key::BACKSLASH              },
    { SDLK_SEMICOLON,                 pkzo::Key::SEMICOLON              },
    { SDLK_APOSTROPHE,                pkzo::Key::APOSTROPHE             },
    { SDLK_COMMA,                     pkzo::Key::COMMA                  },
    { SDLK_PERIOD,                    pkzo::Key::PERIOD                 },
    { SDLK_SLASH,                     pkzo::Key::SLASH                  },
    { SDLK_EXCLAIM,                   pkzo::Key::EXCLAIM                },
    { SDLK_QUESTION,                  pkzo::Key::QUESTION               },
    { SDLK_AT,                        pkzo::Key::AT                     },
    { SDLK_HASH,                      pkzo::Key::HASH                   },
    { SDLK_DOLLAR,                    pkzo::Key::DOLLAR                 },
    { SDLK_PERCENT,                   pkzo::Key::PERCENT                },
    { SDLK_CARET,                     pkzo::Key::CARET                  },
    { SDLK_AMPERSAND,                 pkzo::Key::AMPERSAND              },
    { SDLK_ASTERISK,                  pkzo::Key::ASTERISK               },
    { SDLK_LEFTPAREN,                 pkzo::Key::LEFTPAREN              },
    { SDLK_RIGHTPAREN,                pkzo::Key::RIGHTPAREN             },
    { SDLK_UNDERSCORE,                pkzo::Key::UNDERSCORE             },
    { SDLK_PLUS,                      pkzo::Key::PLUS                   },
    { SDLK_LEFTBRACE,                 pkzo::Key::LEFTBRACE              },
    { SDLK_RIGHTBRACE,                pkzo::Key::RIGHTBRACE             },
    { SDLK_PIPE,                      pkzo::Key::PIPE                   },
    { SDLK_COLON,                     pkzo::Key::COLON                  },
    { SDLK_DBLAPOSTROPHE,             pkzo::Key::QUOTE                  },
    { SDLK_LESS,                      pkzo::Key::LESS                   },
    { SDLK_GREATER,                   pkzo::Key::GREATER                },
    { SDLK_TILDE,                     pkzo::Key::TILDE                  },
    { SDLK_RETURN,                    pkzo::Key::ENTER                  },
    { SDLK_ESCAPE,                    pkzo::Key::ESCAPE                 },
    { SDLK_TAB,                       pkzo::Key::TAB                    },
    { SDLK_CAPSLOCK,                  pkzo::Key::CAPSLOCK               },
    { SDLK_SPACE,                     pkzo::Key::SPACE                  },
    { SDLK_BACKSPACE,                 pkzo::Key::BACKSPACE              },
    { SDLK_LSHIFT,                    pkzo::Key::LSHIFT                 },
    { SDLK_RSHIFT,                    pkzo::Key::RSHIFT                 },
    { SDLK_LCTRL,                     pkzo::Key::LCTRL                  },
    { SDLK_RCTRL,                     pkzo::Key::RCTRL                  },
    { SDLK_LALT,                      pkzo::Key::LALT                   },
    { SDLK_RALT,                      pkzo::Key::RALT                   },
    { SDLK_LGUI,                      pkzo::Key::LSUPER                 },
    { SDLK_RGUI,                      pkzo::Key::RSUPER                 },
    { SDLK_APPLICATION,               pkzo::Key::MENU                   },
    { SDLK_F1,                        pkzo::Key::F1                     },
    { SDLK_F2,                        pkzo::Key::F2                     },
    { SDLK_F3,                        pkzo::Key::F3                     },
    { SDLK_F4,                        pkzo::Key::F4                     },
    { SDLK_F5,                        pkzo::Key::F5                     },
    { SDLK_F6,                        pkzo::Key::F6                     },
    { SDLK_F7,                        pkzo::Key::F7                     },
    { SDLK_F8,                        pkzo::Key::F8                     },
    { SDLK_F9,                        pkzo::Key::F9                     },
    { SDLK_F10,                       pkzo::Key::F10                    },
    { SDLK_F11,                       pkzo::Key::F11                    },
    { SDLK_F12,                       pkzo::Key::F12                    },
    { SDLK_PRINTSCREEN,               pkzo::Key::PRINTSCREEN            },
    { SDLK_SCROLLLOCK,                pkzo::Key::SCROLLLOCK             },
    { SDLK_PAUSE,                     pkzo::Key::PAUSE                  },
    { SDLK_INSERT,                    pkzo::Key::INSERT                 },
    { SDLK_DELETE,                    pkzo::Key::DELETE                 },
    { SDLK_HOME,                      pkzo::Key::HOME                   },
    { SDLK_END,                       pkzo::Key::END                    },
    { SDLK_PAGEUP,                    pkzo::Key::PAGEUP                 },
    { SDLK_PAGEDOWN,                  pkzo::Key::PAGEDOWN               },
    { SDLK_LEFT,                      pkzo::Key::LEFT                   },
    { SDLK_RIGHT,                     pkzo::Key::RIGHT                  },
    { SDLK_UP,                        pkzo::Key::UP                     },
    { SDLK_DOWN,                      pkzo::Key::DOWN                   },
    { SDLK_NUMLOCKCLEAR,              pkzo::Key::NUMLOCK                },
    { SDLK_KP_0,                      pkzo::Key::KP_0                   },
    { SDLK_KP_1,                      pkzo::Key::KP_1                   },
    { SDLK_KP_2,                      pkzo::Key::KP_2                   },
    { SDLK_KP_3,                      pkzo::Key::KP_3                   },
    { SDLK_KP_4,                      pkzo::Key::KP_4                   },
    { SDLK_KP_5,                      pkzo::Key::KP_5                   },
    { SDLK_KP_6,                      pkzo::Key::KP_6                   },
    { SDLK_KP_7,                      pkzo::Key::KP_7                   },
    { SDLK_KP_8,                      pkzo::Key::KP_8                   },
    { SDLK_KP_9,                      pkzo::Key::KP_9                   },
    { SDLK_KP_DIVIDE,                 pkzo::Key::KP_DIVIDE              },
    { SDLK_KP_MULTIPLY,               pkzo::Key::KP_MULTIPLY            },
    { SDLK_KP_MINUS,                  pkzo::Key::KP_MINUS               },
    { SDLK_KP_PLUS,                   pkzo::Key::KP_PLUS                },
    { SDLK_KP_ENTER,                  pkzo::Key::KP_ENTER               },
    { SDLK_KP_PERIOD,                 pkzo::Key::KP_PERIOD              },
    { SDLK_VOLUMEUP,                  pkzo::Key::VOLUMEUP               },
    { SDLK_VOLUMEDOWN,                pkzo::Key::VOLUMEDOWN             },
    { SDLK_MUTE,                      pkzo::Key::MUTE                   },
    { SDLK_MEDIA_PLAY,                pkzo::Key::MEDIA_PLAY             },
    { SDLK_MEDIA_PAUSE,               pkzo::Key::MEDIA_PAUSE            },
    { SDLK_MEDIA_PLAY_PAUSE,          pkzo::Key::MEDIA_PLAY_PAUSE       },
    { SDLK_MEDIA_STOP,                pkzo::Key::MEDIA_STOP             },
    { SDLK_MEDIA_NEXT_TRACK,          pkzo::Key::MEDIA_NEXT_TRACK       },
    { SDLK_MEDIA_PREVIOUS_TRACK,      pkzo::Key::MEDIA_PREVIOUS_TRACK   },
    { SDLK_AC_BACK,                   pkzo::Key::BROWSER_BACK           },
    { SDLK_AC_FORWARD,                pkzo::Key::BROWSER_FORWARD        },
    { SDLK_AC_HOME,                   pkzo::Key::BROWSER_HOME           },
    { SDLK_AC_REFRESH,                pkzo::Key::BROWSER_REFRESH        },
    { SDLK_AC_SEARCH,                 pkzo::Key::BROWSER_SEARCH         },
};


auto key_event(SDL_EventType type, SDL_Keycode code, SDL_Keymod mod = SDL_KMOD_NONE, SDL_Scancode scan = SDL_SCANCODE_UNKNOWN, bool repeat = false)
{
    auto event = SDL_Event{};
    event.key.type     = type;
    event.key.key      = code;
    event.key.mod      = mod;
    event.key.scancode = scan;
    event.key.down     = type == SDL_EVENT_KEY_DOWN;
    event.key.repeat   = repeat;
    return event;
}

TEST(Keyboard, key_down_and_up)
{
    pkzo::Keyboard keyboard;

    auto down      = std::vector<KeyEvent>{};
    auto up        = std::vector<KeyEvent>{};
    auto down_slot = rsig::slot{};
    auto up_slot   = rsig::slot{};

    down_slot = keyboard.on_key_down([&] (auto mod, auto key) {
        down.emplace_back(mod, key);
    });
    up_slot = keyboard.on_key_up([&] (auto mod, auto key) {
        up.emplace_back(mod, key);
    });

    auto press = key_event(SDL_EVENT_KEY_DOWN, SDLK_A, SDL_KMOD_LCTRL);
    ASSERT_TRUE(SDL_PushEvent(&press)) << SDL_GetError();
    EXPECT_TRUE(down.empty());
    EXPECT_TRUE(up.empty());

    pkzo::route_events();
    EXPECT_EQ(down, (std::vector<KeyEvent>{{pkzo::KeyMod::CTRL, pkzo::Key::A}}));
    EXPECT_TRUE(up.empty());

    auto release = key_event(SDL_EVENT_KEY_UP, SDLK_A);
    ASSERT_TRUE(SDL_PushEvent(&release)) << SDL_GetError();
    pkzo::route_events();
    EXPECT_EQ(down, (std::vector<KeyEvent>{{pkzo::KeyMod::CTRL, pkzo::Key::A}}));
    EXPECT_EQ(up,   (std::vector<KeyEvent>{{pkzo::KeyMod::NONE, pkzo::Key::A}}));

    pkzo::route_events();
    EXPECT_EQ(down.size(), 1u);
    EXPECT_EQ(up.size(), 1u);
}

TEST(Keyboard, all_key_mappings)
{
    pkzo::Keyboard keyboard;

    auto down      = std::vector<KeyEvent>{};
    auto up        = std::vector<KeyEvent>{};
    auto down_slot = rsig::slot{};
    auto up_slot   = rsig::slot{};

    down_slot = keyboard.on_key_down([&] (auto mod, auto key) {
        down.emplace_back(mod, key);
    });
    up_slot = keyboard.on_key_up([&] (auto mod, auto key) {
        up.emplace_back(mod, key);
    });

    for (auto [code, key] : key_mappings)
    {
        SCOPED_TRACE(code);
        down.clear();
        up.clear();

        auto press   = key_event(SDL_EVENT_KEY_DOWN, code);
        auto release = key_event(SDL_EVENT_KEY_UP, code);
        ASSERT_TRUE(SDL_PushEvent(&press))   << SDL_GetError();
        ASSERT_TRUE(SDL_PushEvent(&release)) << SDL_GetError();
        pkzo::route_events();

        auto expected = std::vector<KeyEvent>{{pkzo::KeyMod::NONE, key}};
        EXPECT_EQ(down, expected);
        EXPECT_EQ(up, expected);
    }
}

TEST(Keyboard, NormalizedAndUnknownKeys)
{
    pkzo::Keyboard keyboard;

    constexpr KeyMapping cases[] =
    {
        { SDLK_MENU,       pkzo::Key::MENU },
        { SDLK_KP_COMMA,   pkzo::Key::KP_PERIOD },
        { SDLK_UNKNOWN,    pkzo::Key::UNKNOWN },
        { SDLK_F24,        pkzo::Key::UNKNOWN },
        { SDLK_PLUSMINUS,  pkzo::Key::UNKNOWN }
    };

    auto observed = std::vector<pkzo::Key>{};
    auto slot = rsig::slot{};
    slot = keyboard.on_key_down([&] (auto, auto key) {
        observed.push_back(key);
    });

    auto expected = std::vector<pkzo::Key>{};
    for (auto [code, key] : cases)
    {
        auto event = key_event(SDL_EVENT_KEY_DOWN, code);
        ASSERT_TRUE(SDL_PushEvent(&event)) << SDL_GetError();
        expected.push_back(key);
    }

    pkzo::route_events();
    EXPECT_EQ(observed, expected);
}

TEST(Keyboard, UsesLogicalKeyRatherThanScancode)
{
    pkzo::Keyboard keyboard;

    auto observed = std::vector<pkzo::Key>{};
    auto slot = rsig::slot{};
    slot = keyboard.on_key_down([&] (auto, auto key) {
        observed.push_back(key);
    });

    auto event = key_event(SDL_EVENT_KEY_DOWN, SDLK_Z, SDL_KMOD_NONE, SDL_SCANCODE_Y);
    ASSERT_TRUE(SDL_PushEvent(&event)) << SDL_GetError();
    pkzo::route_events();

    EXPECT_EQ(observed, (std::vector<pkzo::Key>{pkzo::Key::Z}));
}

TEST(Keyboard, modifiers)
{
    pkzo::Keyboard keyboard;

    struct ModifierMapping
    {
        SDL_Keymod sdl;
        pkzo::KeyMod mod;
    };

    const ModifierMapping cases[] =
    {
        { SDL_KMOD_NONE,   pkzo::KeyMod::NONE },
        { SDL_KMOD_LSHIFT, pkzo::KeyMod::SHIFT },
        { SDL_KMOD_RSHIFT, pkzo::KeyMod::SHIFT },
        { SDL_KMOD_SHIFT,  pkzo::KeyMod::SHIFT },
        { SDL_KMOD_LCTRL,  pkzo::KeyMod::CTRL },
        { SDL_KMOD_RCTRL,  pkzo::KeyMod::CTRL },
        { SDL_KMOD_CTRL,   pkzo::KeyMod::CTRL },
        { SDL_KMOD_LALT,   pkzo::KeyMod::ALT },
        { SDL_KMOD_RALT,   pkzo::KeyMod::ALT },
        { SDL_KMOD_ALT,    pkzo::KeyMod::ALT },
        { SDL_KMOD_LGUI,   pkzo::KeyMod::SUPER },
        { SDL_KMOD_RGUI,   pkzo::KeyMod::SUPER },
        { SDL_KMOD_GUI,    pkzo::KeyMod::SUPER },

        { SDL_KMOD_LCTRL | SDL_KMOD_RSHIFT, pkzo::KeyMod::CTRL | pkzo::KeyMod::SHIFT },
        { SDL_KMOD_RALT | SDL_KMOD_LGUI,    pkzo::KeyMod::ALT | pkzo::KeyMod::SUPER },
        { SDL_KMOD_SHIFT | SDL_KMOD_CTRL | SDL_KMOD_ALT | SDL_KMOD_GUI, pkzo::KeyMod::SHIFT | pkzo::KeyMod::CTRL | pkzo::KeyMod::ALT | pkzo::KeyMod::SUPER },

        { SDL_KMOD_CAPS | SDL_KMOD_NUM | SDL_KMOD_SCROLL, pkzo::KeyMod::NONE },
        { SDL_KMOD_MODE | SDL_KMOD_LEVEL5, pkzo::KeyMod::NONE },
        { SDL_KMOD_LCTRL | SDL_KMOD_CAPS | SDL_KMOD_NUM, pkzo::KeyMod::CTRL }
    };

    auto down = std::vector<KeyEvent>{};
    auto up = std::vector<KeyEvent>{};
    auto down_slot = rsig::slot{};
    auto up_slot = rsig::slot{};

    down_slot = keyboard.on_key_down([&] (auto mod, auto key) {
        down.emplace_back(mod, key);
    });
    up_slot = keyboard.on_key_up([&] (auto mod, auto key) {
        up.emplace_back(mod, key);
    });

    for (auto [sdl, mod] : cases)
    {
        SCOPED_TRACE(sdl);
        down.clear();
        up.clear();

        auto press = key_event(SDL_EVENT_KEY_DOWN, SDLK_A, sdl);
        auto release = key_event(SDL_EVENT_KEY_UP, SDLK_A, sdl);
        ASSERT_TRUE(SDL_PushEvent(&press)) << SDL_GetError();
        ASSERT_TRUE(SDL_PushEvent(&release)) << SDL_GetError();
        pkzo::route_events();

        auto expected = std::vector<KeyEvent>{{mod, pkzo::Key::A}};
        EXPECT_EQ(down, expected);
        EXPECT_EQ(up, expected);
    }
}

TEST(Keyboard, no_repeat)
{
    pkzo::Keyboard keyboard;

    auto calls = 0;
    auto slot = rsig::slot{};
    slot = keyboard.on_key_down([&] (auto mod, auto key) {
        EXPECT_EQ(mod, pkzo::KeyMod::NONE);
        EXPECT_EQ(key, pkzo::Key::A);
        ++calls;
    });

    auto press  = key_event(SDL_EVENT_KEY_DOWN, SDLK_A);
    auto repeat = key_event(SDL_EVENT_KEY_DOWN, SDLK_A, SDL_KMOD_NONE, SDL_SCANCODE_A, true);
    ASSERT_TRUE(SDL_PushEvent(&press))  << SDL_GetError();
    ASSERT_TRUE(SDL_PushEvent(&repeat)) << SDL_GetError();
    pkzo::route_events();

    EXPECT_EQ(calls, 1);
}

TEST(Keyboard, MixedEventsInOrder)
{
    pkzo::Keyboard keyboard;

    auto observed = std::vector<std::pair<bool, pkzo::Key>>{};
    auto down_slot = rsig::slot{};
    auto up_slot = rsig::slot{};

    down_slot = keyboard.on_key_down([&] (auto, auto key) {
        observed.emplace_back(true, key);
    });
    up_slot = keyboard.on_key_up([&] (auto, auto key) {
        observed.emplace_back(false, key);
    });

    auto a_down = key_event(SDL_EVENT_KEY_DOWN, SDLK_A);
    auto b_down = key_event(SDL_EVENT_KEY_DOWN, SDLK_B);
    auto a_up = key_event(SDL_EVENT_KEY_UP, SDLK_A);
    auto b_up = key_event(SDL_EVENT_KEY_UP, SDLK_B);
    auto unrelated = SDL_Event{};
    unrelated.type = SDL_EVENT_MOUSE_MOTION;

    ASSERT_TRUE(SDL_PushEvent(&a_down))    << SDL_GetError();
    ASSERT_TRUE(SDL_PushEvent(&unrelated)) << SDL_GetError();
    ASSERT_TRUE(SDL_PushEvent(&b_down))    << SDL_GetError();
    ASSERT_TRUE(SDL_PushEvent(&a_up))      << SDL_GetError();
    ASSERT_TRUE(SDL_PushEvent(&b_up))      << SDL_GetError();
    pkzo::route_events();

    auto expected = std::vector<std::pair<bool, pkzo::Key>>{
        {true,  pkzo::Key::A},
        {true,  pkzo::Key::B},
        {false, pkzo::Key::A},
        {false, pkzo::Key::B}
    };
    EXPECT_EQ(observed, expected);
}

TEST(Keyboard, PressedStateMatchesSDL)
{
    pkzo::Keyboard keyboard;

    auto state = SDL_GetKeyboardState(nullptr);

    for (auto [code, key] : key_mappings)
    {
        SCOPED_TRACE(code);
        auto scan = SDL_GetScancodeFromKey(code, nullptr);
        auto expected = scan != SDL_SCANCODE_UNKNOWN && state[scan];
        EXPECT_EQ(keyboard.is_pressed(key), expected);
    }
}

TEST(Keyboard, InvalidKeyIsNotPressed)
{
    pkzo::Keyboard keyboard;
    EXPECT_FALSE(keyboard.is_pressed(pkzo::Key::UNKNOWN));
    EXPECT_FALSE(keyboard.is_pressed(static_cast<pkzo::Key>(0xffff)));
}

TEST(Keyboard, PushedKeyEventsDoNotChangeDeviceState)
{
    pkzo::Keyboard keyboard;

    // SDL_PushEvent queues an event without updating the keyboard state.
    auto before = keyboard.is_pressed(pkzo::Key::A);
    auto calls = 0;
    auto slot = rsig::slot{};
    slot = keyboard.on_key_down([&] (auto, auto key) {
        if (key == pkzo::Key::A)
        {
            ++calls;
        }
    });

    auto event = key_event(SDL_EVENT_KEY_DOWN, SDLK_A, SDL_KMOD_NONE, SDL_SCANCODE_A);
    ASSERT_TRUE(SDL_PushEvent(&event)) << SDL_GetError();
    pkzo::route_events();

    EXPECT_EQ(calls, 1);
    EXPECT_EQ(keyboard.is_pressed(pkzo::Key::A), before);
}

