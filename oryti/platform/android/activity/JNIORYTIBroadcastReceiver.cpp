/*
 *  Copyright (C) 2012-2023 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "JNIORYTIBroadcastReceiver.h"

#include "CompileInfo.h"

#include <androidjni/BroadcastReceiver.h>

using namespace jni;

namespace
{

static std::string className = std::string(CCompileInfo::GetClass()) + "/ORYTIBroadcastReceiver";

} // namespace

void CJNIORYTIBroadcastReceiver::RegisterNatives(JNIEnv* env)
{
  jclass cClass = env->FindClass(className.c_str());
  if (cClass)
  {
    JNINativeMethod methods[] = {
        {"_onReceive", "(Landroid/content/Intent;)V",
         reinterpret_cast<void*>(&CJNIBroadcastReceiver::_onReceive)},
    };

    env->RegisterNatives(cClass, methods, sizeof(methods) / sizeof(methods[0]));
  }
}
