/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "utils/Temperature.h"

#include "platform/posix/CPUInfoPosix.h"

#include <memory>

class CPosixResourceCounter;

class CCPUInfoDarwinEmbed : public CCPUInfoPosix
{
public:
  CCPUInfoDarwinEmbed();
  ~CCPUInfoDarwinEmbed() = default;

  int GetUsedPercentage() override;
  float GetCPUFrequency() override;

private:
  std::unique_ptr<CPosixResourceCounter> m_resourceCounter;
};
