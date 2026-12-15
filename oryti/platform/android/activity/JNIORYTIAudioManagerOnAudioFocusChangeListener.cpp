/*
 *  Copyright (C) 2016 Christian Browet
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "JNIORYTIAudioManagerOnAudioFocusChangeListener.h"

#include "CompileInfo.h"
#include "ORYTIApp.h"

#include <androidjni/Context.h>
#include <androidjni/jutils-details.hpp>

using namespace jni;

static std::string s_className = std::string(CCompileInfo::GetClass()) + "/interfaces/ORYTIAudioManagerOnAudioFocusChangeListener";

CJNIORYTIAudioManagerOnAudioFocusChangeListener::CJNIORYTIAudioManagerOnAudioFocusChangeListener()
  : CJNIBase(s_className)
{
  m_object = new_object(CJNIContext::getClassLoader().loadClass(GetDotClassName(s_className)));
  m_object.setGlobal();

  add_instance(m_object, this);
}

CJNIORYTIAudioManagerOnAudioFocusChangeListener::CJNIORYTIAudioManagerOnAudioFocusChangeListener(const CJNIORYTIAudioManagerOnAudioFocusChangeListener& other)
  : CJNIBase(other)
{
  add_instance(m_object, this);
}

CJNIORYTIAudioManagerOnAudioFocusChangeListener::~CJNIORYTIAudioManagerOnAudioFocusChangeListener()
{
  remove_instance(this);
}

void CJNIORYTIAudioManagerOnAudioFocusChangeListener::RegisterNatives(JNIEnv* env)
{
  jclass cClass = env->FindClass(s_className.c_str());
  if(cClass)
  {
    JNINativeMethod methods[] =
    {
      {"_onAudioFocusChange", "(I)V", (void*)&CJNIORYTIAudioManagerOnAudioFocusChangeListener::_onAudioFocusChange},
    };

    env->RegisterNatives(cClass, methods, sizeof(methods)/sizeof(methods[0]));
  }
}

void CJNIORYTIAudioManagerOnAudioFocusChangeListener::_onAudioFocusChange(JNIEnv *env, jobject thiz, jint focusChange)
{
  (void)env;

  CJNIORYTIAudioManagerOnAudioFocusChangeListener *inst = find_instance(thiz);
  if (inst)
    inst->onAudioFocusChange(focusChange);
}

void CJNIORYTIAudioManagerOnAudioFocusChangeListener::onAudioFocusChange(int focusChange)
{
  CORYTIApp::Get().onAudioFocusChange(focusChange);
}
