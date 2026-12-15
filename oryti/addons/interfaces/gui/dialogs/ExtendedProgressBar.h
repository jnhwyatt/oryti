/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "addons/oryti-dev-kit/include/oryti/c-api/gui/dialogs/extended_progress.h"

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
   * Related add-on header is "./oryti/addons/oryti-dev-kit/include/oryti/gui/dialogs/ExtendedProgress.h"
   */
  struct Interface_GUIDialogExtendedProgress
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
    static ORYTI_GUI_HANDLE new_dialog(ORYTI_HANDLE orytiBase, const char* title);
    static void delete_dialog(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    static char* get_title(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    static void set_title(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, const char* title);
    static char* get_text(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    static void set_text(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, const char* text);
    static bool is_finished(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    static void mark_finished(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    static float get_percentage(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    static void set_percentage(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, float percentage);
    static void set_progress(ORYTI_HANDLE orytiBase,
                             ORYTI_GUI_HANDLE handle,
                             int currentItem,
                             int itemCount);
    //@}
  };

  } /* namespace ADDON */
} /* extern "C" */
