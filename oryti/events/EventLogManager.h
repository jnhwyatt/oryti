/*
 *  Copyright (C) 2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "threads/CriticalSection.h"

#include <map>
#include <memory>

class CEventLog;

class CEventLogManager
{
public:
  CEventLog &GetEventLog(unsigned int profileId);

private:
  std::map<unsigned int, std::unique_ptr<CEventLog>> m_eventLogs;
  CCriticalSection m_eventMutex;
};
