/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "addons/oryti-dev-kit/include/oryti/c-api/gui/list_item.h"

extern "C"
{

  struct AddonGlobalInterface;

  namespace ADDON
  {

  /*!
   * @brief Global gui Add-on to Oryti callback functions
   *
   * To hold functions not related to a instance type and usable for
   * every add-on type.
   *
   * Related add-on header is "./oryti/addons/oryti-dev-kit/include/oryti/gui/ListItem.h"
   */
  struct Interface_GUIListItem
  {
    static void Init(AddonGlobalInterface* addonInterface);
    static void DeInit(AddonGlobalInterface* addonInterface);

    /*!
     * @brief callback functions from add-on to oryti
     *
     * @note To add a new function use the "_" style to directly identify an
     * add-on callback function. Everything with CamelCase is only to be used
     * in Oryti.
     *
     * The parameter `orytiBase` is used to become the pointer for a `CAddonDll`
     * class.
     */
    //@{
    static ORYTI_GUI_LISTITEM_HANDLE create(ORYTI_HANDLE orytiBase,
                                           const char* label,
                                           const char* label2,
                                           const char* path);
    static void destroy(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle);
    static char* get_label(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle);
    static void set_label(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle, const char* label);
    static char* get_label2(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle);
    static void set_label2(ORYTI_HANDLE orytiBase,
                           ORYTI_GUI_LISTITEM_HANDLE handle,
                           const char* label);
    static char* get_art(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle, const char* type);
    static void set_art(ORYTI_HANDLE orytiBase,
                        ORYTI_GUI_LISTITEM_HANDLE handle,
                        const char* type,
                        const char* image);
    static char* get_path(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle);
    static void set_path(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle, const char* path);
    static char* get_property(ORYTI_HANDLE orytiBase,
                              ORYTI_GUI_LISTITEM_HANDLE handle,
                              const char* key);
    static void set_property(ORYTI_HANDLE orytiBase,
                             ORYTI_GUI_LISTITEM_HANDLE handle,
                             const char* key,
                             const char* value);
    static void select(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle, bool select);
    static bool is_selected(ORYTI_HANDLE orytiBase, ORYTI_GUI_LISTITEM_HANDLE handle);
    //@}
  };

  } /* namespace ADDON */
} /* extern "C" */
