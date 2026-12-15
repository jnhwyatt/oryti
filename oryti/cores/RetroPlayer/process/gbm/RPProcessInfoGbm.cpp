/*
 *  Copyright (C) 2017-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "RPProcessInfoGbm.h"

using namespace ORYTI;
using namespace RETRO;

CRPProcessInfoGbm::CRPProcessInfoGbm() : CRPProcessInfo("GBM")
{
}

std::unique_ptr<CRPProcessInfo> CRPProcessInfoGbm::Create()
{
  return std::make_unique<CRPProcessInfoGbm>();
}

void CRPProcessInfoGbm::Register()
{
  CRPProcessInfo::RegisterProcessControl(CRPProcessInfoGbm::Create);
}
