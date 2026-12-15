/*
 *  Copyright (C) 2016 Christian Browet
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <androidjni/JNIBase.h>
#include <androidjni/SurfaceTexture.h>

namespace jni
{

class CJNIORYTISurfaceTextureOnFrameAvailableListener : public CJNISurfaceTextureOnFrameAvailableListener, public CJNIInterfaceImplem<CJNIORYTISurfaceTextureOnFrameAvailableListener>
{
public:
  CJNIORYTISurfaceTextureOnFrameAvailableListener();
  CJNIORYTISurfaceTextureOnFrameAvailableListener(const CJNIORYTISurfaceTextureOnFrameAvailableListener& other);
  CJNIORYTISurfaceTextureOnFrameAvailableListener(const jni::jhobject &object) : CJNIBase(object) {}
  ~CJNIORYTISurfaceTextureOnFrameAvailableListener() override;

  static void RegisterNatives(JNIEnv* env);

  void onFrameAvailable(CJNISurfaceTexture) override {}

protected:
  static void _onFrameAvailable(JNIEnv* env, jobject thiz, jobject surface);
};

} // namespace jni
