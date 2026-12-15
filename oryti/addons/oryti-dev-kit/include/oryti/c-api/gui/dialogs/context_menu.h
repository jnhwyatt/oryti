/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_DIALOGS_CONTEXT_MENU_H
#define C_API_GUI_DIALOGS_CONTEXT_MENU_H

#include "../definitions.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef struct AddonToOrytiFuncTable_oryti_gui_dialogContextMenu
  {
    int (*open)(ORYTI_HANDLE orytiBase,
                const char* heading,
                const char* entries[],
                unsigned int size);
  } AddonToOrytiFuncTable_oryti_gui_dialogContextMenu;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_DIALOGS_CONTEXT_MENU_H */
