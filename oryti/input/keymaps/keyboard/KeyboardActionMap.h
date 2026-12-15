/*
 *  Copyright (C) 2017-2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "input/keymaps/interfaces/IKeyboardActionMap.h"

namespace ORYTI
{
namespace KEYMAP
{
/*!
 * \ingroup keymap
 */
class CKeyboardActionMap : public IKeyboardActionMap
{
public:
  CKeyboardActionMap() = default;

  ~CKeyboardActionMap() override = default;

  // implementation of IActionMap
  unsigned int GetActionID(const CKey& key) override;
};
} // namespace KEYMAP
} // namespace ORYTI
