/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

struct AddonGlobalInterface;

extern "C"
{
namespace ADDON
{

/*!
 * @brief Global general Add-on to Oryti callback functions
 *
 * To hold network functions not related to a instance type and usable for
 * every add-on type.
 *
 * Related add-on header is "./oryti/addons/oryti-dev-kit/include/oryti/Network.h"
 */
struct Interface_Network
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
  static bool wake_on_lan(void* orytiBase, const char* mac);
  static char* get_ip_address(void* orytiBase);
  static char* get_hostname(void* orytiBase);
  static char* get_user_agent(void* orytiBase);
  static bool is_local_host(void* orytiBase, const char* hostname);
  static bool is_host_on_lan(void* orytiBase, const char* hostname, bool offLineCheck);
  static char* dns_lookup(void* orytiBase, const char* url, bool* ret);
  static char* url_encode(void* orytiBase, const char* url);
  //@}
};

} /* namespace ADDON */
} /* extern "C" */
