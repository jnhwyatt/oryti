/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "threads/IThreadImpl.h"
#include "threads/SingleLock.h"

class CThreadImplWin : public IThreadImpl
{
public:
  CThreadImplWin(std::thread::native_handle_type handle);

  ~CThreadImplWin() override = default;

  void SetThreadInfo(const std::string& name) override;

  bool SetPriority(const ThreadPriority& priority) override;

private:
  CCriticalSection m_criticalSection;
};
