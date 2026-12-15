/*
*  Copyright (C) 2023 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "PlatformLinux.h"

class CPlatformWebOS : public CPlatformLinux
{
public:
  bool InitStageOne() override;
  bool InitStageTwo() override;
  static CPlatform* CreateInstance();

protected:
  void RegisterPowerManagement() override;
};
