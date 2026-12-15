/*
 *  Copyright (C) 2017-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "RPProcessInfoAndroid.h"

using namespace ORYTI;
using namespace RETRO;

CRPProcessInfoAndroid::CRPProcessInfoAndroid() : CRPProcessInfo("Android")
{
}

std::unique_ptr<CRPProcessInfo> CRPProcessInfoAndroid::Create()
{
  return std::make_unique<CRPProcessInfoAndroid>();
}

void CRPProcessInfoAndroid::Register()
{
  CRPProcessInfo::RegisterProcessControl(CRPProcessInfoAndroid::Create);
}
