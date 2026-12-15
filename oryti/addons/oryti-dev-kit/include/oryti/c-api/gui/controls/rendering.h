/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_CONTROLS_RENDERING_H
#define C_API_GUI_CONTROLS_RENDERING_H

#include "../definitions.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef struct AddonToOrytiFuncTable_oryti_gui_control_rendering
  {
    void (*set_callbacks)(
        ORYTI_HANDLE orytiBase,
        ORYTI_GUI_CONTROL_HANDLE handle,
        ORYTI_GUI_CLIENT_HANDLE clienthandle,
        bool (*createCB)(ORYTI_GUI_CLIENT_HANDLE, int, int, int, int, ADDON_HARDWARE_CONTEXT),
        void (*renderCB)(ORYTI_GUI_CLIENT_HANDLE),
        void (*stopCB)(ORYTI_GUI_CLIENT_HANDLE),
        bool (*dirtyCB)(ORYTI_GUI_CLIENT_HANDLE));
    void (*destroy)(void* orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);
  } AddonToOrytiFuncTable_oryti_gui_control_rendering;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_CONTROLS_RENDERING_H */
