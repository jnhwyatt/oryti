/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_WINDOW_H
#define C_API_GUI_WINDOW_H

#include "definitions.h"
#include "input/action_ids.h"

#include <stddef.h>

#define ADDON_MAX_CONTEXT_ENTRIES 20
#define ADDON_MAX_CONTEXT_ENTRY_NAME_LENGTH 80

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef struct gui_context_menu_pair
  {
    unsigned int id;
    char name[ADDON_MAX_CONTEXT_ENTRY_NAME_LENGTH];
  } gui_context_menu_pair;

  typedef struct AddonToOrytiFuncTable_oryti_gui_window
  {
    /* Window creation functions */
    ORYTI_GUI_WINDOW_HANDLE(*create)
    (ORYTI_HANDLE orytiBase,
     const char* xml_filename,
     const char* default_skin,
     bool as_dialog,
     bool is_media);
    void (*destroy)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle);

    void (*set_callbacks)(ORYTI_HANDLE orytiBase,
                          ORYTI_GUI_WINDOW_HANDLE handle,
                          ORYTI_GUI_CLIENT_HANDLE clienthandle,
                          bool (*CBInit)(ORYTI_GUI_CLIENT_HANDLE),
                          bool (*CBFocus)(ORYTI_GUI_CLIENT_HANDLE, int),
                          bool (*CBClick)(ORYTI_GUI_CLIENT_HANDLE, int),
                          bool (*CBOnAction)(ORYTI_GUI_CLIENT_HANDLE, enum ADDON_ACTION),
                          void (*CBGetContextButtons)(
                              ORYTI_GUI_CLIENT_HANDLE, int, gui_context_menu_pair*, unsigned int*),
                          bool (*CBOnContextButton)(ORYTI_GUI_CLIENT_HANDLE, int, unsigned int));
    bool (*show)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle);
    bool (*close)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle);
    bool (*do_modal)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle);

    /* Window control functions */
    bool (*set_focus_id)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    int (*get_focus_id)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle);
    void (*set_control_label)(ORYTI_HANDLE orytiBase,
                              ORYTI_GUI_WINDOW_HANDLE handle,
                              int control_id,
                              const char* label);
    void (*set_control_visible)(ORYTI_HANDLE orytiBase,
                                ORYTI_GUI_WINDOW_HANDLE handle,
                                int control_id,
                                bool visible);
    void (*set_control_selected)(ORYTI_HANDLE orytiBase,
                                 ORYTI_GUI_WINDOW_HANDLE handle,
                                 int control_id,
                                 bool selected);

    /* Window property functions */
    void (*set_property)(ORYTI_HANDLE orytiBase,
                         ORYTI_GUI_WINDOW_HANDLE handle,
                         const char* key,
                         const char* value);
    void (*set_property_int)(ORYTI_HANDLE orytiBase,
                             ORYTI_GUI_WINDOW_HANDLE handle,
                             const char* key,
                             int value);
    void (*set_property_bool)(ORYTI_HANDLE orytiBase,
                              ORYTI_GUI_WINDOW_HANDLE handle,
                              const char* key,
                              bool value);
    void (*set_property_double)(ORYTI_HANDLE orytiBase,
                                ORYTI_GUI_WINDOW_HANDLE handle,
                                const char* key,
                                double value);
    char* (*get_property)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, const char* key);
    int (*get_property_int)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, const char* key);
    bool (*get_property_bool)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, const char* key);
    double (*get_property_double)(ORYTI_HANDLE orytiBase,
                                  ORYTI_GUI_WINDOW_HANDLE handle,
                                  const char* key);
    void (*clear_properties)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle);
    void (*clear_property)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, const char* key);

    /* List item functions */
    void (*clear_item_list)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle);
    void (*add_list_item)(ORYTI_HANDLE orytiBase,
                          ORYTI_GUI_WINDOW_HANDLE handle,
                          ORYTI_GUI_LISTITEM_HANDLE item,
                          int list_position);
    void (*remove_list_item_from_position)(ORYTI_HANDLE orytiBase,
                                           ORYTI_GUI_WINDOW_HANDLE handle,
                                           int list_position);
    void (*remove_list_item)(ORYTI_HANDLE orytiBase,
                             ORYTI_GUI_WINDOW_HANDLE handle,
                             ORYTI_GUI_LISTITEM_HANDLE item);
    ORYTI_GUI_LISTITEM_HANDLE(*get_list_item)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int list_position);
    void (*set_current_list_position)(ORYTI_HANDLE orytiBase,
                                      ORYTI_GUI_WINDOW_HANDLE handle,
                                      int list_position);
    int (*get_current_list_position)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle);
    int (*get_list_size)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle);
    void (*set_container_property)(ORYTI_HANDLE orytiBase,
                                   ORYTI_GUI_WINDOW_HANDLE handle,
                                   const char* key,
                                   const char* value);
    void (*set_container_content)(ORYTI_HANDLE orytiBase,
                                  ORYTI_GUI_WINDOW_HANDLE handle,
                                  const char* value);
    int (*get_current_container_id)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle);

    /* Various functions */
    void (*mark_dirty_region)(ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle);

    /* GUI control access functions */
    ORYTI_GUI_CONTROL_HANDLE(*get_control_button)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_edit)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_fade_label)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_image)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_label)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_progress)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_radio_button)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_render_addon)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_settings_slider)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_slider)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_spin)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_text_box)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_dummy1)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_dummy2)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_dummy3)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_dummy4)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_dummy5)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_dummy6)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_dummy7)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_dummy8)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_dummy9)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    ORYTI_GUI_CONTROL_HANDLE(*get_control_dummy10)
    (ORYTI_HANDLE orytiBase, ORYTI_GUI_WINDOW_HANDLE handle, int control_id);
    /* This above used to add new get_control_* functions */
  } AddonToOrytiFuncTable_oryti_gui_window;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_WINDOW_H */
