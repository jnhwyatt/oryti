set(SOURCES Environment.cpp
            oryti.cpp)

set(HEADERS Environment.h
            Filesystem.h
            MessagePrinter.h
            Platform.h
            oryti.h)

core_add_library(platform_common)
