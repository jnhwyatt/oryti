# Auto generated CMakeLists.txt.
# See oryti/addons/oryti-dev-kit/tools/code-generator.py.

set(HEADERS
  addon_base.h
  audio_engine.h
  filesystem.h
  general.h
  network.h
)

if(HEADERS)
  core_add_devkit_header(oryti_c-api)
endif()
