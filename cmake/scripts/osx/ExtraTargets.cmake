# ORYTIHelper
if(ENABLE_ORYTIHELPER)
  add_subdirectory(${CMAKE_SOURCE_DIR}/tools/EventClients/Clients/OSXRemote build/ORYTIHelper)
  add_dependencies(${APP_NAME_LC} ORYTIHelper)
endif()
