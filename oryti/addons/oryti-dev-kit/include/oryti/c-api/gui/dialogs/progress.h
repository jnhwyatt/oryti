/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_DIALOGS_PROGRESS_H
#define C_API_GUI_DIALOGS_PROGRESS_H

#include "../definitions.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef struct AddonToOrytiFuncTable_oryti_gui_dialogProgress
  {
    ORYTI_GUI_HANDLE (*new_dialog)(ORYTI_HANDLE orytiBase);
    void (*delete_dialog)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    void (*open)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    void (*set_heading)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, const char* heading);
    void (*set_line)(ORYTI_HANDLE orytiBase,
                     ORYTI_GUI_HANDLE handle,
                     unsigned int lineNo,
                     const char* line);
    void (*set_can_cancel)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, bool canCancel);
    bool (*is_canceled)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    void (*set_percentage)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, int percentage);
    int (*get_percentage)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    void (*show_progress_bar)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, bool pnOff);
    void (*set_progress_max)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, int max);
    void (*set_progress_advance)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, int nSteps);
    bool (*abort)(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
  } AddonToOrytiFuncTable_oryti_gui_dialogProgress;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_DIALOGS_PROGRESS_H */
