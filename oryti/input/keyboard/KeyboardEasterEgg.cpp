/*
 *  Copyright (C) 2017-2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "input/keyboard/KeyboardEasterEgg.h"

#include "input/joysticks/JoystickEasterEgg.h"
#include "input/keyboard/Key.h"

using namespace ORYTI;
using namespace KEYBOARD;

std::vector<ORYTIVKey> CKeyboardEasterEgg::m_sequence = {
    ORYTIVK_UP,    ORYTIVK_UP,   ORYTIVK_DOWN,  ORYTIVK_DOWN, ORYTIVK_LEFT,
    ORYTIVK_RIGHT, ORYTIVK_LEFT, ORYTIVK_RIGHT, ORYTIVK_B,    ORYTIVK_A,
};

bool CKeyboardEasterEgg::OnKeyPress(const CKey& key)
{
  bool bHandled = false;

  // Update state
  if (key.GetVKey() == m_sequence[m_state])
    m_state++;
  else
    m_state = 0;

  // Capture input when finished with arrows (2 x up/down/left/right)
  if (m_state > 8)
  {
    bHandled = true;

    if (m_state >= m_sequence.size())
    {
      JOYSTICK::CJoystickEasterEgg::OnFinish();
      m_state = 0;
    }
  }

  return bHandled;
}
