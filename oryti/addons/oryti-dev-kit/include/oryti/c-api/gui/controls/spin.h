/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_CONTROLS_SPIN_H
#define C_API_GUI_CONTROLS_SPIN_H

#include "../definitions.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef struct AddonToOrytiFuncTable_oryti_gui_control_spin
  {
    void (*set_visible)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, bool visible);
    void (*set_enabled)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, bool enabled);
    void (*set_text)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, const char* text);
    void (*reset)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);
    void (*set_type)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, int type);
    void (*add_string_label)(ORYTI_HANDLE orytiBase,
                             ORYTI_GUI_CONTROL_HANDLE handle,
                             const char* label,
                             const char* value);
    void (*set_string_value)(ORYTI_HANDLE orytiBase,
                             ORYTI_GUI_CONTROL_HANDLE handle,
                             const char* value);
    char* (*get_string_value)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);
    void (*add_int_label)(ORYTI_HANDLE orytiBase,
                          ORYTI_GUI_CONTROL_HANDLE handle,
                          const char* label,
                          int value);
    void (*set_int_range)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, int start, int end);
    void (*set_int_value)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, int value);
    int (*get_int_value)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);
    void (*set_float_range)(ORYTI_HANDLE orytiBase,
                            ORYTI_GUI_CONTROL_HANDLE handle,
                            float start,
                            float end);
    void (*set_float_value)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, float value);
    float (*get_float_value)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);
    void (*set_float_interval)(ORYTI_HANDLE orytiBase,
                               ORYTI_GUI_CONTROL_HANDLE handle,
                               float interval);
  } AddonToOrytiFuncTable_oryti_gui_control_spin;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_CONTROLS_SPIN_H */
