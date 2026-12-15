set(SOURCES Key.cpp
            KeyboardEasterEgg.cpp
            KeyboardLayout.cpp
            KeyboardLayoutManager.cpp
            KeyboardStat.cpp
            KeyboardTranslator.cpp
            ORYTI_keytable.cpp
)

set(HEADERS Key.h
            KeyboardEasterEgg.h
            KeyboardLayout.h
            KeyboardLayoutManager.h
            KeyboardStat.h
            KeyboardSymbols.h
            KeyboardTranslator.h
            KeyboardTypes.h
            KeyIDs.h
            ORYTI_keyboard.h
            ORYTI_keysym.h
            ORYTI_keytable.h
            ORYTI_vkeys.h
)

core_add_library(input_keyboard)
