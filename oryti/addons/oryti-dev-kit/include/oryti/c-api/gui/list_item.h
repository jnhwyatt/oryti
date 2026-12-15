/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_LIST_ITEM_H
#define C_API_GUI_LIST_ITEM_H

#include "definitions.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef struct AddonToOrytiFuncTable_oryti_gui_listItem
  {
    ORYTI_GUI_LISTITEM_HANDLE(*create)
    (ORYTI_HANDLE orytiBase, const char* label, const char* label2, const char* path);
    void (*destroy)(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle);

    char* (*get_label)(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle);
    void (*set_label)(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle, const char* label);
    char* (*get_label2)(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle);
    void (*set_label2)(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle, const char* label);
    char* (*get_art)(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle, const char* type);
    void (*set_art)(ORYTI_HANDLE orytiBase,
                    ORYTI_GUI_LISTITEM_HANDLE handle,
                    const char* type,
                    const char* image);
    char* (*get_path)(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle);
    void (*set_path)(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle, const char* path);
    char* (*get_property)(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle, const char* key);
    void (*set_property)(ORYTI_HANDLE orytiBase,
                         ORYTI_GUI_LISTITEM_HANDLE handle,
                         const char* key,
                         const char* value);
    void (*select)(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle, bool select);
    bool (*is_selected)(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle);
  } AddonToOrytiFuncTable_oryti_gui_listItem;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_LIST_ITEM_H */
