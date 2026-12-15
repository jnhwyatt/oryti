/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "utils/EGLUtils.h"

namespace ORYTI
{
namespace WINDOWING
{
namespace LINUX
{

class CWinSystemEGL
{
public:
  CWinSystemEGL(EGLenum platform, std::string const& platformExtension);
  ~CWinSystemEGL() = default;

  EGLDisplay GetEGLDisplay() const;
  EGLSurface GetEGLSurface() const;
  EGLContext GetEGLContext() const;
  EGLConfig GetEGLConfig() const;

protected:
  CEGLContextUtils m_eglContext;
};

} // namespace LINUX
} // namespace WINDOWING
} // namespace ORYTI
