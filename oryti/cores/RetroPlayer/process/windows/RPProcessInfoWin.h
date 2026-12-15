/*
 *  Copyright (C) 2017-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "../RPProcessInfo.h"

namespace ORYTI
{
namespace RETRO
{
class CRPProcessInfoWin : public CRPProcessInfo
{
public:
  CRPProcessInfoWin();

  static std::unique_ptr<CRPProcessInfo> Create();
  static void Register();
};
} // namespace RETRO
} // namespace ORYTI
