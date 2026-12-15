/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_DIALOGS_SELECT_H
#define C_API_GUI_DIALOGS_SELECT_H

#include "../definitions.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef struct AddonToOrytiFuncTable_oryti_gui_dialogSelect
  {
    int (*open)(ORYTI_HANDLE orytiBase,
                const char* heading,
                const char* entries[],
                unsigned int size,
                int selected,
                unsigned int autoclose);
    bool (*open_multi_select)(ORYTI_HANDLE orytiBase,
                              const char* heading,
                              const char* entryIDs[],
                              const char* entryNames[],
                              bool entriesSelected[],
                              unsigned int size,
                              unsigned int autoclose);
  } AddonToOrytiFuncTable_oryti_gui_dialogSelect;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_DIALOGS_SELECT_H */
