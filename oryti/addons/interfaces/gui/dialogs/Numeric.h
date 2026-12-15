/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "addons/oryti-dev-kit/include/oryti/c-api/gui/dialogs/numeric.h"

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
   * Related add-on header is "./oryti/addons/oryti-dev-kit/include/oryti/gui/dialogs/Numeric.h"
   */
  struct Interface_GUIDialogNumeric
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
    static bool show_and_verify_new_password(ORYTI_HANDLE orytiBase, char** password);
    static int show_and_verify_password(ORYTI_HANDLE orytiBase,
                                        const char* password,
                                        const char* heading,
                                        int retries);
    static bool show_and_verify_input(ORYTI_HANDLE orytiBase,
                                      const char* verify_in,
                                      char** verify_out,
                                      const char* heading,
                                      bool verify_input);
    static bool show_and_get_time(ORYTI_HANDLE orytiBase, tm* time, const char* heading);
    static bool show_and_get_date(ORYTI_HANDLE orytiBase, tm* date, const char* heading);
    static bool show_and_get_ip_address(ORYTI_HANDLE orytiBase,
                                        const char* ip_address_in,
                                        char** ip_address_out,
                                        const char* heading);
    static bool show_and_get_number(ORYTI_HANDLE orytiBase,
                                    const char* number_in,
                                    char** number_out,
                                    const char* heading,
                                    unsigned int auto_close_ms);
    static bool show_and_get_seconds(ORYTI_HANDLE orytiBase,
                                     const char* time_in,
                                     char** time_out,
                                     const char* heading);
    //@}
  };

  } /* namespace ADDON */
} /* extern "C" */
