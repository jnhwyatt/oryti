/*
 *  Copyright (C) 2017-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "RPProcessInfoWayland.h"

using namespace ORYTI;
using namespace RETRO;

CRPProcessInfoWayland::CRPProcessInfoWayland() : CRPProcessInfo("Wayland")
{
}

std::unique_ptr<CRPProcessInfo> CRPProcessInfoWayland::Create()
{
  return std::make_unique<CRPProcessInfoWayland>();
}

void CRPProcessInfoWayland::Register()
{
  CRPProcessInfo::RegisterProcessControl(CRPProcessInfoWayland::Create);
}
