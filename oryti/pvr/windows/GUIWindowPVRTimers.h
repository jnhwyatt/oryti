/*
 *  Copyright (C) 2012-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "pvr/windows/GUIWindowPVRTimersBase.h"

#include <string>

namespace PVR
{
  class CGUIWindowPVRTVTimers : public CGUIWindowPVRTimersBase
  {
  public:
    CGUIWindowPVRTVTimers();

  protected:
    std::string GetRootPath() const override;
    std::string GetDirectoryPath() override;
  };

  class CGUIWindowPVRRadioTimers : public CGUIWindowPVRTimersBase
  {
  public:
    CGUIWindowPVRRadioTimers();

  protected:
    std::string GetRootPath() const override;
    std::string GetDirectoryPath() override;
  };
}
