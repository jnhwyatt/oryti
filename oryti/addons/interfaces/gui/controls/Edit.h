/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "addons/oryti-dev-kit/include/oryti/c-api/gui/controls/edit.h"

extern "C"
{

  struct AddonGlobalInterface;

  namespace ADDON
  {

  /*!
   * @brief Global gui Add-on to Oryti callback functions
   *
   * To hold general gui functions and initialize also all other gui related types not
   * related to a instance type and usable for every add-on type.
   *
   * Related add-on header is "./oryti/addons/oryti-dev-kit/include/oryti/gui/controls/Edit.h"
   */
  struct Interface_GUIControlEdit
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
    static void set_visible(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, bool visible);
    static void set_enabled(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, bool enabled);

    static void set_input_type(ORYTI_HANDLE orytiBase,
                               ORYTI_GUI_CONTROL_HANDLE handle,
                               int type,
                               const char* heading);

    static void set_label(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, const char* label);
    static char* get_label(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);

    static void set_text(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle, const char* text);
    static char* get_text(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);

    static void set_cursor_position(ORYTI_HANDLE orytiBase,
                                    ORYTI_GUI_CONTROL_HANDLE handle,
                                    unsigned int position);
    static unsigned int get_cursor_position(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);
    //@}
  };

  } /* namespace ADDON */
} /* extern "C" */
