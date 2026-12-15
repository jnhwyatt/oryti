set(SOURCES CocoaInterface.mm
            CPUInfoOsx.cpp
            GPUInfoMacOS.cpp
            HotKeyController.mm
            MediaKeys.mm
            PlatformDarwinOSX.mm)

set(HEADERS CocoaInterface.h
            CPUInfoOsx.h
            GPUInfoMacOS.h
            HotKeyController.h
            MediaKeys.h
            PlatformDarwinOSX.h)

if(ENABLE_ORYTIHELPER)
  list(APPEND SOURCES ORYTIHelper.cpp)
  list(APPEND HEADERS ORYTIHelper.h)
endif()

core_add_library(platform_osx)
