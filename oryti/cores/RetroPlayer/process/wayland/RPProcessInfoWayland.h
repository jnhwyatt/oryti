/*
 *  Copyright (C) 2017-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "cores/RetroPlayer/process/RPProcessInfo.h"

namespace ORYTI
{
namespace RETRO
{
class CRPProcessInfoWayland : public CRPProcessInfo
{
public:
  CRPProcessInfoWayland();

  static std::unique_ptr<CRPProcessInfo> Create();
  static void Register();
};
} // namespace RETRO
} // namespace ORYTI
