/*
 *  Copyright (C) 2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

namespace ORYTI
{
namespace WINDOWING
{
namespace GBM
{

class CVideoLayerBridge
{
public:
  virtual ~CVideoLayerBridge() = default;
  virtual void Disable() {}
};

}
}
}
