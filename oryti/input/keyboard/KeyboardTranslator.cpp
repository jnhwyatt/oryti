/*
 *  Copyright (C) 2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "KeyboardTranslator.h"

#include <map>
#include <string_view>

using namespace ORYTI;
using namespace KEYBOARD;

namespace
{
static const std::map<std::string_view, ORYTIKey> KeyboardSymbols = {
    {KEY_SYMBOL_BACKSPACE, ORYTIK_BACKSPACE},
    {KEY_SYMBOL_TAB, ORYTIK_TAB},
    {KEY_SYMBOL_CLEAR, ORYTIK_CLEAR},
    {KEY_SYMBOL_ENTER, ORYTIK_RETURN},
    {KEY_SYMBOL_PAUSE, ORYTIK_PAUSE},
    {KEY_SYMBOL_ESCAPE, ORYTIK_ESCAPE},
    {KEY_SYMBOL_SPACE, ORYTIK_SPACE},
    {KEY_SYMBOL_EXCLAIM, ORYTIK_EXCLAIM},
    {KEY_SYMBOL_DOUBLEQUOTE, ORYTIK_QUOTEDBL},
    {KEY_SYMBOL_HASH, ORYTIK_HASH},
    {KEY_SYMBOL_DOLLAR, ORYTIK_DOLLAR},
    {KEY_SYMBOL_AMPERSAND, ORYTIK_AMPERSAND},
    {KEY_SYMBOL_QUOTE, ORYTIK_QUOTE},
    {KEY_SYMBOL_LEFTPAREN, ORYTIK_LEFTPAREN},
    {KEY_SYMBOL_RIGHTPAREN, ORYTIK_RIGHTPAREN},
    {KEY_SYMBOL_ASTERISK, ORYTIK_ASTERISK},
    {KEY_SYMBOL_PLUS, ORYTIK_PLUS},
    {KEY_SYMBOL_COMMA, ORYTIK_COMMA},
    {KEY_SYMBOL_MINUS, ORYTIK_MINUS},
    {KEY_SYMBOL_PERIOD, ORYTIK_PERIOD},
    {KEY_SYMBOL_SLASH, ORYTIK_SLASH},
    {KEY_SYMBOL_0, ORYTIK_0},
    {KEY_SYMBOL_1, ORYTIK_1},
    {KEY_SYMBOL_2, ORYTIK_2},
    {KEY_SYMBOL_3, ORYTIK_3},
    {KEY_SYMBOL_4, ORYTIK_4},
    {KEY_SYMBOL_5, ORYTIK_5},
    {KEY_SYMBOL_6, ORYTIK_6},
    {KEY_SYMBOL_7, ORYTIK_7},
    {KEY_SYMBOL_8, ORYTIK_8},
    {KEY_SYMBOL_9, ORYTIK_9},
    {KEY_SYMBOL_COLON, ORYTIK_COLON},
    {KEY_SYMBOL_SEMICOLON, ORYTIK_SEMICOLON},
    {KEY_SYMBOL_LESS, ORYTIK_LESS},
    {KEY_SYMBOL_EQUALS, ORYTIK_EQUALS},
    {KEY_SYMBOL_GREATER, ORYTIK_GREATER},
    {KEY_SYMBOL_QUESTION, ORYTIK_QUESTION},
    {KEY_SYMBOL_AT, ORYTIK_AT},
    {KEY_SYMBOL_LEFTBRACKET, ORYTIK_LEFTBRACKET},
    {KEY_SYMBOL_BACKSLASH, ORYTIK_BACKSLASH},
    {KEY_SYMBOL_RIGHTBRACKET, ORYTIK_RIGHTBRACKET},
    {KEY_SYMBOL_CARET, ORYTIK_CARET},
    {KEY_SYMBOL_UNDERSCORE, ORYTIK_UNDERSCORE},
    {KEY_SYMBOL_GRAVE, ORYTIK_BACKQUOTE},
    {KEY_SYMBOL_A, ORYTIK_a},
    {KEY_SYMBOL_B, ORYTIK_b},
    {KEY_SYMBOL_C, ORYTIK_c},
    {KEY_SYMBOL_D, ORYTIK_d},
    {KEY_SYMBOL_E, ORYTIK_e},
    {KEY_SYMBOL_F, ORYTIK_f},
    {KEY_SYMBOL_G, ORYTIK_g},
    {KEY_SYMBOL_H, ORYTIK_h},
    {KEY_SYMBOL_I, ORYTIK_i},
    {KEY_SYMBOL_J, ORYTIK_j},
    {KEY_SYMBOL_K, ORYTIK_k},
    {KEY_SYMBOL_L, ORYTIK_l},
    {KEY_SYMBOL_M, ORYTIK_m},
    {KEY_SYMBOL_N, ORYTIK_n},
    {KEY_SYMBOL_O, ORYTIK_o},
    {KEY_SYMBOL_P, ORYTIK_p},
    {KEY_SYMBOL_Q, ORYTIK_q},
    {KEY_SYMBOL_R, ORYTIK_r},
    {KEY_SYMBOL_S, ORYTIK_s},
    {KEY_SYMBOL_T, ORYTIK_t},
    {KEY_SYMBOL_U, ORYTIK_u},
    {KEY_SYMBOL_V, ORYTIK_v},
    {KEY_SYMBOL_W, ORYTIK_w},
    {KEY_SYMBOL_X, ORYTIK_x},
    {KEY_SYMBOL_Y, ORYTIK_y},
    {KEY_SYMBOL_Z, ORYTIK_z},
    {KEY_SYMBOL_LEFTBRACE, ORYTIK_LEFTBRACE},
    {KEY_SYMBOL_BAR, ORYTIK_PIPE},
    {KEY_SYMBOL_RIGHTBRACE, ORYTIK_RIGHTBRACE},
    {KEY_SYMBOL_TILDE, ORYTIK_TILDE},
    {KEY_SYMBOL_DELETE, ORYTIK_DELETE},
    {KEY_SYMBOL_KP0, ORYTIK_KP0},
    {KEY_SYMBOL_KP1, ORYTIK_KP1},
    {KEY_SYMBOL_KP2, ORYTIK_KP2},
    {KEY_SYMBOL_KP3, ORYTIK_KP3},
    {KEY_SYMBOL_KP4, ORYTIK_KP4},
    {KEY_SYMBOL_KP5, ORYTIK_KP5},
    {KEY_SYMBOL_KP6, ORYTIK_KP6},
    {KEY_SYMBOL_KP7, ORYTIK_KP7},
    {KEY_SYMBOL_KP8, ORYTIK_KP8},
    {KEY_SYMBOL_KP9, ORYTIK_KP9},
    {KEY_SYMBOL_KPPERIOD, ORYTIK_KP_PERIOD},
    {KEY_SYMBOL_KPDIVIDE, ORYTIK_KP_DIVIDE},
    {KEY_SYMBOL_KPMULTIPLY, ORYTIK_KP_MULTIPLY},
    {KEY_SYMBOL_KPMINUS, ORYTIK_KP_MINUS},
    {KEY_SYMBOL_KPPLUS, ORYTIK_KP_PLUS},
    {KEY_SYMBOL_KPENTER, ORYTIK_KP_ENTER},
    {KEY_SYMBOL_KPEQUALS, ORYTIK_KP_EQUALS},
    {KEY_SYMBOL_UP, ORYTIK_UP},
    {KEY_SYMBOL_DOWN, ORYTIK_DOWN},
    {KEY_SYMBOL_RIGHT, ORYTIK_RIGHT},
    {KEY_SYMBOL_LEFT, ORYTIK_LEFT},
    {KEY_SYMBOL_INSERT, ORYTIK_INSERT},
    {KEY_SYMBOL_HOME, ORYTIK_HOME},
    {KEY_SYMBOL_END, ORYTIK_END},
    {KEY_SYMBOL_PAGEUP, ORYTIK_PAGEUP},
    {KEY_SYMBOL_PAGEDOWN, ORYTIK_PAGEDOWN},
    {KEY_SYMBOL_F1, ORYTIK_F1},
    {KEY_SYMBOL_F2, ORYTIK_F2},
    {KEY_SYMBOL_F3, ORYTIK_F3},
    {KEY_SYMBOL_F4, ORYTIK_F4},
    {KEY_SYMBOL_F5, ORYTIK_F5},
    {KEY_SYMBOL_F6, ORYTIK_F6},
    {KEY_SYMBOL_F7, ORYTIK_F7},
    {KEY_SYMBOL_F8, ORYTIK_F8},
    {KEY_SYMBOL_F9, ORYTIK_F9},
    {KEY_SYMBOL_F10, ORYTIK_F10},
    {KEY_SYMBOL_F11, ORYTIK_F11},
    {KEY_SYMBOL_F12, ORYTIK_F12},
    {KEY_SYMBOL_F13, ORYTIK_F13},
    {KEY_SYMBOL_F14, ORYTIK_F14},
    {KEY_SYMBOL_F15, ORYTIK_F15},
    {KEY_SYMBOL_NUMLOCK, ORYTIK_NUMLOCK},
    {KEY_SYMBOL_CAPSLOCK, ORYTIK_CAPSLOCK},
    {KEY_SYMBOL_SCROLLLOCK, ORYTIK_SCROLLOCK},
    {KEY_SYMBOL_LEFTSHIFT, ORYTIK_LSHIFT},
    {KEY_SYMBOL_RIGHTSHIFT, ORYTIK_RSHIFT},
    {KEY_SYMBOL_LEFTCTRL, ORYTIK_LCTRL},
    {KEY_SYMBOL_RIGHTCTRL, ORYTIK_RCTRL},
    {KEY_SYMBOL_LEFTALT, ORYTIK_LALT},
    {KEY_SYMBOL_RIGHTALT, ORYTIK_RALT},
    {KEY_SYMBOL_LEFTMETA, ORYTIK_LMETA},
    {KEY_SYMBOL_RIGHTMETA, ORYTIK_RMETA},
    {KEY_SYMBOL_LEFTSUPER, ORYTIK_LSUPER},
    {KEY_SYMBOL_RIGHTSUPER, ORYTIK_RSUPER},
    {KEY_SYMBOL_MODE, ORYTIK_MODE},
    {KEY_SYMBOL_COMPOSE, ORYTIK_COMPOSE},
    {KEY_SYMBOL_HELP, ORYTIK_HELP},
    {KEY_SYMBOL_PRINTSCREEN, ORYTIK_PRINT},
    {KEY_SYMBOL_SYSREQ, ORYTIK_SYSREQ},
    {KEY_SYMBOL_BREAK, ORYTIK_BREAK},
    {KEY_SYMBOL_MENU, ORYTIK_MENU},
    {KEY_SYMBOL_POWER, ORYTIK_POWER},
    {KEY_SYMBOL_EURO, ORYTIK_EURO},
    {KEY_SYMBOL_UNDO, ORYTIK_UNDO},
    {KEY_SYMBOL_OEM102, ORYTIK_OEM_102},
};
} // namespace

ORYTIKey CKeyboardTranslator::TranslateKeysym(const SymbolName& symbolName)
{
  const auto it = KeyboardSymbols.find(symbolName);
  if (it != KeyboardSymbols.end())
    return it->second;

  return ORYTIK_UNKNOWN;
}

const char* CKeyboardTranslator::TranslateKeycode(ORYTIKey keycode)
{
  switch (keycode)
  {
    case ORYTIK_BACKSPACE:
      return KEY_SYMBOL_BACKSPACE;
    case ORYTIK_TAB:
    case ORYTIK_XKB_KP_TAB:
      return KEY_SYMBOL_TAB;
    case ORYTIK_CLEAR:
      return KEY_SYMBOL_CLEAR;
    case ORYTIK_RETURN:
      return KEY_SYMBOL_ENTER;
    case ORYTIK_PAUSE:
      return KEY_SYMBOL_PAUSE;
    case ORYTIK_ESCAPE:
      return KEY_SYMBOL_ESCAPE;
    case ORYTIK_SPACE:
    case ORYTIK_XKB_KP_SPACE:
      return KEY_SYMBOL_SPACE;
    case ORYTIK_EXCLAIM:
      return KEY_SYMBOL_EXCLAIM;
    case ORYTIK_QUOTEDBL:
      return KEY_SYMBOL_DOUBLEQUOTE;
    case ORYTIK_HASH:
      return KEY_SYMBOL_HASH;
    case ORYTIK_DOLLAR:
      return KEY_SYMBOL_DOLLAR;
    case ORYTIK_AMPERSAND:
      return KEY_SYMBOL_AMPERSAND;
    case ORYTIK_QUOTE:
      return KEY_SYMBOL_QUOTE;
    case ORYTIK_LEFTPAREN:
      return KEY_SYMBOL_LEFTPAREN;
    case ORYTIK_RIGHTPAREN:
      return KEY_SYMBOL_RIGHTPAREN;
    case ORYTIK_ASTERISK:
      return KEY_SYMBOL_ASTERISK;
    case ORYTIK_PLUS:
      return KEY_SYMBOL_PLUS;
    case ORYTIK_COMMA:
      return KEY_SYMBOL_COMMA;
    case ORYTIK_MINUS:
      return KEY_SYMBOL_MINUS;
    case ORYTIK_PERIOD:
      return KEY_SYMBOL_PERIOD;
    case ORYTIK_SLASH:
      return KEY_SYMBOL_SLASH;
    case ORYTIK_0:
      return KEY_SYMBOL_0;
    case ORYTIK_1:
      return KEY_SYMBOL_1;
    case ORYTIK_2:
      return KEY_SYMBOL_2;
    case ORYTIK_3:
      return KEY_SYMBOL_3;
    case ORYTIK_4:
      return KEY_SYMBOL_4;
    case ORYTIK_5:
      return KEY_SYMBOL_5;
    case ORYTIK_6:
      return KEY_SYMBOL_6;
    case ORYTIK_7:
      return KEY_SYMBOL_7;
    case ORYTIK_8:
      return KEY_SYMBOL_8;
    case ORYTIK_9:
      return KEY_SYMBOL_9;
    case ORYTIK_COLON:
      return KEY_SYMBOL_COLON;
    case ORYTIK_SEMICOLON:
      return KEY_SYMBOL_SEMICOLON;
    case ORYTIK_LESS:
      return KEY_SYMBOL_LESS;
    case ORYTIK_EQUALS:
      return KEY_SYMBOL_EQUALS;
    case ORYTIK_GREATER:
      return KEY_SYMBOL_GREATER;
    case ORYTIK_QUESTION:
      return KEY_SYMBOL_QUESTION;
    case ORYTIK_AT:
      return KEY_SYMBOL_AT;
    case ORYTIK_LEFTBRACKET:
      return KEY_SYMBOL_LEFTBRACKET;
    case ORYTIK_BACKSLASH:
      return KEY_SYMBOL_BACKSLASH;
    case ORYTIK_RIGHTBRACKET:
      return KEY_SYMBOL_RIGHTBRACKET;
    case ORYTIK_CARET:
      return KEY_SYMBOL_CARET;
    case ORYTIK_UNDERSCORE:
      return KEY_SYMBOL_UNDERSCORE;
    case ORYTIK_BACKQUOTE:
      return KEY_SYMBOL_GRAVE;
    case ORYTIK_a:
      return KEY_SYMBOL_A;
    case ORYTIK_b:
      return KEY_SYMBOL_B;
    case ORYTIK_c:
      return KEY_SYMBOL_C;
    case ORYTIK_d:
      return KEY_SYMBOL_D;
    case ORYTIK_e:
      return KEY_SYMBOL_E;
    case ORYTIK_f:
      return KEY_SYMBOL_F;
    case ORYTIK_g:
      return KEY_SYMBOL_G;
    case ORYTIK_h:
      return KEY_SYMBOL_H;
    case ORYTIK_i:
      return KEY_SYMBOL_I;
    case ORYTIK_j:
      return KEY_SYMBOL_J;
    case ORYTIK_k:
      return KEY_SYMBOL_K;
    case ORYTIK_l:
      return KEY_SYMBOL_L;
    case ORYTIK_m:
      return KEY_SYMBOL_M;
    case ORYTIK_n:
      return KEY_SYMBOL_N;
    case ORYTIK_o:
      return KEY_SYMBOL_O;
    case ORYTIK_p:
      return KEY_SYMBOL_P;
    case ORYTIK_q:
      return KEY_SYMBOL_Q;
    case ORYTIK_r:
      return KEY_SYMBOL_R;
    case ORYTIK_s:
      return KEY_SYMBOL_S;
    case ORYTIK_t:
      return KEY_SYMBOL_T;
    case ORYTIK_u:
      return KEY_SYMBOL_U;
    case ORYTIK_v:
      return KEY_SYMBOL_V;
    case ORYTIK_w:
      return KEY_SYMBOL_W;
    case ORYTIK_x:
      return KEY_SYMBOL_X;
    case ORYTIK_y:
      return KEY_SYMBOL_Y;
    case ORYTIK_z:
      return KEY_SYMBOL_Z;
    case ORYTIK_LEFTBRACE:
      return KEY_SYMBOL_LEFTBRACE;
    case ORYTIK_PIPE:
      return KEY_SYMBOL_BAR;
    case ORYTIK_RIGHTBRACE:
      return KEY_SYMBOL_RIGHTBRACE;
    case ORYTIK_TILDE:
      return KEY_SYMBOL_TILDE;
    case ORYTIK_DELETE:
      return KEY_SYMBOL_DELETE;
    case ORYTIK_KP0:
    case ORYTIK_XKB_KP_INSERT: // numlock disabled
    case ORYTIK_XKB_KP0: // numlock enabled
      return KEY_SYMBOL_KP0;
    case ORYTIK_KP1:
    case ORYTIK_XKB_KP_END: // numlock disabled
    case ORYTIK_XKB_KP1: // numlock enabled
      return KEY_SYMBOL_KP1;
    case ORYTIK_KP2:
    case ORYTIK_XKB_KP_DOWN: // numlock disabled
    case ORYTIK_XKB_KP2: // numlock enabled
      return KEY_SYMBOL_KP2;
    case ORYTIK_KP3:
    case ORYTIK_XKB_KP_PAGE_DOWN: // numlock disabled
    case ORYTIK_XKB_KP3: // numlock enabled
      return KEY_SYMBOL_KP3;
    case ORYTIK_KP4:
    case ORYTIK_XKB_KP_LEFT: // numlock disabled
    case ORYTIK_XKB_KP4: // numlock enabled
      return KEY_SYMBOL_KP4;
    case ORYTIK_KP5:
    case ORYTIK_XKB_KP_BEGIN: // numlock disabled
    case ORYTIK_XKB_KP5: // numlock enabled
      return KEY_SYMBOL_KP5;
    case ORYTIK_KP6:
    case ORYTIK_XKB_KP_RIGHT: // numlock disabled
    case ORYTIK_XKB_KP6: // numlock enabled
      return KEY_SYMBOL_KP6;
    case ORYTIK_KP7:
    case ORYTIK_XKB_KP_HOME: // numlock disabled
    case ORYTIK_XKB_KP7: // numlock enabled
      return KEY_SYMBOL_KP7;
    case ORYTIK_KP8:
    case ORYTIK_XKB_KP_UP: // numlock disabled
    case ORYTIK_XKB_KP8: // numlock enabled
      return KEY_SYMBOL_KP8;
    case ORYTIK_KP9:
    case ORYTIK_XKB_KP_PAGE_UP: // numlock disabled
    case ORYTIK_XKB_KP9: // numlock enabled
      return KEY_SYMBOL_KP9;
    case ORYTIK_KP_PERIOD:
    case ORYTIK_XKB_KP_DELETE: // numlock disabled
    case ORYTIK_XKB_KP_DECIMAL: // numlock enabled
      return KEY_SYMBOL_KPPERIOD;
    case ORYTIK_KP_DIVIDE:
    case ORYTIK_XKB_KP_DIVIDE:
      return KEY_SYMBOL_KPDIVIDE;
    case ORYTIK_KP_MULTIPLY:
    case ORYTIK_XKB_KP_MULTIPLY:
      return KEY_SYMBOL_KPMULTIPLY;
    case ORYTIK_KP_MINUS:
    case ORYTIK_XKB_KP_SUBTRACT:
      return KEY_SYMBOL_KPMINUS;
    case ORYTIK_KP_PLUS:
    case ORYTIK_XKB_KP_ADD:
      return KEY_SYMBOL_KPPLUS;
    case ORYTIK_KP_ENTER:
    case ORYTIK_XKB_KP_ENTER:
      return KEY_SYMBOL_KPENTER;
    case ORYTIK_KP_EQUALS:
    case ORYTIK_XKB_KP_EQUALS:
      return KEY_SYMBOL_KPEQUALS;
    case ORYTIK_UP:
      return KEY_SYMBOL_UP;
    case ORYTIK_DOWN:
      return KEY_SYMBOL_DOWN;
    case ORYTIK_RIGHT:
      return KEY_SYMBOL_RIGHT;
    case ORYTIK_LEFT:
      return KEY_SYMBOL_LEFT;
    case ORYTIK_INSERT:
      return KEY_SYMBOL_INSERT;
    case ORYTIK_HOME:
      return KEY_SYMBOL_HOME;
    case ORYTIK_END:
      return KEY_SYMBOL_END;
    case ORYTIK_PAGEUP:
      return KEY_SYMBOL_PAGEUP;
    case ORYTIK_PAGEDOWN:
      return KEY_SYMBOL_PAGEDOWN;
    case ORYTIK_F1:
    case ORYTIK_XKB_KP_F1:
      return KEY_SYMBOL_F1;
    case ORYTIK_F2:
    case ORYTIK_XKB_KP_F2:
      return KEY_SYMBOL_F2;
    case ORYTIK_F3:
    case ORYTIK_XKB_KP_F3:
      return KEY_SYMBOL_F3;
    case ORYTIK_F4:
    case ORYTIK_XKB_KP_F4:
      return KEY_SYMBOL_F4;
    case ORYTIK_F5:
      return KEY_SYMBOL_F5;
    case ORYTIK_F6:
      return KEY_SYMBOL_F6;
    case ORYTIK_F7:
      return KEY_SYMBOL_F7;
    case ORYTIK_F8:
      return KEY_SYMBOL_F8;
    case ORYTIK_F9:
      return KEY_SYMBOL_F9;
    case ORYTIK_F10:
      return KEY_SYMBOL_F10;
    case ORYTIK_F11:
      return KEY_SYMBOL_F11;
    case ORYTIK_F12:
      return KEY_SYMBOL_F12;
    case ORYTIK_F13:
      return KEY_SYMBOL_F13;
    case ORYTIK_F14:
      return KEY_SYMBOL_F14;
    case ORYTIK_F15:
      return KEY_SYMBOL_F15;
    case ORYTIK_NUMLOCK:
      return KEY_SYMBOL_NUMLOCK;
    case ORYTIK_CAPSLOCK:
      return KEY_SYMBOL_CAPSLOCK;
    case ORYTIK_SCROLLOCK:
      return KEY_SYMBOL_SCROLLLOCK;
    case ORYTIK_LSHIFT:
      return KEY_SYMBOL_LEFTSHIFT;
    case ORYTIK_RSHIFT:
      return KEY_SYMBOL_RIGHTSHIFT;
    case ORYTIK_LCTRL:
      return KEY_SYMBOL_LEFTCTRL;
    case ORYTIK_RCTRL:
      return KEY_SYMBOL_RIGHTCTRL;
    case ORYTIK_LALT:
      return KEY_SYMBOL_LEFTALT;
    case ORYTIK_RALT:
      return KEY_SYMBOL_RIGHTALT;
    case ORYTIK_LMETA:
      return KEY_SYMBOL_LEFTMETA;
    case ORYTIK_RMETA:
      return KEY_SYMBOL_RIGHTMETA;
    case ORYTIK_LSUPER:
      return KEY_SYMBOL_LEFTSUPER;
    case ORYTIK_RSUPER:
      return KEY_SYMBOL_RIGHTSUPER;
    case ORYTIK_MODE:
      return KEY_SYMBOL_MODE;
    case ORYTIK_COMPOSE:
      return KEY_SYMBOL_COMPOSE;
    case ORYTIK_HELP:
      return KEY_SYMBOL_HELP;
    case ORYTIK_PRINT:
      return KEY_SYMBOL_PRINTSCREEN;
    case ORYTIK_SYSREQ:
      return KEY_SYMBOL_SYSREQ;
    case ORYTIK_BREAK:
      return KEY_SYMBOL_BREAK;
    case ORYTIK_MENU:
      return KEY_SYMBOL_MENU;
    case ORYTIK_POWER:
      return KEY_SYMBOL_POWER;
    case ORYTIK_EURO:
      return KEY_SYMBOL_EURO;
    case ORYTIK_UNDO:
      return KEY_SYMBOL_UNDO;
    case ORYTIK_OEM_102:
      return KEY_SYMBOL_OEM102;
    default:
      break;
  }

  return "";
}
