/*
 *  Copyright (C) 2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <androidjni/JNIBase.h>

namespace jni
{

class CJNIORYTITextureCache : public CJNIBase
{
public:
  CJNIORYTITextureCache(const jni::jhobject& object) : CJNIBase(object) {}

  static void RegisterNatives(JNIEnv* env);

protected:
  ~CJNIORYTITextureCache() override = default;

  static jstring _unwrapImageURL(JNIEnv* env, jobject thiz, jstring image);
};

} // namespace jni
