/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "GUIWindowSettings.h"

#include "guilib/WindowIDs.h"

CGUIWindowSettings::CGUIWindowSettings(void)
    : CGUIWindow(WINDOW_SETTINGS_MENU, "Settings.xml")
{
  m_loadType = KEEP_IN_MEMORY;
}

CGUIWindowSettings::~CGUIWindowSettings(void) = default;
