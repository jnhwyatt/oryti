# Auto generated CMakeLists.txt.
# See oryti/addons/oryti-dev-kit/tools/code-generator.py.

set(HEADERS
  ContextMenu.h
  ExtendedProgress.h
  FileBrowser.h
  Keyboard.h
  Numeric.h
  OK.h
  Progress.h
  Select.h
  TextViewer.h
  YesNo.h
)

if(HEADERS)
  core_add_devkit_header(oryti_gui_dialogs)
endif()
