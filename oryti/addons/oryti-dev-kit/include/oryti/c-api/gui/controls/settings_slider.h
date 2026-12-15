/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_CONTROLS_SETTINGS_SLIDER_H
#define C_API_GUI_CONTROLS_SETTINGS_SLIDER_H

#include "../definitions.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef struct AddonToOrytiFuncTable_oryti_gui_control_settings_slider
  {
    void (*set_visible)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, bool visible);
    void (*set_enabled)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, bool enabled);
    void (*set_text)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, const char* label);
    void (*reset)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);
    void (*set_int_range)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, int start, int end);
    void (*set_int_value)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, int value);
    int (*get_int_value)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);
    void (*set_int_interval)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, int interval);
    void (*set_percentage)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, float percent);
    float (*get_percentage)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);
    void (*set_float_range)(ORYTI_HANDLE orytiBase,
                            ORYTI_GUI_CONTROL_HANDLE handle,
                            float start,
                            float end);
    void (*set_float_value)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, float value);
    float (*get_float_value)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);
    void (*set_float_interval)(ORYTI_HANDLE orytiBase,
                               ORYTI_GUI_CONTROL_HANDLE handle,
                               float interval);
  } AddonToOrytiFuncTable_oryti_gui_control_settings_slider;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_CONTROLS_SETTINGS_SLIDER_H */
