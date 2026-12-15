/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "ServiceBroker.h"
#include "Util.h"
#include "input/keyboard/ORYTI_keysym.h"
#include "input/keyboard/ORYTI_vkeys.h"
#include "settings/AdvancedSettings.h"
#include "settings/SettingsComponent.h"

#include <array>

namespace ORYTI
{
namespace WINDOWING
{
namespace WINDOWS
{

static std::array<ORYTIKey, ORYTIK_LAST> VK_keymap;

static void DIB_InitOSKeymap()
{
  /* Map the VK keysyms */
  VK_keymap.fill(ORYTIK_UNKNOWN);

  VK_keymap[VK_BACK] = ORYTIK_BACKSPACE;
  VK_keymap[VK_TAB] = ORYTIK_TAB;
  VK_keymap[VK_CLEAR] = ORYTIK_CLEAR;
  VK_keymap[VK_RETURN] = ORYTIK_RETURN;
  VK_keymap[VK_PAUSE] = ORYTIK_PAUSE;
  VK_keymap[VK_ESCAPE] = ORYTIK_ESCAPE;
  VK_keymap[VK_SPACE] = ORYTIK_SPACE;
  VK_keymap[VK_APOSTROPHE] = ORYTIK_QUOTE;
  VK_keymap[VK_COMMA] = ORYTIK_COMMA;
  VK_keymap[VK_MINUS] = ORYTIK_MINUS;
  VK_keymap[VK_PERIOD] = ORYTIK_PERIOD;
  VK_keymap[VK_SLASH] = ORYTIK_SLASH;
  VK_keymap[VK_0] = ORYTIK_0;
  VK_keymap[VK_1] = ORYTIK_1;
  VK_keymap[VK_2] = ORYTIK_2;
  VK_keymap[VK_3] = ORYTIK_3;
  VK_keymap[VK_4] = ORYTIK_4;
  VK_keymap[VK_5] = ORYTIK_5;
  VK_keymap[VK_6] = ORYTIK_6;
  VK_keymap[VK_7] = ORYTIK_7;
  VK_keymap[VK_8] = ORYTIK_8;
  VK_keymap[VK_9] = ORYTIK_9;
  VK_keymap[VK_SEMICOLON] = ORYTIK_SEMICOLON;
  VK_keymap[VK_EQUALS] = ORYTIK_EQUALS;
  VK_keymap[VK_LBRACKET] = ORYTIK_LEFTBRACKET;
  VK_keymap[VK_BACKSLASH] = ORYTIK_BACKSLASH;
  VK_keymap[VK_OEM_102] = ORYTIK_BACKSLASH;
  VK_keymap[VK_RBRACKET] = ORYTIK_RIGHTBRACKET;
  VK_keymap[VK_GRAVE] = ORYTIK_BACKQUOTE;
  VK_keymap[VK_BACKTICK] = ORYTIK_BACKQUOTE;
  VK_keymap[VK_A] = ORYTIK_a;
  VK_keymap[VK_B] = ORYTIK_b;
  VK_keymap[VK_C] = ORYTIK_c;
  VK_keymap[VK_D] = ORYTIK_d;
  VK_keymap[VK_E] = ORYTIK_e;
  VK_keymap[VK_F] = ORYTIK_f;
  VK_keymap[VK_G] = ORYTIK_g;
  VK_keymap[VK_H] = ORYTIK_h;
  VK_keymap[VK_I] = ORYTIK_i;
  VK_keymap[VK_J] = ORYTIK_j;
  VK_keymap[VK_K] = ORYTIK_k;
  VK_keymap[VK_L] = ORYTIK_l;
  VK_keymap[VK_M] = ORYTIK_m;
  VK_keymap[VK_N] = ORYTIK_n;
  VK_keymap[VK_O] = ORYTIK_o;
  VK_keymap[VK_P] = ORYTIK_p;
  VK_keymap[VK_Q] = ORYTIK_q;
  VK_keymap[VK_R] = ORYTIK_r;
  VK_keymap[VK_S] = ORYTIK_s;
  VK_keymap[VK_T] = ORYTIK_t;
  VK_keymap[VK_U] = ORYTIK_u;
  VK_keymap[VK_V] = ORYTIK_v;
  VK_keymap[VK_W] = ORYTIK_w;
  VK_keymap[VK_X] = ORYTIK_x;
  VK_keymap[VK_Y] = ORYTIK_y;
  VK_keymap[VK_Z] = ORYTIK_z;
  VK_keymap[VK_DELETE] = ORYTIK_DELETE;

  VK_keymap[VK_NUMPAD0] = ORYTIK_KP0;
  VK_keymap[VK_NUMPAD1] = ORYTIK_KP1;
  VK_keymap[VK_NUMPAD2] = ORYTIK_KP2;
  VK_keymap[VK_NUMPAD3] = ORYTIK_KP3;
  VK_keymap[VK_NUMPAD4] = ORYTIK_KP4;
  VK_keymap[VK_NUMPAD5] = ORYTIK_KP5;
  VK_keymap[VK_NUMPAD6] = ORYTIK_KP6;
  VK_keymap[VK_NUMPAD7] = ORYTIK_KP7;
  VK_keymap[VK_NUMPAD8] = ORYTIK_KP8;
  VK_keymap[VK_NUMPAD9] = ORYTIK_KP9;
  VK_keymap[VK_DECIMAL] = ORYTIK_KP_PERIOD;
  VK_keymap[VK_DIVIDE] = ORYTIK_KP_DIVIDE;
  VK_keymap[VK_MULTIPLY] = ORYTIK_KP_MULTIPLY;
  VK_keymap[VK_SUBTRACT] = ORYTIK_KP_MINUS;
  VK_keymap[VK_ADD] = ORYTIK_KP_PLUS;

  VK_keymap[VK_UP] = ORYTIK_UP;
  VK_keymap[VK_DOWN] = ORYTIK_DOWN;
  VK_keymap[VK_RIGHT] = ORYTIK_RIGHT;
  VK_keymap[VK_LEFT] = ORYTIK_LEFT;
  VK_keymap[VK_INSERT] = ORYTIK_INSERT;
  VK_keymap[VK_HOME] = ORYTIK_HOME;
  VK_keymap[VK_END] = ORYTIK_END;
  VK_keymap[VK_PRIOR] = ORYTIK_PAGEUP;
  VK_keymap[VK_NEXT] = ORYTIK_PAGEDOWN;

  VK_keymap[VK_F1] = ORYTIK_F1;
  VK_keymap[VK_F2] = ORYTIK_F2;
  VK_keymap[VK_F3] = ORYTIK_F3;
  VK_keymap[VK_F4] = ORYTIK_F4;
  VK_keymap[VK_F5] = ORYTIK_F5;
  VK_keymap[VK_F6] = ORYTIK_F6;
  VK_keymap[VK_F7] = ORYTIK_F7;
  VK_keymap[VK_F8] = ORYTIK_F8;
  VK_keymap[VK_F9] = ORYTIK_F9;
  VK_keymap[VK_F10] = ORYTIK_F10;
  VK_keymap[VK_F11] = ORYTIK_F11;
  VK_keymap[VK_F12] = ORYTIK_F12;
  VK_keymap[VK_F13] = ORYTIK_F13;
  VK_keymap[VK_F14] = ORYTIK_F14;
  VK_keymap[VK_F15] = ORYTIK_F15;

  VK_keymap[VK_NUMLOCK] = ORYTIK_NUMLOCK;
  VK_keymap[VK_CAPITAL] = ORYTIK_CAPSLOCK;
  VK_keymap[VK_SCROLL] = ORYTIK_SCROLLOCK;
  VK_keymap[VK_RSHIFT] = ORYTIK_RSHIFT;
  VK_keymap[VK_LSHIFT] = ORYTIK_LSHIFT;
  VK_keymap[VK_RCONTROL] = ORYTIK_RCTRL;
  VK_keymap[VK_LCONTROL] = ORYTIK_LCTRL;
  VK_keymap[VK_RMENU] = ORYTIK_RALT;
  VK_keymap[VK_LMENU] = ORYTIK_LALT;
  VK_keymap[VK_RWIN] = ORYTIK_RSUPER;
  VK_keymap[VK_LWIN] = ORYTIK_LSUPER;

  VK_keymap[VK_HELP] = ORYTIK_HELP;
#ifdef VK_PRINT
  VK_keymap[VK_PRINT] = ORYTIK_PRINT;
#endif
  VK_keymap[VK_SNAPSHOT] = ORYTIK_PRINT;
  VK_keymap[VK_CANCEL] = ORYTIK_BREAK;
  VK_keymap[VK_APPS] = ORYTIK_MENU;

  // Only include the multimedia keys if they have been enabled in the
  // advanced settings
  if (CServiceBroker::GetSettingsComponent()->GetAdvancedSettings()->m_enableMultimediaKeys)
  {
    VK_keymap[VK_BROWSER_BACK] = ORYTIK_BROWSER_BACK;
    VK_keymap[VK_BROWSER_FORWARD] = ORYTIK_BROWSER_FORWARD;
    VK_keymap[VK_BROWSER_REFRESH] = ORYTIK_BROWSER_REFRESH;
    VK_keymap[VK_BROWSER_STOP] = ORYTIK_BROWSER_STOP;
    VK_keymap[VK_BROWSER_SEARCH] = ORYTIK_BROWSER_SEARCH;
    VK_keymap[VK_BROWSER_FAVORITES] = ORYTIK_BROWSER_FAVORITES;
    VK_keymap[VK_BROWSER_HOME] = ORYTIK_BROWSER_HOME;
    VK_keymap[VK_VOLUME_MUTE] = ORYTIK_VOLUME_MUTE;
    VK_keymap[VK_VOLUME_DOWN] = ORYTIK_VOLUME_DOWN;
    VK_keymap[VK_VOLUME_UP] = ORYTIK_VOLUME_UP;
    VK_keymap[VK_MEDIA_NEXT_TRACK] = ORYTIK_MEDIA_NEXT_TRACK;
    VK_keymap[VK_MEDIA_PREV_TRACK] = ORYTIK_MEDIA_PREV_TRACK;
    VK_keymap[VK_MEDIA_STOP] = ORYTIK_MEDIA_STOP;
    VK_keymap[VK_MEDIA_PLAY_PAUSE] = ORYTIK_MEDIA_PLAY_PAUSE;
    VK_keymap[VK_LAUNCH_MAIL] = ORYTIK_LAUNCH_MAIL;
    VK_keymap[VK_LAUNCH_MEDIA_SELECT] = ORYTIK_LAUNCH_MEDIA_SELECT;
    VK_keymap[VK_LAUNCH_APP1] = ORYTIK_LAUNCH_APP1;
    VK_keymap[VK_LAUNCH_APP2] = ORYTIK_LAUNCH_APP2;
  }
}

} // namespace WINDOWS
} // namespace WINDOWING
} // namespace ORYTI
