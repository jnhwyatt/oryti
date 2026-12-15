/*
 *  Copyright (C) 2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "JNIORYTIDisplayManagerDisplayListener.h"

#include "CompileInfo.h"
#include "ORYTIApp.h"

#include <androidjni/Context.h>
#include <androidjni/jutils-details.hpp>

using namespace jni;

static std::string s_className = std::string(CCompileInfo::GetClass()) + "/interfaces/ORYTIDisplayManagerDisplayListener";

CJNIORYTIDisplayManagerDisplayListener::CJNIORYTIDisplayManagerDisplayListener()
  : CJNIBase(s_className)
{
  m_object = new_object(CJNIContext::getClassLoader().loadClass(GetDotClassName(s_className)));
  m_object.setGlobal();
}

void CJNIORYTIDisplayManagerDisplayListener::RegisterNatives(JNIEnv* env)
{
  jclass cClass = env->FindClass(s_className.c_str());
  if(cClass)
  {
    JNINativeMethod methods[] =
    {
      {"_onDisplayAdded", "(I)V", reinterpret_cast<void*>(&CJNIORYTIDisplayManagerDisplayListener::_onDisplayAdded)},
      {"_onDisplayChanged", "(I)V", reinterpret_cast<void*>(&CJNIORYTIDisplayManagerDisplayListener::_onDisplayChanged)},
      {"_onDisplayRemoved", "(I)V", reinterpret_cast<void*>(&CJNIORYTIDisplayManagerDisplayListener::_onDisplayRemoved)},
    };

    env->RegisterNatives(cClass, methods, sizeof(methods)/sizeof(methods[0]));
  }
}

void CJNIORYTIDisplayManagerDisplayListener::_onDisplayAdded(JNIEnv *env, jobject context, jint displayId)
{
  static_cast<void>(env);
  static_cast<void>(context);

  CORYTIApp::Get().onDisplayAdded(displayId);
}

void CJNIORYTIDisplayManagerDisplayListener::_onDisplayChanged(JNIEnv *env, jobject context, jint displayId)
{
  static_cast<void>(env);
  static_cast<void>(context);

  CORYTIApp::Get().onDisplayChanged(displayId);
}

void CJNIORYTIDisplayManagerDisplayListener::_onDisplayRemoved(JNIEnv *env, jobject context, jint displayId)
{
  static_cast<void>(env);
  static_cast<void>(context);

  CORYTIApp::Get().onDisplayRemoved(displayId);
}
