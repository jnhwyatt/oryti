/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "addons/oryti-dev-kit/include/oryti/c-api/gui/dialogs/progress.h"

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
   * Related add-on header is "./oryti/addons/oryti-dev-kit/include/oryti/gui/dialogs/Progress.h"
   */
  struct Interface_GUIDialogProgress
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
    static ORYTI_GUI_HANDLE new_dialog(ORYTI_HANDLE orytiBase);
    static void delete_dialog(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    static void open(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    static void set_heading(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, const char* heading);
    static void set_line(ORYTI_HANDLE orytiBase,
                         ORYTI_GUI_HANDLE handle,
                         unsigned int line,
                         const char* text);
    static void set_can_cancel(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, bool canCancel);
    static bool is_canceled(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    static void set_percentage(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, int percentage);
    static int get_percentage(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    static void show_progress_bar(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, bool bOnOff);
    static void set_progress_max(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, int max);
    static void set_progress_advance(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle, int nSteps);
    static bool abort(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle);
    //@}
  };

  } /* namespace ADDON */
} /* extern "C" */
