/*
 *  Copyright (C) 2017-2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "KeymapEnvironment.h"

#include "input/WindowTranslator.h"

using namespace ORYTI;
using namespace KEYMAP;

int CKeymapEnvironment::GetFallthrough(int windowId) const
{
  return CWindowTranslator::GetFallbackWindow(windowId);
}
