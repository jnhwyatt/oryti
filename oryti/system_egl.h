/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#if defined(TARGET_LINUX) || defined(TARGET_FREEBSD)

#if defined(WL_EGL_PLATFORM)
#undef WL_EGL_PLATFORM
#define ORYTI_WL_EGL_PLATFORM
#endif

#if defined(__GBM__)
#undef __GBM__
#define ORYTI__GBM__
#endif

#if defined(USE_X11)
#undef USE_X11
#define ORYTI_USE_X11
#endif

#define EGL_NO_X11
#define MESA_EGL_NO_X11_HEADERS
#endif

#include <EGL/egl.h>

#if defined(TARGET_LINUX) || defined(TARGET_FREEBSD)

#if defined(ORYTI_WL_EGL_PLATFORM)
#undef ORYTI_WL_EGL_PLATFORM
#define WL_EGL_PLATFORM
#endif

#if defined(ORYTI__GBM__)
#undef ORYTI__GBM__
#define __GBM__
#endif

#if defined(ORYTI_USE_X11)
#undef ORYTI_USE_X11
#define USE_X11
#endif

#endif
