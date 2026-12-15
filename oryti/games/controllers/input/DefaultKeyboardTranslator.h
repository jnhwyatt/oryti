/*
 *  Copyright (C) 2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "input/keyboard/KeyboardTypes.h"

namespace ORYTI
{
namespace GAME
{

/*!
 * \ingroup games
 */
class CDefaultKeyboardTranslator
{
public:
  /*!
   * \brief Translate a Oryti key code to a keyboard key name in a controller profile
   *
   * \param keycode The Oryti key code
   *
   * \return The key's name, or an empty string if no symbol is defined for the keycode
   */
  static const char* TranslateKeycode(KEYBOARD::ORYTIKey keycode);
};

} // namespace GAME
} // namespace ORYTI
