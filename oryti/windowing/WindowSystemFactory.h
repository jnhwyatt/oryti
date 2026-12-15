/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "WinSystem.h"

#include <functional>
#include <list>
#include <map>
#include <memory>

namespace ORYTI
{
namespace WINDOWING
{

class CWindowSystemFactory
{
public:
  static std::unique_ptr<CWinSystemBase> CreateWindowSystem(const std::string& name);
  static std::list<std::string> GetWindowSystems();
  static void RegisterWindowSystem(
      const std::function<std::unique_ptr<CWinSystemBase>()>& createFunction,
      const std::string& name = "default");

private:
  static std::list<std::pair<std::string, std::function<std::unique_ptr<CWinSystemBase>()>>>
      m_windowSystems;
};

} // namespace WINDOWING
} // namespace ORYTI
