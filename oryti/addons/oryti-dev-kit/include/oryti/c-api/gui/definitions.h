/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_DEFINITIONS_H
#define C_API_GUI_DEFINITIONS_H

#include "../addon_base.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef void* ORYTI_GUI_HANDLE;
  typedef void* ORYTI_GUI_CLIENT_HANDLE;
  typedef void* ORYTI_GUI_CONTROL_HANDLE;
  typedef void* ORYTI_GUI_LISTITEM_HANDLE;
  typedef void* ORYTI_GUI_WINDOW_HANDLE;

  typedef struct AddonToOrytiFuncTable_oryti_gui
  {
    struct AddonToOrytiFuncTable_oryti_gui_general* general;
    struct AddonToOrytiFuncTable_oryti_gui_control_button* control_button;
    struct AddonToOrytiFuncTable_oryti_gui_control_edit* control_edit;
    struct AddonToOrytiFuncTable_oryti_gui_control_fade_label* control_fade_label;
    struct AddonToOrytiFuncTable_oryti_gui_control_label* control_label;
    struct AddonToOrytiFuncTable_oryti_gui_control_image* control_image;
    struct AddonToOrytiFuncTable_oryti_gui_control_progress* control_progress;
    struct AddonToOrytiFuncTable_oryti_gui_control_radio_button* control_radio_button;
    struct AddonToOrytiFuncTable_oryti_gui_control_rendering* control_rendering;
    struct AddonToOrytiFuncTable_oryti_gui_control_settings_slider* control_settings_slider;
    struct AddonToOrytiFuncTable_oryti_gui_control_slider* control_slider;
    struct AddonToOrytiFuncTable_oryti_gui_control_spin* control_spin;
    struct AddonToOrytiFuncTable_oryti_gui_control_text_box* control_text_box;
    ORYTI_HANDLE control_dummy1;
    ORYTI_HANDLE control_dummy2;
    ORYTI_HANDLE control_dummy3;
    ORYTI_HANDLE control_dummy4;
    ORYTI_HANDLE control_dummy5;
    ORYTI_HANDLE control_dummy6;
    ORYTI_HANDLE control_dummy7;
    ORYTI_HANDLE control_dummy8;
    ORYTI_HANDLE control_dummy9;
    ORYTI_HANDLE control_dummy10; /* This and above used to add new controls */
    struct AddonToOrytiFuncTable_oryti_gui_dialogContextMenu* dialogContextMenu;
    struct AddonToOrytiFuncTable_oryti_gui_dialogExtendedProgress* dialogExtendedProgress;
    struct AddonToOrytiFuncTable_oryti_gui_dialogFileBrowser* dialogFileBrowser;
    struct AddonToOrytiFuncTable_oryti_gui_dialogKeyboard* dialogKeyboard;
    struct AddonToOrytiFuncTable_oryti_gui_dialogNumeric* dialogNumeric;
    struct AddonToOrytiFuncTable_oryti_gui_dialogOK* dialogOK;
    struct AddonToOrytiFuncTable_oryti_gui_dialogProgress* dialogProgress;
    struct AddonToOrytiFuncTable_oryti_gui_dialogSelect* dialogSelect;
    struct AddonToOrytiFuncTable_oryti_gui_dialogTextViewer* dialogTextViewer;
    struct AddonToOrytiFuncTable_oryti_gui_dialogYesNo* dialogYesNo;
    ORYTI_HANDLE dialog_dummy1;
    ORYTI_HANDLE dialog_dummy2;
    ORYTI_HANDLE dialog_dummy3;
    ORYTI_HANDLE dialog_dummy4;
    ORYTI_HANDLE dialog_dummy5;
    ORYTI_HANDLE dialog_dummy6;
    ORYTI_HANDLE dialog_dummy7;
    ORYTI_HANDLE dialog_dummy8;
    ORYTI_HANDLE dialog_dummy9;
    ORYTI_HANDLE dialog_dummy10; /* This and above used to add new dialogs */
    struct AddonToOrytiFuncTable_oryti_gui_listItem* listItem;
    struct AddonToOrytiFuncTable_oryti_gui_window* window;
  } AddonToOrytiFuncTable_oryti_gui;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_DEFINITIONS_H */
