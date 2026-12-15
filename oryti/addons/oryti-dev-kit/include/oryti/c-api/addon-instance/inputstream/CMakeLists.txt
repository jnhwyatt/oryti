# Auto generated CMakeLists.txt.
# See oryti/addons/oryti-dev-kit/tools/code-generator.py.

set(HEADERS
  demux_packet.h
  stream_codec.h
  stream_constants.h
  stream_crypto.h
  timing_constants.h
)

if(HEADERS)
  core_add_devkit_header(oryti_c-api_addon-instance_inputstream)
endif()
