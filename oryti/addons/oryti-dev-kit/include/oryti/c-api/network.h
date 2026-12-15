/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_NETWORK_H
#define C_API_NETWORK_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  /*
   * For interface between add-on and oryti.
   *
   * This structure defines the addresses of functions stored inside Oryti which
   * are then available for the add-on to call
   *
   * All function pointers there are used by the C++ interface functions below.
   * You find the set of them on oryti/addons/interfaces/General.cpp
   *
   * Note: For add-on development itself this is not needed
   */
  typedef struct AddonToOrytiFuncTable_oryti_network
  {
    bool (*wake_on_lan)(void* orytiBase, const char* mac);
    char* (*get_ip_address)(void* orytiBase);
    char* (*dns_lookup)(void* orytiBase, const char* url, bool* ret);
    char* (*url_encode)(void* orytiBase, const char* url);
    char* (*get_hostname)(void* orytiBase);
    bool (*is_local_host)(void* orytiBase, const char* hostname);
    bool (*is_host_on_lan)(void* orytiBase, const char* hostname, bool offLineCheck);
    char* (*get_user_agent)(void* orytiBase);
  } AddonToOrytiFuncTable_oryti_network;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* C_API_NETWORK_H */
