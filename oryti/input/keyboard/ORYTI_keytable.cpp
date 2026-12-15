/*
 *  Copyright (C) 2007-2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "input/keyboard/ORYTI_keytable.h"

#include "input/keyboard/ORYTI_keysym.h"
#include "input/keyboard/ORYTI_vkeys.h"
#include "utils/StringUtils.h"

using namespace ORYTI;
using namespace KEYBOARD;

namespace
{
// The array of ORYTIKEYTABLEs used in ORYTI.
// sym, unicode, ascii, vkey, keyname
// clang-format off
static const ORYTIKEYTABLE ORYTIKeyTable[] = {
    {ORYTIK_BACKSPACE, 0, 0, ORYTIVK_BACK, "backspace"},
    {ORYTIK_TAB, 0, 0, ORYTIVK_TAB, "tab"},
    {ORYTIK_RETURN, 0, 0, ORYTIVK_RETURN, "return"},
    {ORYTIK_ESCAPE, 0, 0, ORYTIVK_ESCAPE, "escape"},
    {0, 0, 0, ORYTIVK_ESCAPE, "esc"} // Allowed abbreviation for "escape"

    // Number keys on the main keyboard
    ,
    {ORYTIK_0, '0', '0', ORYTIVK_0, "zero"},
    {ORYTIK_1, '1', '1', ORYTIVK_1, "one"},
    {ORYTIK_2, '2', '2', ORYTIVK_2, "two"},
    {ORYTIK_3, '3', '3', ORYTIVK_3, "three"},
    {ORYTIK_4, '4', '4', ORYTIVK_4, "four"},
    {ORYTIK_5, '5', '5', ORYTIVK_5, "five"},
    {ORYTIK_6, '6', '6', ORYTIVK_6, "six"},
    {ORYTIK_7, '7', '7', ORYTIVK_7, "seven"},
    {ORYTIK_8, '8', '8', ORYTIVK_8, "eight"},
    {ORYTIK_9, '9', '9', ORYTIVK_9, "nine"}

    // A to Z - note that upper case A-Z don't have a matching name or
    // vkey. Only the lower case a-z are used in key mappings.
    ,
    {ORYTIK_a, 'A', 'A', ORYTIVK_A, NULL},
    {ORYTIK_b, 'B', 'B', ORYTIVK_B, NULL},
    {ORYTIK_c, 'C', 'C', ORYTIVK_C, NULL},
    {ORYTIK_d, 'D', 'D', ORYTIVK_D, NULL},
    {ORYTIK_e, 'E', 'E', ORYTIVK_E, NULL},
    {ORYTIK_f, 'F', 'F', ORYTIVK_F, NULL},
    {ORYTIK_g, 'G', 'G', ORYTIVK_G, NULL},
    {ORYTIK_h, 'H', 'H', ORYTIVK_H, NULL},
    {ORYTIK_i, 'I', 'I', ORYTIVK_I, NULL},
    {ORYTIK_j, 'J', 'J', ORYTIVK_J, NULL},
    {ORYTIK_k, 'K', 'K', ORYTIVK_K, NULL},
    {ORYTIK_l, 'L', 'L', ORYTIVK_L, NULL},
    {ORYTIK_m, 'M', 'M', ORYTIVK_M, NULL},
    {ORYTIK_n, 'N', 'N', ORYTIVK_N, NULL},
    {ORYTIK_o, 'O', 'O', ORYTIVK_O, NULL},
    {ORYTIK_p, 'P', 'P', ORYTIVK_P, NULL},
    {ORYTIK_q, 'Q', 'Q', ORYTIVK_Q, NULL},
    {ORYTIK_r, 'R', 'R', ORYTIVK_R, NULL},
    {ORYTIK_s, 'S', 'S', ORYTIVK_S, NULL},
    {ORYTIK_t, 'T', 'T', ORYTIVK_T, NULL},
    {ORYTIK_u, 'U', 'U', ORYTIVK_U, NULL},
    {ORYTIK_v, 'V', 'V', ORYTIVK_V, NULL},
    {ORYTIK_w, 'W', 'W', ORYTIVK_W, NULL},
    {ORYTIK_x, 'X', 'X', ORYTIVK_X, NULL},
    {ORYTIK_y, 'Y', 'Y', ORYTIVK_Y, NULL},
    {ORYTIK_z, 'Z', 'Z', ORYTIVK_Z, NULL}

    ,
    {ORYTIK_a, 'a', 'a', ORYTIVK_A, "a"},
    {ORYTIK_b, 'b', 'b', ORYTIVK_B, "b"},
    {ORYTIK_c, 'c', 'c', ORYTIVK_C, "c"},
    {ORYTIK_d, 'd', 'd', ORYTIVK_D, "d"},
    {ORYTIK_e, 'e', 'e', ORYTIVK_E, "e"},
    {ORYTIK_f, 'f', 'f', ORYTIVK_F, "f"},
    {ORYTIK_g, 'g', 'g', ORYTIVK_G, "g"},
    {ORYTIK_h, 'h', 'h', ORYTIVK_H, "h"},
    {ORYTIK_i, 'i', 'i', ORYTIVK_I, "i"},
    {ORYTIK_j, 'j', 'j', ORYTIVK_J, "j"},
    {ORYTIK_k, 'k', 'k', ORYTIVK_K, "k"},
    {ORYTIK_l, 'l', 'l', ORYTIVK_L, "l"},
    {ORYTIK_m, 'm', 'm', ORYTIVK_M, "m"},
    {ORYTIK_n, 'n', 'n', ORYTIVK_N, "n"},
    {ORYTIK_o, 'o', 'o', ORYTIVK_O, "o"},
    {ORYTIK_p, 'p', 'p', ORYTIVK_P, "p"},
    {ORYTIK_q, 'q', 'q', ORYTIVK_Q, "q"},
    {ORYTIK_r, 'r', 'r', ORYTIVK_R, "r"},
    {ORYTIK_s, 's', 's', ORYTIVK_S, "s"},
    {ORYTIK_t, 't', 't', ORYTIVK_T, "t"},
    {ORYTIK_u, 'u', 'u', ORYTIVK_U, "u"},
    {ORYTIK_v, 'v', 'v', ORYTIVK_V, "v"},
    {ORYTIK_w, 'w', 'w', ORYTIVK_W, "w"},
    {ORYTIK_x, 'x', 'x', ORYTIVK_X, "x"},
    {ORYTIK_y, 'y', 'y', ORYTIVK_Y, "y"},
    {ORYTIK_z, 'z', 'z', ORYTIVK_Z, "z"}

    // Misc printing characters
    ,
    {ORYTIK_SPACE, ' ', ' ', ORYTIVK_SPACE, "space"},
    {ORYTIK_EXCLAIM, '!', '!', ORYTIVK_EXCLAIM, "exclaim"},
    {ORYTIK_QUOTEDBL, '"', '"', ORYTIVK_QUOTEDBL, "doublequote"},
    {ORYTIK_HASH, '#', '#', ORYTIVK_HASH, "hash"},
    {ORYTIK_DOLLAR, '$', '$', ORYTIVK_DOLLAR, "dollar"},
    {ORYTIK_PERCENT, '%', '%', ORYTIVK_PERCENT, "percent"},
    {ORYTIK_AMPERSAND, '&', '&', ORYTIVK_AMPERSAND, "ampersand"},
    {ORYTIK_QUOTE, '\'', '\'', ORYTIVK_QUOTE, "quote"},
    {ORYTIK_LEFTPAREN, '(', '(', ORYTIVK_LEFTPAREN, "leftbracket"},
    {ORYTIK_RIGHTPAREN, ')', ')', ORYTIVK_RIGHTPAREN, "rightbracket"},
    {ORYTIK_ASTERISK, '*', '*', ORYTIVK_ASTERISK, "asterisk"},
    {ORYTIK_PLUS, '+', '+', ORYTIVK_PLUS, "plus"},
    {ORYTIK_COMMA, ',', ',', ORYTIVK_COMMA, "comma"},
    {ORYTIK_MINUS, '-', '-', ORYTIVK_MINUS, "minus"},
    {ORYTIK_PERIOD, '.', '.', ORYTIVK_PERIOD, "period"},
    {ORYTIK_SLASH, '/', '/', ORYTIVK_SLASH, "forwardslash"}

    ,
    {ORYTIK_COLON, ':', ':', ORYTIVK_COLON, "colon"},
    {ORYTIK_SEMICOLON, ';', ';', ORYTIVK_SEMICOLON, "semicolon"},
    {ORYTIK_LESS, '<', '<', ORYTIVK_LESS, "lessthan"},
    {ORYTIK_EQUALS, '=', '=', ORYTIVK_EQUALS, "equals"},
    {ORYTIK_GREATER, '>', '>', ORYTIVK_GREATER, "greaterthan"},
    {ORYTIK_QUESTION, '?', '?', ORYTIVK_QUESTION, "questionmark"},
    {ORYTIK_AT, '@', '@', ORYTIVK_AT, "at"}

    ,
    {ORYTIK_LEFTBRACKET, '[', '[', ORYTIVK_LEFTBRACKET, "opensquarebracket"},
    {ORYTIK_BACKSLASH, '\\', '\\', ORYTIVK_BACKSLASH, "backslash"},
    {ORYTIK_RIGHTBRACKET, ']', ']', ORYTIVK_RIGHTBRACKET, "closesquarebracket"},
    {ORYTIK_CARET, '^', '^', ORYTIVK_CARET, "caret"},
    {ORYTIK_UNDERSCORE, '_', '_', ORYTIVK_UNDERSCORE, "underline"},
    {ORYTIK_BACKQUOTE, '`', '`', ORYTIVK_BACKQUOTE, "leftquote"}

    ,
    {ORYTIK_LEFTBRACE, '{', '{', ORYTIVK_LEFTBRACE, "openbrace"},
    {ORYTIK_PIPE, '|', '|', ORYTIVK_PIPE, "pipe"},
    {ORYTIK_RIGHTBRACE, '}', '}', ORYTIVK_RIGHTBRACE, "closebrace"},
    {ORYTIK_TILDE, '~', '~', ORYTIVK_TILDE, "tilde"}

    // Numeric keypad
    ,
    {ORYTIK_KP0, '0', '0', ORYTIVK_NUMPAD0, "numpadzero"},
    {ORYTIK_KP1, '1', '1', ORYTIVK_NUMPAD1, "numpadone"},
    {ORYTIK_KP2, '2', '2', ORYTIVK_NUMPAD2, "numpadtwo"},
    {ORYTIK_KP3, '3', '3', ORYTIVK_NUMPAD3, "numpadthree"},
    {ORYTIK_KP4, '4', '4', ORYTIVK_NUMPAD4, "numpadfour"},
    {ORYTIK_KP5, '5', '5', ORYTIVK_NUMPAD5, "numpadfive"},
    {ORYTIK_KP6, '6', '6', ORYTIVK_NUMPAD6, "numpadsix"},
    {ORYTIK_KP7, '7', '7', ORYTIVK_NUMPAD7, "numpadseven"},
    {ORYTIK_KP8, '8', '8', ORYTIVK_NUMPAD8, "numpadeight"},
    {ORYTIK_KP9, '9', '9', ORYTIVK_NUMPAD9, "numpadnine"}

    ,
    {ORYTIK_KP_DIVIDE, '/', '/', ORYTIVK_NUMPADDIVIDE, "numpaddivide"},
    {ORYTIK_KP_MULTIPLY, '*', '*', ORYTIVK_NUMPADTIMES, "numpadtimes"},
    {ORYTIK_KP_MINUS, '-', '-', ORYTIVK_NUMPADMINUS, "numpadminus"},
    {ORYTIK_KP_PLUS, '+', '+', ORYTIVK_NUMPADPLUS, "numpadplus"},
    {ORYTIK_KP_ENTER, 0, 0, ORYTIVK_NUMPADENTER, "enter"},
    {ORYTIK_KP_PERIOD, '.', '.', ORYTIVK_NUMPADPERIOD, "numpadperiod"}

    // Multimedia keys
    ,
    {ORYTIK_BROWSER_BACK, 0, 0, ORYTIVK_BROWSER_BACK, "browser_back"},
    {ORYTIK_BROWSER_FORWARD, 0, 0, ORYTIVK_BROWSER_FORWARD, "browser_forward"},
    {ORYTIK_BROWSER_REFRESH, 0, 0, ORYTIVK_BROWSER_REFRESH, "browser_refresh"},
    {ORYTIK_BROWSER_STOP, 0, 0, ORYTIVK_BROWSER_STOP, "browser_stop"},
    {ORYTIK_BROWSER_SEARCH, 0, 0, ORYTIVK_BROWSER_SEARCH, "browser_search"},
    {ORYTIK_BROWSER_FAVORITES, 0, 0, ORYTIVK_BROWSER_FAVORITES, "browser_favorites"},
    {ORYTIK_BROWSER_HOME, 0, 0, ORYTIVK_BROWSER_HOME, "browser_home"},
    {ORYTIK_VOLUME_MUTE, 0, 0, ORYTIVK_VOLUME_MUTE, "volume_mute"},
    {ORYTIK_VOLUME_DOWN, 0, 0, ORYTIVK_VOLUME_DOWN, "volume_down"},
    {ORYTIK_VOLUME_UP, 0, 0, ORYTIVK_VOLUME_UP, "volume_up"},
    {ORYTIK_MEDIA_NEXT_TRACK, 0, 0, ORYTIVK_MEDIA_NEXT_TRACK, "next_track"},
    {ORYTIK_MEDIA_PREV_TRACK, 0, 0, ORYTIVK_MEDIA_PREV_TRACK, "prev_track"},
    {ORYTIK_MEDIA_STOP, 0, 0, ORYTIVK_MEDIA_STOP, "stop"},
    {ORYTIK_MEDIA_PLAY_PAUSE, 0, 0, ORYTIVK_MEDIA_PLAY_PAUSE, "play_pause"},
    {ORYTIK_MEDIA_REWIND, 0, 0, ORYTIVK_MEDIA_REWIND, "rewind"},
    {ORYTIK_MEDIA_FASTFORWARD, 0, 0, ORYTIVK_MEDIA_FASTFORWARD, "fastforward"},
    {ORYTIK_LAUNCH_MAIL, 0, 0, ORYTIVK_LAUNCH_MAIL, "launch_mail"},
    {ORYTIK_LAUNCH_MEDIA_SELECT, 0, 0, ORYTIVK_LAUNCH_MEDIA_SELECT, "launch_media_select"},
    {ORYTIK_LAUNCH_APP1, 0, 0, ORYTIVK_LAUNCH_APP1, "launch_app1_pc_icon"},
    {ORYTIK_LAUNCH_APP2, 0, 0, ORYTIVK_LAUNCH_APP2, "launch_app2_pc_icon"},
    {ORYTIK_LAUNCH_FILE_BROWSER, 0, 0, ORYTIVK_LAUNCH_FILE_BROWSER, "launch_file_browser"},
    {ORYTIK_LAUNCH_MEDIA_CENTER, 0, 0, ORYTIVK_LAUNCH_MEDIA_CENTER, "launch_media_center"},
    {ORYTIK_PLAY, 0, 0, ORYTIVK_MEDIA_PLAY_PAUSE, "play_pause"},
    {ORYTIK_STOP, 0, 0, ORYTIVK_MEDIA_STOP, "stop"},
    {ORYTIK_REWIND, 0, 0, ORYTIVK_MEDIA_REWIND, "rewind"},
    {ORYTIK_FASTFORWARD, 0, 0, ORYTIVK_MEDIA_FASTFORWARD, "fastforward"},
    {ORYTIK_RECORD, 0, 0, ORYTIVK_MEDIA_RECORD, "record"}

    // Function keys
    ,
    {ORYTIK_F1, 0, 0, ORYTIVK_F1, "f1"},
    {ORYTIK_F2, 0, 0, ORYTIVK_F2, "f2"},
    {ORYTIK_F3, 0, 0, ORYTIVK_F3, "f3"},
    {ORYTIK_F4, 0, 0, ORYTIVK_F4, "f4"},
    {ORYTIK_F5, 0, 0, ORYTIVK_F5, "f5"},
    {ORYTIK_F6, 0, 0, ORYTIVK_F6, "f6"},
    {ORYTIK_F7, 0, 0, ORYTIVK_F7, "f7"},
    {ORYTIK_F8, 0, 0, ORYTIVK_F8, "f8"},
    {ORYTIK_F9, 0, 0, ORYTIVK_F9, "f9"},
    {ORYTIK_F10, 0, 0, ORYTIVK_F10, "f10"},
    {ORYTIK_F11, 0, 0, ORYTIVK_F11, "f11"},
    {ORYTIK_F12, 0, 0, ORYTIVK_F12, "f12"},
    {ORYTIK_F13, 0, 0, ORYTIVK_F13, "f13"},
    {ORYTIK_F14, 0, 0, ORYTIVK_F14, "f14"},
    {ORYTIK_F15, 0, 0, ORYTIVK_F15, "f15"}

    // Misc non-printing keys
    ,
    {ORYTIK_UP, 0, 0, ORYTIVK_UP, "up"},
    {ORYTIK_DOWN, 0, 0, ORYTIVK_DOWN, "down"},
    {ORYTIK_RIGHT, 0, 0, ORYTIVK_RIGHT, "right"},
    {ORYTIK_LEFT, 0, 0, ORYTIVK_LEFT, "left"},
    {ORYTIK_INSERT, 0, 0, ORYTIVK_INSERT, "insert"},
    {ORYTIK_DELETE, 0, 0, ORYTIVK_DELETE, "delete"},
    {ORYTIK_HOME, 0, 0, ORYTIVK_HOME, "home"},
    {ORYTIK_END, 0, 0, ORYTIVK_END, "end"},
    {ORYTIK_PAGEUP, 0, 0, ORYTIVK_PAGEUP, "pageup"},
    {ORYTIK_PAGEDOWN, 0, 0, ORYTIVK_PAGEDOWN, "pagedown"},
    {ORYTIK_NUMLOCK, 0, 0, ORYTIVK_NUMLOCK, "numlock"},
    {ORYTIK_CAPSLOCK, 0, 0, ORYTIVK_CAPSLOCK, "capslock"},
    {ORYTIK_RSHIFT, 0, 0, ORYTIVK_RSHIFT, "rightshift"},
    {ORYTIK_LSHIFT, 0, 0, ORYTIVK_LSHIFT, "leftshift"},
    {ORYTIK_RCTRL, 0, 0, ORYTIVK_RCONTROL, "rightctrl"},
    {ORYTIK_LCTRL, 0, 0, ORYTIVK_LCONTROL, "leftctrl"},
    {ORYTIK_LALT, 0, 0, ORYTIVK_LMENU, "leftalt"},
    {ORYTIK_LSUPER, 0, 0, ORYTIVK_LWIN, "leftwindows"},
    {ORYTIK_RSUPER, 0, 0, ORYTIVK_RWIN, "rightwindows"},
    {ORYTIK_MENU, 0, 0, ORYTIVK_MENU, "menu"},
    {ORYTIK_PAUSE, 0, 0, ORYTIVK_PAUSE, "pause"},
    {ORYTIK_SCROLLOCK, 0, 0, ORYTIVK_SCROLLLOCK, "scrolllock"},
    {ORYTIK_PRINT, 0, 0, ORYTIVK_PRINTSCREEN, "printscreen"},
    {ORYTIK_POWER, 0, 0, ORYTIVK_POWER, "power"},
    {ORYTIK_SLEEP, 0, 0, ORYTIVK_SLEEP, "sleep"},
    {ORYTIK_GUIDE, 0, 0, ORYTIVK_GUIDE, "guide"},
    {ORYTIK_SETTINGS, 0, 0, ORYTIVK_SETTINGS, "settings"},
    {ORYTIK_INFO, 0, 0, ORYTIVK_INFO, "info"},
    {ORYTIK_RED, 0, 0, ORYTIVK_RED, "red"},
    {ORYTIK_GREEN, 0, 0, ORYTIVK_GREEN, "green"},
    {ORYTIK_YELLOW, 0, 0, ORYTIVK_YELLOW, "yellow"},
    {ORYTIK_BLUE, 0, 0, ORYTIVK_BLUE, "blue"},
    {ORYTIK_ZOOM, 0, 0, ORYTIVK_ZOOM, "zoom"},
    {ORYTIK_TEXT, 0, 0, ORYTIVK_TEXT, "text"},
    {ORYTIK_FAVORITES, 0, 0, ORYTIVK_FAVORITES, "favorites"},
    {ORYTIK_HOMEPAGE, 0, 0, ORYTIVK_HOMEPAGE, "homepage"},
    {ORYTIK_CONFIG, 0, 0, ORYTIVK_CONFIG, "config"},
    {ORYTIK_EPG, 0, 0, ORYTIVK_EPG, "epg"},

    /*
     * Numpad extended keypad keys at table end
     *
     * They are appended to the end of this key table to ensure backward
     * compatibility and minimize disruption to existing keycode mappings.
     */

    // Extended keypad key symbols for Num Lock state-specific behaviors, with
    // Num Lock disabled
    {ORYTIK_XKB_KP_HOME, 0, 0, ORYTIVK_HOME, "home"},
    {ORYTIK_XKB_KP_LEFT, 0, 0, ORYTIVK_LEFT, "left"},
    {ORYTIK_XKB_KP_UP, 0, 0, ORYTIVK_UP, "up"},
    {ORYTIK_XKB_KP_RIGHT, 0, 0, ORYTIVK_RIGHT, "right"},
    {ORYTIK_XKB_KP_DOWN, 0, 0, ORYTIVK_DOWN, "down"},
    {ORYTIK_XKB_KP_PAGE_UP, 0, 0, ORYTIVK_PAGEUP, "pageup"},
    {ORYTIK_XKB_KP_PAGE_DOWN, 0, 0, ORYTIVK_PAGEDOWN, "pagedown"},
    {ORYTIK_XKB_KP_END, 0, 0, ORYTIVK_END, "end"},
    {ORYTIK_XKB_KP_BEGIN, 0, 0, ORYTIVK_HOME, "home"},
    {ORYTIK_XKB_KP_INSERT, 0, 0, ORYTIVK_INSERT, "insert"},
    {ORYTIK_XKB_KP_DELETE, 0, 0, ORYTIVK_DELETE, "delete"},

    // Extended keypad key symbols for Num Lock state-specific behaviors, with
    // Num Lock enabled
    {ORYTIK_XKB_KP_DECIMAL, '.', '.', ORYTIVK_NUMPADPERIOD, "numpadperiod"},
    {ORYTIK_XKB_KP0, '0', '0', ORYTIVK_NUMPAD0, "numpadzero"},
    {ORYTIK_XKB_KP1, '1', '1', ORYTIVK_NUMPAD1, "numpadone"},
    {ORYTIK_XKB_KP2, '2', '2', ORYTIVK_NUMPAD2, "numpadtwo"},
    {ORYTIK_XKB_KP3, '3', '3', ORYTIVK_NUMPAD3, "numpadthree"},
    {ORYTIK_XKB_KP4, '4', '4', ORYTIVK_NUMPAD4, "numpadfour"},
    {ORYTIK_XKB_KP5, '5', '5', ORYTIVK_NUMPAD5, "numpadfive"},
    {ORYTIK_XKB_KP6, '6', '6', ORYTIVK_NUMPAD6, "numpadsix"},
    {ORYTIK_XKB_KP7, '7', '7', ORYTIVK_NUMPAD7, "numpadseven"},
    {ORYTIK_XKB_KP8, '8', '8', ORYTIVK_NUMPAD8, "numpadeight"},
    {ORYTIK_XKB_KP9, '9', '9', ORYTIVK_NUMPAD9, "numpadnine"},

    // Extended keypad key symbols for Num Lock state-independent behaviors
    {ORYTIK_XKB_KP_SPACE, ' ', ' ', ORYTIVK_SPACE, "space"},
    {ORYTIK_XKB_KP_TAB, 0, 0, ORYTIVK_TAB, "tab"},
    {ORYTIK_XKB_KP_ENTER, 0, 0, ORYTIVK_NUMPADENTER, "enter"},
    {ORYTIK_XKB_KP_F1, 0, 0, ORYTIVK_F1, "f1"},
    {ORYTIK_XKB_KP_F2, 0, 0, ORYTIVK_F2, "f2"},
    {ORYTIK_XKB_KP_F3, 0, 0, ORYTIVK_F3, "f3"},
    {ORYTIK_XKB_KP_F4, 0, 0, ORYTIVK_F4, "f4"},
    {ORYTIK_XKB_KP_EQUALS, '=', '=', 0, "numpadequals"},
    {ORYTIK_XKB_KP_MULTIPLY, '*', '*', ORYTIVK_NUMPADTIMES, "numpadtimes"},
    {ORYTIK_XKB_KP_ADD, '+', '+', ORYTIVK_NUMPADPLUS, "numpadplus"},
    {ORYTIK_XKB_KP_SEPARATOR, 0, 0, 0, "numpadseparator"},
    {ORYTIK_XKB_KP_SUBTRACT, '-', '-', ORYTIVK_NUMPADMINUS, "numpadminus"},
    {ORYTIK_XKB_KP_DIVIDE, '/', '/', ORYTIVK_NUMPADDIVIDE, "numpaddivide"},
};
// clang-format on

static int ORYTIKeyTableSize = sizeof(ORYTIKeyTable) / sizeof(ORYTIKEYTABLE);
} // namespace

bool KeyTable::LookupName(std::string keyname, ORYTIKEYTABLE* keytable)
{
  // If the name being searched for is empty there will be no match
  if (keyname.empty())
    return false;

  // We need the button name to be in lowercase
  StringUtils::ToLower(keyname);

  // Look up the key name in ORYTIKeyTable
  for (int i = 0; i < ORYTIKeyTableSize; i++)
  {
    if (ORYTIKeyTable[i].keyname)
    {
      if (strcmp(keyname.c_str(), ORYTIKeyTable[i].keyname) == 0)
      {
        *keytable = ORYTIKeyTable[i];
        return true;
      }
    }
  }

  // The name wasn't found
  return false;
}

bool KeyTable::LookupSym(uint16_t sym, ORYTIKEYTABLE* keytable)
{
  // If the sym being searched for is zero there will be no match
  if (sym == 0)
    return false;

  // Look up the sym in ORYTIKeyTable
  for (int i = 0; i < ORYTIKeyTableSize; i++)
  {
    if (sym == ORYTIKeyTable[i].sym)
    {
      *keytable = ORYTIKeyTable[i];
      return true;
    }
  }

  // The name wasn't found
  return false;
}

bool KeyTable::LookupUnicode(uint16_t unicode, ORYTIKEYTABLE* keytable)
{
  // If the unicode being searched for is zero there will be no match
  if (unicode == 0)
    return false;

  // Look up the unicode in ORYTIKeyTable
  for (int i = 0; i < ORYTIKeyTableSize; i++)
  {
    if (unicode == ORYTIKeyTable[i].unicode)
    {
      *keytable = ORYTIKeyTable[i];
      return true;
    }
  }

  // The name wasn't found
  return false;
}

bool KeyTable::LookupSymAndUnicode(uint16_t sym, uint16_t unicode, ORYTIKEYTABLE* keytable)
{
  // If the sym being searched for is zero there will be no match (the
  // unicode can be zero if the sym is non-zero)
  if (sym == 0)
    return false;

  // Look up the sym and unicode in ORYTIKeyTable
  for (int i = 0; i < ORYTIKeyTableSize; i++)
  {
    if (sym == ORYTIKeyTable[i].sym && unicode == ORYTIKeyTable[i].unicode)
    {
      *keytable = ORYTIKeyTable[i];
      return true;
    }
  }

  // The sym and unicode weren't found
  return false;
}

bool KeyTable::LookupVKeyName(uint32_t vkey, ORYTIKEYTABLE* keytable)
{
  // If the vkey being searched for is zero there will be no match
  if (vkey == 0)
    return false;

  // Look up the vkey in ORYTIKeyTable
  for (int i = 0; i < ORYTIKeyTableSize; i++)
  {
    if (vkey == ORYTIKeyTable[i].vkey && ORYTIKeyTable[i].keyname)
    {
      *keytable = ORYTIKeyTable[i];
      return true;
    }
  }

  // The name wasn't found
  return false;
}
