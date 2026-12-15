/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "addons/oryti-dev-kit/include/oryti/c-api/gui/controls/image.h"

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
   * Related add-on header is "./oryti/addons/oryti-dev-kit/include/oryti/gui/controls/Image.h"
   */
  struct Interface_GUIControlImage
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
    static void set_filename(ORYTI_HANDLE orytiBase,
                             ORYTI_GUI_CONTROL_HANDLE handle,
                             const char* filename,
                             bool use_cache);
    static void set_color_diffuse(ORYTI_HANDLE orytiBase,
                                  ORYTI_GUI_CONTROL_HANDLE handle,
                                  uint32_t color_diffuse);
    //@}
  };

  } /* namespace ADDON */
} /* extern "C" */
