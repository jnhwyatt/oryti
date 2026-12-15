/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "addons/IAddon.h"
#include "addons/oryti-dev-kit/include/oryti/c-api/addon_base.h"

extern "C"
{
namespace ADDON
{

typedef void* (*ADDON_GET_INTERFACE_FN)(const std::string& name, const std::string& version);

class CAddonDll;

/*!
 * @brief Global general Add-on to Oryti callback functions
 *
 * To hold general functions not related to a instance type and usable for
 * every add-on type.
 *
 * Related add-on header is "./oryti/addons/oryti-dev-kit/include/oryti/General.h"
 */
struct Interface_Base
{
  static bool InitInterface(CAddonDll* addon,
                            AddonGlobalInterface& addonInterface,
                            ORYTI_ADDON_INSTANCE_STRUCT* firstOrytiInstance);
  static void DeInitInterface(AddonGlobalInterface& addonInterface);
  static void RegisterInterface(ADDON_GET_INTERFACE_FN fn);
  static bool UpdateSettingInActiveDialog(CAddonDll* addon,
                                          AddonInstanceId instanceId,
                                          const char* id,
                                          const std::string& value);

  static std::vector<ADDON_GET_INTERFACE_FN> s_registeredInterfaces;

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
  static void addon_log_msg(const ORYTI_ADDON_BACKEND_HDL hdl,
                            const int addonLogLevel,
                            const char* strMessage);
  static char* get_type_version(const ORYTI_ADDON_BACKEND_HDL hdl, int type);
  static char* get_addon_path(const ORYTI_ADDON_BACKEND_HDL hdl);
  static char* get_lib_path(const ORYTI_ADDON_BACKEND_HDL hdl);
  static char* get_user_path(const ORYTI_ADDON_BACKEND_HDL hdl);
  static char* get_temp_path(const ORYTI_ADDON_BACKEND_HDL hdl);
  static char* get_localized_string(const ORYTI_ADDON_BACKEND_HDL hdl, long label_id);
  static char* get_addon_info(const ORYTI_ADDON_BACKEND_HDL hdl, const char* id);
  static bool open_settings_dialog(const ORYTI_ADDON_BACKEND_HDL hdl);
  static bool is_setting_using_default(const ORYTI_ADDON_BACKEND_HDL hdl, const char* id);
  static bool get_setting_bool(const ORYTI_ADDON_BACKEND_HDL hdl, const char* id, bool* value);
  static bool get_setting_int(const ORYTI_ADDON_BACKEND_HDL hdl, const char* id, int* value);
  static bool get_setting_float(const ORYTI_ADDON_BACKEND_HDL hdl, const char* id, float* value);
  static bool get_setting_string(const ORYTI_ADDON_BACKEND_HDL hdl, const char* id, char** value);
  static bool set_setting_bool(const ORYTI_ADDON_BACKEND_HDL hdl, const char* id, bool value);
  static bool set_setting_int(const ORYTI_ADDON_BACKEND_HDL hdl, const char* id, int value);
  static bool set_setting_float(const ORYTI_ADDON_BACKEND_HDL hdl, const char* id, float value);
  static bool set_setting_string(const ORYTI_ADDON_BACKEND_HDL hdl,
                                 const char* id,
                                 const char* value);
  static void free_string(const ORYTI_ADDON_BACKEND_HDL hdl, char* str);
  static void free_string_array(const ORYTI_ADDON_BACKEND_HDL hdl, char** arr, int numElements);
  static void* get_interface(const ORYTI_ADDON_BACKEND_HDL hdl,
                             const char* name,
                             const char* version);
  //@}
};

} /* namespace ADDON */
} /* extern "C" */
