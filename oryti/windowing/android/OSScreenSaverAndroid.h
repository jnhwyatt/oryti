/*
 *  Copyright (C) 2018 Chris Browet
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "../OSScreenSaver.h"

class COSScreenSaverAndroid : public ORYTI::WINDOWING::IOSScreenSaver
{
public:
  explicit COSScreenSaverAndroid() = default;
  void Inhibit() override;
  void Uninhibit() override;
};
