set(SOURCES android_main.cpp
            AndroidFeatures.cpp
            AndroidJoyStick.cpp
            AndroidKey.cpp
            AndroidMouse.cpp
            AndroidTouch.cpp
            EventLoop.cpp
            JNIMainActivity.cpp
            JNIORYTIMainView.cpp
            JNIORYTIMediaSession.cpp
            JNIORYTIVideoView.cpp
            JNIORYTIAudioManagerOnAudioFocusChangeListener.cpp
            JNIORYTISurfaceTextureOnFrameAvailableListener.cpp
            JNIORYTINsdManagerDiscoveryListener.cpp
            JNIORYTINsdManagerRegistrationListener.cpp
            JNIORYTINsdManagerResolveListener.cpp
            JNIORYTIJsonHandler.cpp
            JNIORYTIFile.cpp
            JNIORYTITextureCache.cpp
            JNIORYTIURIUtils.cpp
            JNIORYTIDisplayManagerDisplayListener.cpp
            JNIORYTISpeechRecognitionListener.cpp
            JNIORYTIConnectivityManagerNetworkCallback.cpp
            JNIORYTIBroadcastReceiver.cpp
            ${NDKROOT}/sources/android/native_app_glue/android_native_app_glue.c
            ${NDKROOT}/sources/android/cpufeatures/cpu-features.c)

set(HEADERS AndroidFeatures.h
            AndroidJoyStick.h
            AndroidKey.h
            AndroidMouse.h
            AndroidTouch.h
            EventLoop.h
            IActivityHandler.h
            JNIMainActivity.h
            JNIORYTIMainView.h
            JNIORYTIMediaSession.h
            JNIORYTIVideoView.h
            JNIORYTIAudioManagerOnAudioFocusChangeListener.h
            JNIORYTISurfaceTextureOnFrameAvailableListener.h
            JNIORYTINsdManagerDiscoveryListener.h
            JNIORYTINsdManagerRegistrationListener.h
            JNIORYTINsdManagerResolveListener.h
            JNIORYTIJsonHandler.h
            JNIORYTIFile.h
            JNIORYTITextureCache.h
            JNIORYTIURIUtils.h
            JNIORYTIDisplayManagerDisplayListener.h
            JNIORYTISpeechRecognitionListener.h
            JNIORYTIConnectivityManagerNetworkCallback.h
            JNIORYTIBroadcastReceiver.h
            ORYTIApp.h)

core_add_library(platform_android_activity)
target_include_directories(${CORE_LIBRARY} SYSTEM
                           PRIVATE ${NDKROOT}/sources/android/native_app_glue
                                   ${NDKROOT}/sources/android/cpufeatures)
