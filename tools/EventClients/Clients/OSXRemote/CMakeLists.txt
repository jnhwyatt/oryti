if(ENABLE_ORYTIHELPER)
  list(APPEND CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake/modules)

  set(SOURCES oryticlientwrapper.mm
              orytihelper_main.mm
              ORYTIHelper.m
              HIDRemote/HIDRemote.m)

  set(HEADERS ORYTIDebugHelpers.h)

  add_executable(ORYTIHelper ${SOURCES} ${HEADERS})
  set_target_properties(ORYTIHelper PROPERTIES
                                   RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/tools/darwin/runtime
                                   RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/tools/darwin/runtime
                                   RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/tools/darwin/runtime
                                   FOLDER Tools)
  target_link_libraries(ORYTIHelper
                        PRIVATE ${SYSTEM_LDFLAGS}
                                "-framework IOKit"
                                "-framework Carbon"
                                "-framework Cocoa")
endif()
