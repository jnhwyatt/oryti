/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "addons/binary-addons/AddonInstanceHandler.h"
#include "addons/oryti-dev-kit/include/oryti/addon-instance/Screensaver.h"

namespace ORYTI
{
namespace ADDONS
{

class CScreenSaver : public ADDON::IAddonInstanceHandler
{
public:
  explicit CScreenSaver(const ADDON::AddonInfoPtr& addonInfo);
  ~CScreenSaver() override;

  bool Start();
  void Stop();
  void Render();

  // Addon callback functions
  void GetProperties(struct ORYTI_ADDON_SCREENSAVER_PROPS* props);
};

} /* namespace ADDONS */
} /* namespace ORYTI */
