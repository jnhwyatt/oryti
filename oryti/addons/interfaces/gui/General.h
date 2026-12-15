/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "addons/oryti-dev-kit/include/oryti/c-api/gui/general.h"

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
   * Related add-on header is "./oryti/addons/oryti-dev-kit/include/oryti/gui/General.h"
   */
  struct Interface_GUIGeneral
  {
    static void Init(AddonGlobalInterface* addonInterface);
    static void DeInit(AddonGlobalInterface* addonInterface);

    /*!
     * @brief callback functions from add-on to oryti
     *
     * @note For add of new functions use the "_" style to identify direct a
     * add-on callback function. Everything with CamelCase is only for the
     * usage in Oryti only.
     *
     * The parameter `orytiBase` is used to become the pointer for a `CAddonDll`
     * class.
     */
    //@{
    static void lock();
    static void unlock();

    static int get_screen_height(ORYTI_HANDLE orytiBase);
    static int get_screen_width(ORYTI_HANDLE orytiBase);
    static int get_video_resolution(ORYTI_HANDLE orytiBase);
    static int get_current_window_dialog_id(ORYTI_HANDLE orytiBase);
    static int get_current_window_id(ORYTI_HANDLE orytiBase);
    static ADDON_HARDWARE_CONTEXT get_hw_context(ORYTI_HANDLE orytiBase);
    static AdjustRefreshRateStatus get_adjust_refresh_rate_status(ORYTI_HANDLE orytiBase);
    //@}

  private:
    static int m_iAddonGUILockRef;
  };

  } /* namespace ADDON */
} /* extern "C" */
