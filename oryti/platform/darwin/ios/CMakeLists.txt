set(SOURCES IOSEAGLView.mm
            IOSExternalTouchController.mm
            IOSKeyboardView.mm
            IOSScreenManager.mm
            ORYTIController.mm)

set(HEADERS IOSEAGLView.h
            IOSExternalTouchController.h
            IOSKeyboardView.h
            IOSScreenManager.h
            ORYTIApplication.h
            ORYTIController.h)

core_add_library(platform_ios)
