/*
 *  Copyright (C) 2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "ServiceBroker.h"
#include "addons/AddonManager.h"
#include "addons/addoninfo/AddonType.h"
#include "games/controllers/Controller.h"
#include "games/controllers/ControllerIDs.h"
#include "games/controllers/input/DefaultKeyboardTranslator.h"
#include "games/controllers/input/PhysicalFeature.h"

#include <gtest/gtest.h>

using namespace ORYTI;
using namespace GAME;

namespace
{
// Helper functions
KEYBOARD::ORYTIKey GetKeycode(KEYBOARD::ORYTIKey keysym,
                             const ControllerPtr& controller,
                             unsigned int& count)
{
  KEYBOARD::KeyName keyName = CDefaultKeyboardTranslator::TranslateKeycode(keysym);
  ++count;
  return controller->GetFeature(keyName).Keycode();
}

const GAME::ControllerPtr GetController()
{
  ADDON::CAddonMgr& addonManager = CServiceBroker::GetAddonMgr();

  // Load add-on info
  ADDON::AddonPtr addon;
  EXPECT_TRUE(addonManager.GetAddon(DEFAULT_KEYBOARD_ID, addon, ADDON::AddonType::GAME_CONTROLLER,
                                    ADDON::OnlyEnabled::CHOICE_YES));

  // Convert to game controller
  GAME::ControllerPtr controller = std::static_pointer_cast<GAME::CController>(addon);
  EXPECT_NE(controller.get(), nullptr);
  EXPECT_EQ(controller->ID(), DEFAULT_KEYBOARD_ID);

  // Load controller profile
  EXPECT_TRUE(controller->LoadLayout());
  EXPECT_EQ(controller->Features().size(), 140);

  return controller;
}
} // namespace

TEST(TestDefaultKeyboardTranslator, TranslateKeycode)
{
  GAME::ControllerPtr controller = GetController();

  //
  // Spec: Should translate all keyboard keys
  //
  unsigned int count = 0;

  EXPECT_EQ(GetKeycode(ORYTIK_BACKSPACE, controller, count), ORYTIK_BACKSPACE);
  EXPECT_EQ(GetKeycode(ORYTIK_TAB, controller, count), ORYTIK_TAB);
  EXPECT_EQ(GetKeycode(ORYTIK_CLEAR, controller, count), ORYTIK_CLEAR);
  EXPECT_EQ(GetKeycode(ORYTIK_RETURN, controller, count), ORYTIK_RETURN);
  EXPECT_EQ(GetKeycode(ORYTIK_PAUSE, controller, count), ORYTIK_PAUSE);
  EXPECT_EQ(GetKeycode(ORYTIK_ESCAPE, controller, count), ORYTIK_ESCAPE);
  EXPECT_EQ(GetKeycode(ORYTIK_SPACE, controller, count), ORYTIK_SPACE);
  EXPECT_EQ(GetKeycode(ORYTIK_EXCLAIM, controller, count), ORYTIK_EXCLAIM);
  EXPECT_EQ(GetKeycode(ORYTIK_QUOTEDBL, controller, count), ORYTIK_QUOTEDBL);
  EXPECT_EQ(GetKeycode(ORYTIK_HASH, controller, count), ORYTIK_HASH);
  EXPECT_EQ(GetKeycode(ORYTIK_DOLLAR, controller, count), ORYTIK_DOLLAR);
  EXPECT_EQ(GetKeycode(ORYTIK_AMPERSAND, controller, count), ORYTIK_AMPERSAND);
  EXPECT_EQ(GetKeycode(ORYTIK_QUOTE, controller, count), ORYTIK_QUOTE);
  EXPECT_EQ(GetKeycode(ORYTIK_LEFTPAREN, controller, count), ORYTIK_LEFTPAREN);
  EXPECT_EQ(GetKeycode(ORYTIK_RIGHTPAREN, controller, count), ORYTIK_RIGHTPAREN);
  EXPECT_EQ(GetKeycode(ORYTIK_ASTERISK, controller, count), ORYTIK_ASTERISK);
  EXPECT_EQ(GetKeycode(ORYTIK_PLUS, controller, count), ORYTIK_PLUS);
  EXPECT_EQ(GetKeycode(ORYTIK_COMMA, controller, count), ORYTIK_COMMA);
  EXPECT_EQ(GetKeycode(ORYTIK_MINUS, controller, count), ORYTIK_MINUS);
  EXPECT_EQ(GetKeycode(ORYTIK_PERIOD, controller, count), ORYTIK_PERIOD);
  EXPECT_EQ(GetKeycode(ORYTIK_SLASH, controller, count), ORYTIK_SLASH);
  EXPECT_EQ(GetKeycode(ORYTIK_0, controller, count), ORYTIK_0);
  EXPECT_EQ(GetKeycode(ORYTIK_1, controller, count), ORYTIK_1);
  EXPECT_EQ(GetKeycode(ORYTIK_2, controller, count), ORYTIK_2);
  EXPECT_EQ(GetKeycode(ORYTIK_3, controller, count), ORYTIK_3);
  EXPECT_EQ(GetKeycode(ORYTIK_4, controller, count), ORYTIK_4);
  EXPECT_EQ(GetKeycode(ORYTIK_5, controller, count), ORYTIK_5);
  EXPECT_EQ(GetKeycode(ORYTIK_6, controller, count), ORYTIK_6);
  EXPECT_EQ(GetKeycode(ORYTIK_7, controller, count), ORYTIK_7);
  EXPECT_EQ(GetKeycode(ORYTIK_8, controller, count), ORYTIK_8);
  EXPECT_EQ(GetKeycode(ORYTIK_9, controller, count), ORYTIK_9);
  EXPECT_EQ(GetKeycode(ORYTIK_COLON, controller, count), ORYTIK_COLON);
  EXPECT_EQ(GetKeycode(ORYTIK_SEMICOLON, controller, count), ORYTIK_SEMICOLON);
  EXPECT_EQ(GetKeycode(ORYTIK_LESS, controller, count), ORYTIK_LESS);
  EXPECT_EQ(GetKeycode(ORYTIK_EQUALS, controller, count), ORYTIK_EQUALS);
  EXPECT_EQ(GetKeycode(ORYTIK_GREATER, controller, count), ORYTIK_GREATER);
  EXPECT_EQ(GetKeycode(ORYTIK_QUESTION, controller, count), ORYTIK_QUESTION);
  EXPECT_EQ(GetKeycode(ORYTIK_AT, controller, count), ORYTIK_AT);
  EXPECT_EQ(GetKeycode(ORYTIK_LEFTBRACKET, controller, count), ORYTIK_LEFTBRACKET);
  EXPECT_EQ(GetKeycode(ORYTIK_BACKSLASH, controller, count), ORYTIK_BACKSLASH);
  EXPECT_EQ(GetKeycode(ORYTIK_RIGHTBRACKET, controller, count), ORYTIK_RIGHTBRACKET);
  EXPECT_EQ(GetKeycode(ORYTIK_CARET, controller, count), ORYTIK_CARET);
  EXPECT_EQ(GetKeycode(ORYTIK_UNDERSCORE, controller, count), ORYTIK_UNDERSCORE);
  EXPECT_EQ(GetKeycode(ORYTIK_BACKQUOTE, controller, count), ORYTIK_BACKQUOTE);
  EXPECT_EQ(GetKeycode(ORYTIK_a, controller, count), ORYTIK_a);
  EXPECT_EQ(GetKeycode(ORYTIK_b, controller, count), ORYTIK_b);
  EXPECT_EQ(GetKeycode(ORYTIK_c, controller, count), ORYTIK_c);
  EXPECT_EQ(GetKeycode(ORYTIK_d, controller, count), ORYTIK_d);
  EXPECT_EQ(GetKeycode(ORYTIK_e, controller, count), ORYTIK_e);
  EXPECT_EQ(GetKeycode(ORYTIK_f, controller, count), ORYTIK_f);
  EXPECT_EQ(GetKeycode(ORYTIK_g, controller, count), ORYTIK_g);
  EXPECT_EQ(GetKeycode(ORYTIK_h, controller, count), ORYTIK_h);
  EXPECT_EQ(GetKeycode(ORYTIK_i, controller, count), ORYTIK_i);
  EXPECT_EQ(GetKeycode(ORYTIK_j, controller, count), ORYTIK_j);
  EXPECT_EQ(GetKeycode(ORYTIK_k, controller, count), ORYTIK_k);
  EXPECT_EQ(GetKeycode(ORYTIK_l, controller, count), ORYTIK_l);
  EXPECT_EQ(GetKeycode(ORYTIK_m, controller, count), ORYTIK_m);
  EXPECT_EQ(GetKeycode(ORYTIK_n, controller, count), ORYTIK_n);
  EXPECT_EQ(GetKeycode(ORYTIK_o, controller, count), ORYTIK_o);
  EXPECT_EQ(GetKeycode(ORYTIK_p, controller, count), ORYTIK_p);
  EXPECT_EQ(GetKeycode(ORYTIK_q, controller, count), ORYTIK_q);
  EXPECT_EQ(GetKeycode(ORYTIK_r, controller, count), ORYTIK_r);
  EXPECT_EQ(GetKeycode(ORYTIK_s, controller, count), ORYTIK_s);
  EXPECT_EQ(GetKeycode(ORYTIK_t, controller, count), ORYTIK_t);
  EXPECT_EQ(GetKeycode(ORYTIK_u, controller, count), ORYTIK_u);
  EXPECT_EQ(GetKeycode(ORYTIK_v, controller, count), ORYTIK_v);
  EXPECT_EQ(GetKeycode(ORYTIK_w, controller, count), ORYTIK_w);
  EXPECT_EQ(GetKeycode(ORYTIK_x, controller, count), ORYTIK_x);
  EXPECT_EQ(GetKeycode(ORYTIK_y, controller, count), ORYTIK_y);
  EXPECT_EQ(GetKeycode(ORYTIK_z, controller, count), ORYTIK_z);
  EXPECT_EQ(GetKeycode(ORYTIK_LEFTBRACE, controller, count), ORYTIK_LEFTBRACE);
  EXPECT_EQ(GetKeycode(ORYTIK_PIPE, controller, count), ORYTIK_PIPE);
  EXPECT_EQ(GetKeycode(ORYTIK_RIGHTBRACE, controller, count), ORYTIK_RIGHTBRACE);
  EXPECT_EQ(GetKeycode(ORYTIK_TILDE, controller, count), ORYTIK_TILDE);
  EXPECT_EQ(GetKeycode(ORYTIK_DELETE, controller, count), ORYTIK_DELETE);
  EXPECT_EQ(GetKeycode(ORYTIK_KP0, controller, count), ORYTIK_KP0);
  EXPECT_EQ(GetKeycode(ORYTIK_KP1, controller, count), ORYTIK_KP1);
  EXPECT_EQ(GetKeycode(ORYTIK_KP2, controller, count), ORYTIK_KP2);
  EXPECT_EQ(GetKeycode(ORYTIK_KP3, controller, count), ORYTIK_KP3);
  EXPECT_EQ(GetKeycode(ORYTIK_KP4, controller, count), ORYTIK_KP4);
  EXPECT_EQ(GetKeycode(ORYTIK_KP5, controller, count), ORYTIK_KP5);
  EXPECT_EQ(GetKeycode(ORYTIK_KP6, controller, count), ORYTIK_KP6);
  EXPECT_EQ(GetKeycode(ORYTIK_KP7, controller, count), ORYTIK_KP7);
  EXPECT_EQ(GetKeycode(ORYTIK_KP8, controller, count), ORYTIK_KP8);
  EXPECT_EQ(GetKeycode(ORYTIK_KP9, controller, count), ORYTIK_KP9);
  EXPECT_EQ(GetKeycode(ORYTIK_KP_PERIOD, controller, count), ORYTIK_KP_PERIOD);
  EXPECT_EQ(GetKeycode(ORYTIK_KP_DIVIDE, controller, count), ORYTIK_KP_DIVIDE);
  EXPECT_EQ(GetKeycode(ORYTIK_KP_MULTIPLY, controller, count), ORYTIK_KP_MULTIPLY);
  EXPECT_EQ(GetKeycode(ORYTIK_KP_MINUS, controller, count), ORYTIK_KP_MINUS);
  EXPECT_EQ(GetKeycode(ORYTIK_KP_PLUS, controller, count), ORYTIK_KP_PLUS);
  EXPECT_EQ(GetKeycode(ORYTIK_KP_ENTER, controller, count), ORYTIK_KP_ENTER);
  EXPECT_EQ(GetKeycode(ORYTIK_KP_EQUALS, controller, count), ORYTIK_KP_EQUALS);
  EXPECT_EQ(GetKeycode(ORYTIK_UP, controller, count), ORYTIK_UP);
  EXPECT_EQ(GetKeycode(ORYTIK_DOWN, controller, count), ORYTIK_DOWN);
  EXPECT_EQ(GetKeycode(ORYTIK_RIGHT, controller, count), ORYTIK_RIGHT);
  EXPECT_EQ(GetKeycode(ORYTIK_LEFT, controller, count), ORYTIK_LEFT);
  EXPECT_EQ(GetKeycode(ORYTIK_INSERT, controller, count), ORYTIK_INSERT);
  EXPECT_EQ(GetKeycode(ORYTIK_HOME, controller, count), ORYTIK_HOME);
  EXPECT_EQ(GetKeycode(ORYTIK_END, controller, count), ORYTIK_END);
  EXPECT_EQ(GetKeycode(ORYTIK_PAGEUP, controller, count), ORYTIK_PAGEUP);
  EXPECT_EQ(GetKeycode(ORYTIK_PAGEDOWN, controller, count), ORYTIK_PAGEDOWN);
  EXPECT_EQ(GetKeycode(ORYTIK_F1, controller, count), ORYTIK_F1);
  EXPECT_EQ(GetKeycode(ORYTIK_F2, controller, count), ORYTIK_F2);
  EXPECT_EQ(GetKeycode(ORYTIK_F3, controller, count), ORYTIK_F3);
  EXPECT_EQ(GetKeycode(ORYTIK_F4, controller, count), ORYTIK_F4);
  EXPECT_EQ(GetKeycode(ORYTIK_F5, controller, count), ORYTIK_F5);
  EXPECT_EQ(GetKeycode(ORYTIK_F6, controller, count), ORYTIK_F6);
  EXPECT_EQ(GetKeycode(ORYTIK_F7, controller, count), ORYTIK_F7);
  EXPECT_EQ(GetKeycode(ORYTIK_F8, controller, count), ORYTIK_F8);
  EXPECT_EQ(GetKeycode(ORYTIK_F9, controller, count), ORYTIK_F9);
  EXPECT_EQ(GetKeycode(ORYTIK_F10, controller, count), ORYTIK_F10);
  EXPECT_EQ(GetKeycode(ORYTIK_F11, controller, count), ORYTIK_F11);
  EXPECT_EQ(GetKeycode(ORYTIK_F12, controller, count), ORYTIK_F12);
  EXPECT_EQ(GetKeycode(ORYTIK_F13, controller, count), ORYTIK_F13);
  EXPECT_EQ(GetKeycode(ORYTIK_F14, controller, count), ORYTIK_F14);
  EXPECT_EQ(GetKeycode(ORYTIK_F15, controller, count), ORYTIK_F15);
  EXPECT_EQ(GetKeycode(ORYTIK_NUMLOCK, controller, count), ORYTIK_NUMLOCK);
  EXPECT_EQ(GetKeycode(ORYTIK_CAPSLOCK, controller, count), ORYTIK_CAPSLOCK);
  EXPECT_EQ(GetKeycode(ORYTIK_SCROLLOCK, controller, count), ORYTIK_SCROLLOCK);
  EXPECT_EQ(GetKeycode(ORYTIK_LSHIFT, controller, count), ORYTIK_LSHIFT);
  EXPECT_EQ(GetKeycode(ORYTIK_RSHIFT, controller, count), ORYTIK_RSHIFT);
  EXPECT_EQ(GetKeycode(ORYTIK_LCTRL, controller, count), ORYTIK_LCTRL);
  EXPECT_EQ(GetKeycode(ORYTIK_RCTRL, controller, count), ORYTIK_RCTRL);
  EXPECT_EQ(GetKeycode(ORYTIK_LALT, controller, count), ORYTIK_LALT);
  EXPECT_EQ(GetKeycode(ORYTIK_RALT, controller, count), ORYTIK_RALT);
  EXPECT_EQ(GetKeycode(ORYTIK_LMETA, controller, count), ORYTIK_LMETA);
  EXPECT_EQ(GetKeycode(ORYTIK_RMETA, controller, count), ORYTIK_RMETA);
  EXPECT_EQ(GetKeycode(ORYTIK_LSUPER, controller, count), ORYTIK_LSUPER);
  EXPECT_EQ(GetKeycode(ORYTIK_RSUPER, controller, count), ORYTIK_RSUPER);
  EXPECT_EQ(GetKeycode(ORYTIK_MODE, controller, count), ORYTIK_MODE);
  EXPECT_EQ(GetKeycode(ORYTIK_COMPOSE, controller, count), ORYTIK_COMPOSE);
  EXPECT_EQ(GetKeycode(ORYTIK_HELP, controller, count), ORYTIK_HELP);
  EXPECT_EQ(GetKeycode(ORYTIK_PRINT, controller, count), ORYTIK_PRINT);
  EXPECT_EQ(GetKeycode(ORYTIK_SYSREQ, controller, count), ORYTIK_SYSREQ);
  EXPECT_EQ(GetKeycode(ORYTIK_BREAK, controller, count), ORYTIK_BREAK);
  EXPECT_EQ(GetKeycode(ORYTIK_MENU, controller, count), ORYTIK_MENU);
  EXPECT_EQ(GetKeycode(ORYTIK_POWER, controller, count), ORYTIK_POWER);
  EXPECT_EQ(GetKeycode(ORYTIK_EURO, controller, count), ORYTIK_EURO);
  EXPECT_EQ(GetKeycode(ORYTIK_UNDO, controller, count), ORYTIK_UNDO);
  EXPECT_EQ(GetKeycode(ORYTIK_OEM_102, controller, count), ORYTIK_OEM_102);

  EXPECT_EQ(count, 140);
}
