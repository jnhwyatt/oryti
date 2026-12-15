/*
 *  Copyright (C) 2012-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "EventLoop.h"
#include "ORYTIApp.h"

#include "platform/android/activity/JNIMainActivity.h"
#include "platform/android/activity/JNIORYTIAudioManagerOnAudioFocusChangeListener.h"
#include "platform/android/activity/JNIORYTIBroadcastReceiver.h"
#include "platform/android/activity/JNIORYTIConnectivityManagerNetworkCallback.h"
#include "platform/android/activity/JNIORYTIDisplayManagerDisplayListener.h"
#include "platform/android/activity/JNIORYTIFile.h"
#include "platform/android/activity/JNIORYTIJsonHandler.h"
#include "platform/android/activity/JNIORYTIMainView.h"
#include "platform/android/activity/JNIORYTIMediaSession.h"
#include "platform/android/activity/JNIORYTINsdManagerDiscoveryListener.h"
#include "platform/android/activity/JNIORYTINsdManagerRegistrationListener.h"
#include "platform/android/activity/JNIORYTINsdManagerResolveListener.h"
#include "platform/android/activity/JNIORYTISpeechRecognitionListener.h"
#include "platform/android/activity/JNIORYTISurfaceTextureOnFrameAvailableListener.h"
#include "platform/android/activity/JNIORYTITextureCache.h"
#include "platform/android/activity/JNIORYTIURIUtils.h"
#include "platform/android/activity/JNIORYTIVideoView.h"

#include <stdint.h>
#include <stdio.h>
#include <thread>

#include <unistd.h>

using namespace jni;

namespace
{

class LogRedirector
{
  // redirect stdout / stderr to logcat
  // based on https://codelab.wordpress.com/2014/11/03/how-to-use-standard-output-streams-for-logging-in-android-apps/

public:
  LogRedirector()
  {
    // make stdout line-buffered and stderr unbuffered
    setvbuf(stdout, 0, _IOLBF, 0);
    setvbuf(stderr, 0, _IONBF, 0);

    // spawn the logging thread
    std::thread thread(&LogRedirector::Run);
    thread.detach();
  }

private:
  static void Run()
  {
    // create a pipe and redirect stdout and stderr
    int pfds[2];
    pipe(pfds);
    dup2(pfds[1], STDOUT_FILENO);
    dup2(pfds[1], STDERR_FILENO);

    ssize_t rdsz;
    char buf[128];
    while ((rdsz = read(pfds[0], buf, sizeof(buf) - 1)) > 0)
    {
      if (buf[rdsz - 1] == '\n')
        --rdsz;

      buf[rdsz] = 0; // add null-terminator
      __android_log_write(ANDROID_LOG_DEBUG, "Oryti", buf);
    }
  }
};

LogRedirector g_LogRedirector;

} // namespace

extern void android_main(struct android_app* state)
{
  {
    CEventLoop eventLoop(state);
    IInputHandler inputHandler;
    CORYTIApp& theApp = CORYTIApp::Create(state->activity, inputHandler);
    if (theApp.isValid())
    {
      eventLoop.run(theApp, inputHandler);
      theApp.Quit();
    }
    else
      CORYTIApp::android_printf("android_main: setup failed");

    CORYTIApp::android_printf("android_main: Exiting");

    CORYTIApp::Destroy();
  }
  // We need to call exit() so that all loaded libraries are properly unloaded
  // otherwise on the next start of the Activity android will simply re-use
  // those loaded libs in the state they were in when we quit Oryti last time
  // which will lead to crashes because of global/static classes that haven't
  // been properly uninitialized
  exit(0);
}

extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM *vm, void *reserved)
{
  jint version = JNI_VERSION_1_6;
  JNIEnv* env;
  if (vm->GetEnv(reinterpret_cast<void**>(&env), version) != JNI_OK)
    return -1;

  CJNIMainActivity::RegisterNatives(env);
  CJNIORYTIAudioManagerOnAudioFocusChangeListener::RegisterNatives(env);
  CJNIORYTIBroadcastReceiver::RegisterNatives(env);
  CJNIORYTIConnectivityManagerNetworkCallback::RegisterNatives(env);
  CJNIORYTIDisplayManagerDisplayListener::RegisterNatives(env);
  CJNIORYTIFile::RegisterNatives(env);
  CJNIORYTIJsonHandler::RegisterNatives(env);
  CJNIORYTIMainView::RegisterNatives(env);
  CJNIORYTIMediaSession::RegisterNatives(env);
  CJNIORYTINsdManagerDiscoveryListener::RegisterNatives(env);
  CJNIORYTINsdManagerRegistrationListener::RegisterNatives(env);
  CJNIORYTINsdManagerResolveListener::RegisterNatives(env);
  CJNIORYTISpeechRecognitionListener::RegisterNatives(env);
  CJNIORYTISurfaceTextureOnFrameAvailableListener::RegisterNatives(env);
  CJNIORYTITextureCache::RegisterNatives(env);
  CJNIORYTIURIUtils::RegisterNatives(env);
  CJNIORYTIVideoView::RegisterNatives(env);

  return version;
}
