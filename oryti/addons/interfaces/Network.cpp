/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "Network.h"

#include "ServiceBroker.h"
#include "URL.h"
#include "addons/binary-addons/AddonDll.h"
#include "addons/oryti-dev-kit/include/oryti/Network.h"
#include "network/DNSNameCache.h"
#include "network/Network.h"
#include "utils/SystemInfo.h"
#include "utils/URIUtils.h"
#include "utils/log.h"

namespace ADDON
{

void Interface_Network::Init(AddonGlobalInterface *addonInterface)
{
  addonInterface->toOryti->oryti_network = new AddonToOrytiFuncTable_oryti_network();

  addonInterface->toOryti->oryti_network->wake_on_lan = wake_on_lan;
  addonInterface->toOryti->oryti_network->get_ip_address = get_ip_address;
  addonInterface->toOryti->oryti_network->get_hostname = get_hostname;
  addonInterface->toOryti->oryti_network->get_user_agent = get_user_agent;
  addonInterface->toOryti->oryti_network->is_local_host = is_local_host;
  addonInterface->toOryti->oryti_network->is_host_on_lan = is_host_on_lan;
  addonInterface->toOryti->oryti_network->dns_lookup = dns_lookup;
  addonInterface->toOryti->oryti_network->url_encode = url_encode;
}

void Interface_Network::DeInit(AddonGlobalInterface* addonInterface)
{
  if (addonInterface->toOryti) /* <-- needed as long as the old addon way is used */
  {
    delete addonInterface->toOryti->oryti_network;
    addonInterface->toOryti->oryti_network = nullptr;
  }
}

bool Interface_Network::wake_on_lan(void* orytiBase, const char* mac)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (addon == nullptr || mac == nullptr)
  {
    CLog::Log(LOGERROR, "Interface_Network::{} - invalid data (addon='{}', mac='{}')", __FUNCTION__,
              orytiBase, static_cast<const void*>(mac));
    return false;
  }

  return CServiceBroker::GetNetwork().WakeOnLan(mac);
}

char* Interface_Network::get_ip_address(void* orytiBase)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (addon == nullptr)
  {
    CLog::Log(LOGERROR, "Interface_Network::{} - invalid data (addon='{}')", __FUNCTION__,
              orytiBase);
    return nullptr;
  }

  std::string titleIP;
  CNetworkInterface* iface = CServiceBroker::GetNetwork().GetFirstConnectedInterface();
  if (iface)
    titleIP = iface->GetCurrentIPAddress();
  else
    titleIP = "127.0.0.1";

  char* buffer = nullptr;
  if (!titleIP.empty())
    buffer = strdup(titleIP.c_str());
  return buffer;
}

char* Interface_Network::get_hostname(void* orytiBase)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (addon == nullptr)
  {
    CLog::Log(LOGERROR, "Interface_Network::{} - invalid data (addon='{}')", __FUNCTION__,
              orytiBase);
    return nullptr;
  }

  std::string hostname;
  if (!CServiceBroker::GetNetwork().GetHostName(hostname))
    return nullptr;

  char* buffer = nullptr;
  if (!hostname.empty())
    buffer = strdup(hostname.c_str());
  return buffer;
}

char* Interface_Network::get_user_agent(void* orytiBase)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (addon == nullptr)
  {
    CLog::Log(LOGERROR, "Interface_Network::{} - invalid data (addon='{}')", __FUNCTION__,
              orytiBase);
    return nullptr;
  }

  std::string string = CSysInfo::GetUserAgent();
  char* buffer = nullptr;
  if (!string.empty())
    buffer = strdup(string.c_str());
  return buffer;
}

bool Interface_Network::is_local_host(void* orytiBase, const char* hostname)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (addon == nullptr || hostname == nullptr)
  {
    CLog::Log(LOGERROR, "Interface_Network::{} - invalid data (addon='{}', hostname='{}')",
              __FUNCTION__, orytiBase, static_cast<const void*>(hostname));
    return false;
  }

  return CServiceBroker::GetNetwork().IsLocalHost(hostname);
}

bool Interface_Network::is_host_on_lan(void* orytiBase, const char* hostname, bool offLineCheck)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (addon == nullptr || hostname == nullptr)
  {
    CLog::Log(LOGERROR, "Interface_Network::{} - invalid data (addon='{}', hostname='{}')",
              __FUNCTION__, orytiBase, static_cast<const void*>(hostname));
    return false;
  }

  //! TODO change to use the LanCheckMode enum class on the API signature
  return URIUtils::IsHostOnLAN(hostname, offLineCheck ? LanCheckMode::ANY_PRIVATE_SUBNET
                                                      : LanCheckMode::ONLY_LOCAL_SUBNET);
}

char* Interface_Network::dns_lookup(void* orytiBase, const char* url, bool* ret)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (addon == nullptr || url == nullptr || ret == nullptr)
  {
    CLog::Log(LOGERROR, "Interface_Network::{} - invalid data (addon='{}', url='{}', ret='{}')",
              __FUNCTION__, orytiBase, static_cast<const void*>(url), static_cast<void*>(ret));
    return nullptr;
  }

  std::string string;
  *ret = CDNSNameCache::Lookup(url, string);
  char* buffer = nullptr;
  if (!string.empty())
    buffer = strdup(string.c_str());
  return buffer;
}

char* Interface_Network::url_encode(void* orytiBase, const char* url)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (addon == nullptr || url == nullptr)
  {
    CLog::Log(LOGERROR, "Interface_Network::{} - invalid data (addon='{}', url='{}')", __FUNCTION__,
              orytiBase, static_cast<const void*>(url));
    return nullptr;
  }

  std::string string = CURL::Encode(url);
  char* buffer = nullptr;
  if (!string.empty())
    buffer = strdup(string.c_str());
  return buffer;
}

} /* namespace ADDON */
