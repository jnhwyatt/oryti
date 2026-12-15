/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_DIALOGS_EXTENDED_PROGRESS_H
#define C_API_GUI_DIALOGS_EXTENDED_PROGRESS_H

#include "../definitions.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef struct AddonToOrytiFuncTable_oryti_gui_dialogExtendedProgress
  {
    ORYTI_GUI_HANDLE (*new_dialog)(ORYTI_HANDLE orytiBase, const char* title);
    void (*delete_dialog)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    char* (*get_title)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    void (*set_title)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, const char* title);
    char* (*get_text)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    void (*set_text)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, const char* text);
    bool (*is_finished)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    void (*mark_finished)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    float (*get_percentage)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    void (*set_percentage)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, float percentage);
    void (*set_progress)(ORYTI_HANDLE orytiBase,
                         ORYTI_GUI_HANDLE handle,
                         int currentItem,
                         int itemCount);
  } AddonToOrytiFuncTable_oryti_gui_dialogExtendedProgress;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_DIALOGS_EXTENDED_PROGRESS_H */
