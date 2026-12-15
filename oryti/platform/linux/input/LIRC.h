/*
 *  Copyright (C) 2007-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "threads/CriticalSection.h"
#include "threads/Thread.h"

#include <chrono>
#include <memory>
#include <string>

namespace ORYTI
{
namespace KEYMAP
{
class CIRTranslator;
} // namespace KEYMAP
} // namespace ORYTI

class CLirc : CThread
{
public:
  CLirc();
  ~CLirc() override;
  void Start();

protected:
  void Process() override;
  void ProcessCode(char *buf);
  bool CheckDaemon();

  int m_fd = -1;
  std::chrono::time_point<std::chrono::steady_clock> m_firstClickTime;
  CCriticalSection m_critSection;
  std::unique_ptr<ORYTI::KEYMAP::CIRTranslator> m_irTranslator;
  int m_profileId;
};
