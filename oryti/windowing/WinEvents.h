/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "ORYTI_events.h"

class IWinEvents
{
public:
  virtual ~IWinEvents() = default;
  virtual bool  MessagePump() = 0;
};

