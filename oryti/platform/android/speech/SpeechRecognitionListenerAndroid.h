/*
 *  Copyright (C) 2012-2022 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "platform/android/activity/JNIORYTISpeechRecognitionListener.h"

#include <memory>

namespace speech
{
class ISpeechRecognitionListener;
}

class ISpeechRecognitionCallback;

class CSpeechRecognitionListenerAndroid : public jni::CJNIORYTISpeechRecognitionListener
{
public:
  CSpeechRecognitionListenerAndroid(
      const std::shared_ptr<speech::ISpeechRecognitionListener>& listener,
      ISpeechRecognitionCallback& callback);
  ~CSpeechRecognitionListenerAndroid() override;

  void onReadyForSpeech(CJNIBundle bundle) override;
  void onError(int error) override;
  void onResults(CJNIBundle bundle) override;

private:
  CSpeechRecognitionListenerAndroid() = delete;

  std::shared_ptr<speech::ISpeechRecognitionListener> m_listener;
  ISpeechRecognitionCallback& m_callback;
};
