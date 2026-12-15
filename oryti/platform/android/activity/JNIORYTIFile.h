/*
 *  Copyright (C) 2018 Christian Browet
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "filesystem/File.h"

#include <memory>

#include <androidjni/JNIBase.h>

namespace jni
{

  class CJNIORYTIFile : public CJNIBase, public CJNIInterfaceImplem<CJNIORYTIFile>
  {
  public:
    CJNIORYTIFile();
    CJNIORYTIFile(const jni::jhobject &object) : CJNIBase(object) {}
    ~CJNIORYTIFile() override = default;

    static void RegisterNatives(JNIEnv* env);

  protected:
    bool m_eof = true;
    std::unique_ptr<XFILE::CFile> m_file;

    static jboolean _open(JNIEnv* env, jobject thiz, jstring path);
    static void _close(JNIEnv* env, jobject thiz);
    static jbyteArray _read(JNIEnv* env, jobject thiz);
    static jboolean _eof(JNIEnv* env, jobject thiz);
  };

}
