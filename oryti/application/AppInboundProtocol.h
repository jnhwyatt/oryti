/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "windowing/ORYTI_events.h"

class CApplication;

class CAppInboundProtocol
{
public:
  CAppInboundProtocol(CApplication &app);
  bool OnEvent(ORYTI_Event &event);
  void SetRenderGUI(bool renderGUI);

protected:
  CApplication &m_pApp;
};
