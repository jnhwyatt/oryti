/*
 *  Copyright (C) 2017-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "RPProcessInfoOSX.h"

using namespace ORYTI;
using namespace RETRO;

CRPProcessInfoOSX::CRPProcessInfoOSX() : CRPProcessInfo("macOS")
{
}

std::unique_ptr<CRPProcessInfo> CRPProcessInfoOSX::Create()
{
  return std::make_unique<CRPProcessInfoOSX>();
}

void CRPProcessInfoOSX::Register()
{
  CRPProcessInfo::RegisterProcessControl(CRPProcessInfoOSX::Create);
}
