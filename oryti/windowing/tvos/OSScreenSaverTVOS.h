/*
 *  Copyright (C) 2017-2019 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "windowing/OSScreenSaver.h"

class COSScreenSaverTVOS : public ORYTI::WINDOWING::IOSScreenSaver
{
public:
  COSScreenSaverTVOS() = default;
  void Inhibit() override;
  void Uninhibit() override;
};
