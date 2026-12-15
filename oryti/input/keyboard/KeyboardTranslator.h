/*
 *  Copyright (C) 2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "KeyboardSymbols.h"
#include "KeyboardTypes.h"
#include "ORYTI_keysym.h"

namespace ORYTI
{
namespace KEYBOARD
{

/*!
 * \brief Keyboard translation utilities
 */
class CKeyboardTranslator
{
public:
  /*!
   * \brief Translate a keyboard symbol to a Oryti key code
   *
   * Keyboard symbols are hardware-independent virtual key representations.
   * They are used to help facilitate keyboard mapping.
   *
   * \param symbol The key's symbol, defined in the Controller Topology Project:
   *   https://github.com/oryti-game/controller-topology-project/blob/master/Readme-Keyboard.md
   *
   * \return The layout-independent keycode associated with the key
   */
  static ORYTIKey TranslateKeysym(const SymbolName& symbolName);

  /*!
   * \brief Translate a Oryti key code to a keyboard symbol
   *
   * \param keycode The Oryti key code
   *
   * \return The key's symbol, or an empty string if no symbol is defined for the keycode
   */
  static const char* TranslateKeycode(ORYTIKey keycode);
};

} // namespace KEYBOARD
} // namespace ORYTI
