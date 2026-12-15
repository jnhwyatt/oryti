/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "guilib/GUIWindow.h"

class CGUIWindowStartup :
      public CGUIWindow
{
public:
  CGUIWindowStartup(void);
  ~CGUIWindowStartup(void) override;
  bool OnAction(const CAction &action) override;

  // specialization of CGUIWindow
  void OnDeinitWindow(int nextWindowID) override;
};
