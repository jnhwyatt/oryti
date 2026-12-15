/*
 *  Copyright (C) 2012-2023 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <androidjni/JNIBase.h>

namespace jni
{

class CJNIORYTIBroadcastReceiver
{
public:
  static void RegisterNatives(JNIEnv* env);
};

} // namespace jni
