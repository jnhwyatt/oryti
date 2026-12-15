/*
 *  Copyright (C) 2010-2021 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "PipewireContext.h"

#include "PipewireThreadLoop.h"
#include "utils/log.h"

#include <stdexcept>

using namespace ORYTI;
using namespace PIPEWIRE;

CPipewireContext::CPipewireContext(CPipewireThreadLoop& loop) : m_threadLoop(loop)
{
  m_context.reset(pw_context_new(loop.Get(), nullptr, 0));
  if (!m_context)
  {
    CLog::Log(LOGERROR, "CPipewireContext: failed to create context: {}", strerror(errno));
    throw std::runtime_error("CPipewireContext: failed to create context");
  }
}
