/*
 *  Copyright (C) 2017-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <memory>
#include <vector>

namespace ORYTI
{
namespace RETRO
{
class IRenderBufferPool;
using RenderBufferPoolPtr = std::shared_ptr<IRenderBufferPool>;
using RenderBufferPoolVector = std::vector<RenderBufferPoolPtr>;

enum class DataAccess
{
  READ_ONLY,
  WRITE_ONLY,
  READ_WRITE
};

enum class DataAlignment
{
  DATA_UNALIGNED,
  DATA_ALIGNED,
};
} // namespace RETRO
} // namespace ORYTI
