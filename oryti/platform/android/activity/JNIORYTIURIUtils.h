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

  class CJNIORYTIURIUtils : public CJNIBase
  {
  public:
	CJNIORYTIURIUtils(const jni::jhobject &object) : CJNIBase(object) {}

    static void RegisterNatives(JNIEnv* env);


  protected:
    ~CJNIORYTIURIUtils() override = default;

    static jstring _substitutePath(JNIEnv* env, jobject thiz, jstring path);

  };

}
