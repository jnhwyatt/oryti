/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_CONTROLS_FADE_LABEL_H
#define C_API_GUI_CONTROLS_FADE_LABEL_H

#include "../definitions.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef struct AddonToOrytiFuncTable_oryti_gui_control_fade_label
  {
    void (*set_visible)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, bool visible);
    void (*add_label)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, const char* text);
    char* (*get_label)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);
    void (*set_scrolling)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, bool scroll);
    void (*reset)(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);
  } AddonToOrytiFuncTable_oryti_gui_control_fade_label;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_CONTROLS_FADE_LABEL_H */
