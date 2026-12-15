/*
 *  Copyright (C) 2012-2022 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

namespace jni
{
class CJNIORYTISpeechRecognitionListener;
}

class ISpeechRecognitionCallback
{
public:
  virtual ~ISpeechRecognitionCallback() = default;
  virtual void SpeechRecognitionDone(jni::CJNIORYTISpeechRecognitionListener* listener) = 0;
};
