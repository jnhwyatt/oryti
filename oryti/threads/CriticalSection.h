/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "threads/Lockables.h"

#if defined(TARGET_POSIX)
#include "platform/posix/threads/RecursiveMutex.h"

class CCriticalSection : public OrytiThreads::CountingLockable<OrytiThreads::CRecursiveMutex>
{
};

#elif defined(TARGET_WINDOWS)
#include <mutex>

class CCriticalSection : public OrytiThreads::CountingLockable<std::recursive_mutex>
{
};

#endif
