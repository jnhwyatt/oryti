/*
 *  Copyright (C) 2017-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "../OSScreenSaver.h"

#import <IOKit/pwr_mgt/IOPMLib.h>

class COSScreenSaverOSX : public ORYTI::WINDOWING::IOSScreenSaver
{
public:
  COSScreenSaverOSX() = default;
  void Inhibit() override;
  void Uninhibit() override;

private:
  IOPMAssertionID m_assertionID = 0;
};
