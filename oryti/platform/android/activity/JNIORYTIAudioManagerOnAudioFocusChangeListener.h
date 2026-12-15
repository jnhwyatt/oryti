/*
 *  Copyright (C) 2016 Christian Browet
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <androidjni/AudioManager.h>
#include <androidjni/JNIBase.h>

namespace jni
{

class CJNIORYTIAudioManagerOnAudioFocusChangeListener : public CJNIAudioManagerAudioFocusChangeListener, public CJNIInterfaceImplem<CJNIORYTIAudioManagerOnAudioFocusChangeListener>
{
public:
  CJNIORYTIAudioManagerOnAudioFocusChangeListener();
  CJNIORYTIAudioManagerOnAudioFocusChangeListener(const CJNIORYTIAudioManagerOnAudioFocusChangeListener& other);
  explicit CJNIORYTIAudioManagerOnAudioFocusChangeListener(const jni::jhobject &object) : CJNIBase(object) {}
  ~CJNIORYTIAudioManagerOnAudioFocusChangeListener() override;

  static void RegisterNatives(JNIEnv* env);

  void onAudioFocusChange(int focusChange) override;

protected:
  static void _onAudioFocusChange(JNIEnv* env, jobject thiz, jint focusChange);
};

} // namespace jni
