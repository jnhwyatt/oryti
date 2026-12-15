/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "Exception.h"

#include "utils/log.h"

namespace OrytiCommons
{
  Exception::~Exception() = default;

  void Exception::LogThrowMessage(const char* prefix) const
  {
    CLog::Log(LOGERROR, "EXCEPTION Thrown ({}) : {}", classname, message);
  }
}

