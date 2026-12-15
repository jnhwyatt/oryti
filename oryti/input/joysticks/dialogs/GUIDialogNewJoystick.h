/*
 *  Copyright (C) 2016-2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "threads/Thread.h"

namespace ORYTI
{
namespace JOYSTICK
{
/*!
 * \ingroup joystick
 */
class CGUIDialogNewJoystick : protected CThread
{
public:
  CGUIDialogNewJoystick();
  ~CGUIDialogNewJoystick() override = default;

  void ShowAsync();

protected:
  // implementation of CThread
  void Process() override;
};
} // namespace JOYSTICK
} // namespace ORYTI
