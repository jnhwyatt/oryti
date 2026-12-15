/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "DRMEncoder.h"

#include <cstring>
#include <errno.h>
#include <stdexcept>
#include <string>

using namespace ORYTI::WINDOWING::GBM;

CDRMEncoder::CDRMEncoder(int fd, uint32_t encoder)
  : CDRMObject(fd), m_encoder(drmModeGetEncoder(m_fd, encoder))
{
  if (!m_encoder)
    throw std::runtime_error("drmModeGetEncoder failed: " + std::string{strerror(errno)});
}
