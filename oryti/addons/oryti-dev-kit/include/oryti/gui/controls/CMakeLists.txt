# Auto generated CMakeLists.txt.
# See oryti/addons/oryti-dev-kit/tools/code-generator.py.

set(HEADERS
  Button.h
  Edit.h
  FadeLabel.h
  Image.h
  Label.h
  Progress.h
  RadioButton.h
  Rendering.h
  SettingsSlider.h
  Slider.h
  Spin.h
  TextBox.h
)

if(HEADERS)
  core_add_devkit_header(oryti_gui_controls)
endif()
