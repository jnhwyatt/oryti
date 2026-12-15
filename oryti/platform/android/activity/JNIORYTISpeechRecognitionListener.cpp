/*
 *  Copyright (C) 2012-2022 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "JNIORYTISpeechRecognitionListener.h"

#include "CompileInfo.h"
#include "utils/log.h"

#include <androidjni/Context.h>
#include <androidjni/jutils-details.hpp>

using namespace jni;

static std::string s_className =
    std::string(CCompileInfo::GetClass()) + "/interfaces/ORYTISpeechRecognitionListener";

void CJNIORYTISpeechRecognitionListener::RegisterNatives(JNIEnv* env)
{
  jclass cClass = env->FindClass(s_className.c_str());
  if (cClass)
  {
    JNINativeMethod methods[] = {
        {"_onReadyForSpeech", "(Landroid/os/Bundle;)V",
         reinterpret_cast<void*>(&CJNIORYTISpeechRecognitionListener::_onReadyForSpeech)},
        {"_onError", "(I)V", reinterpret_cast<void*>(&CJNIORYTISpeechRecognitionListener::_onError)},
        {"_onResults", "(Landroid/os/Bundle;)V",
         reinterpret_cast<void*>(&CJNIORYTISpeechRecognitionListener::_onResults)},
    };

    env->RegisterNatives(cClass, methods, sizeof(methods) / sizeof(methods[0]));
  }
}

CJNIORYTISpeechRecognitionListener::CJNIORYTISpeechRecognitionListener() : CJNIBase(s_className)
{
  m_object = new_object(CJNIContext::getClassLoader().loadClass(GetDotClassName(s_className)));
  m_object.setGlobal();

  add_instance(m_object, this);
}

CJNIORYTISpeechRecognitionListener::~CJNIORYTISpeechRecognitionListener()
{
  remove_instance(this);
}

void CJNIORYTISpeechRecognitionListener::_onReadyForSpeech(JNIEnv* env, jobject thiz, jobject bundle)
{
  CJNIORYTISpeechRecognitionListener* inst = find_instance(thiz);
  if (inst)
    inst->onReadyForSpeech(CJNIBundle(jhobject::fromJNI(bundle)));
  else
    CLog::LogF(LOGERROR, "Cannot find speech recognizer listener instance");
}

void CJNIORYTISpeechRecognitionListener::_onError(JNIEnv* env, jobject thiz, jint i)
{
  CLog::LogF(LOGERROR, "Speech recognition error: {}", i);

  CJNIORYTISpeechRecognitionListener* inst = find_instance(thiz);
  if (inst)
    inst->onError(i);
  else
    CLog::LogF(LOGERROR, "Cannot find speech recognizer listener instance");
}

void CJNIORYTISpeechRecognitionListener::_onResults(JNIEnv* env, jobject thiz, jobject bundle)
{
  CJNIORYTISpeechRecognitionListener* inst = find_instance(thiz);
  if (inst)
    inst->onResults(CJNIBundle(jhobject::fromJNI(bundle)));
  else
    CLog::LogF(LOGERROR, "Cannot find speech recognizer listener instance");
}
