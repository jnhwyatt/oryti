/*
 *  Copyright (C) 2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "JNIORYTITextureCache.h"

#include "CompileInfo.h"
#include "TextureCache.h"

#include <androidjni/Context.h>
#include <androidjni/jutils-details.hpp>

using namespace jni;

static std::string s_className = std::string(CCompileInfo::GetClass()) + "/ORYTITextureCache";

void CJNIORYTITextureCache::RegisterNatives(JNIEnv* env)
{
  jclass cClass = env->FindClass(s_className.c_str());
  if (cClass)
  {
    JNINativeMethod methods[] = {
        {"_unwrapImageURL", "(Ljava/lang/String;)Ljava/lang/String;",
         (void*)&CJNIORYTITextureCache::_unwrapImageURL},
    };

    env->RegisterNatives(cClass, methods, sizeof(methods) / sizeof(methods[0]));
  }
}

jstring CJNIORYTITextureCache::_unwrapImageURL(JNIEnv* env, jobject thiz, jstring image)
{
  std::string strImage = jcast<std::string>(jhstring::fromJNI(image));
  std::string responseData = CTextureUtils::UnwrapImageURL(strImage);

  jstring jres = env->NewStringUTF(responseData.c_str());
  return jres;
}
