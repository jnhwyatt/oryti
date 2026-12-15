/*
 *  Copyright (C) 2012-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <string>
#include <vector>

struct AInputEvent;

class CAndroidJoyStick
{
public:
  CAndroidJoyStick() = default;
  ~CAndroidJoyStick() = default;

  bool onJoyStickEvent(AInputEvent* event);
};
