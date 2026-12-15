# Auto generated CMakeLists.txt.
# See oryti/addons/oryti-dev-kit/tools/code-generator.py.

set(HEADERS
  $<$<STREQUAL:${CORE_SYSTEM_NAME},android>:System.h>
)

if(HEADERS)
  core_add_devkit_header(oryti_platform_android)
endif()
