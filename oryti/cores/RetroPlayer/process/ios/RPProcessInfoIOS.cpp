/*
 *  Copyright (C) 2017-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "RPProcessInfoIOS.h"

using namespace ORYTI;
using namespace RETRO;

CRPProcessInfoIOS::CRPProcessInfoIOS() : CRPProcessInfo("iOS")
{
}

std::unique_ptr<CRPProcessInfo> CRPProcessInfoIOS::Create()
{
  return std::make_unique<CRPProcessInfoIOS>();
}

void CRPProcessInfoIOS::Register()
{
  CRPProcessInfo::RegisterProcessControl(CRPProcessInfoIOS::Create);
}
