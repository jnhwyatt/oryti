/*
 *  Copyright (C) 2017-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "cores/GameSettings.h"

namespace ORYTI
{
namespace RETRO
{
class CGUIGameRenderManager;

class CGUIGameVideoHandle
{
public:
  CGUIGameVideoHandle(CGUIGameRenderManager& renderManager);
  virtual ~CGUIGameVideoHandle();

  bool IsPlayingGame();
  bool SupportsRenderFeature(RENDERFEATURE feature);
  bool SupportsScalingMethod(SCALINGMETHOD method);

private:
  // Construction parameters
  CGUIGameRenderManager& m_renderManager;
};
} // namespace RETRO
} // namespace ORYTI
