/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "commons/Buffer.h"

#include <map>
#include <string>
#include <vector>

namespace DRM
{
  class CCryptoSession;

  typedef CCryptoSession* (*GET_CRYPTO_SESSION_INTERFACE_FN)(const std::string& UUID, const std::string& cipherAlgo, const std::string& hmacAlgo);

  class CCryptoSession
  {
  public:
    // Interface registration
    static CCryptoSession* GetCryptoSession(const std::string& UUID, const std::string& cipherAlgo, const std::string& macAlgo);
    virtual ~CCryptoSession() = default;

    // Interface methods
    virtual OrytiCommons::Buffer GetKeyRequest(const OrytiCommons::Buffer& init, const std::string& mimeType, bool offlineKey, const std::map<std::string, std::string>& parameters) = 0;
    virtual std::string GetPropertyString(const std::string& name) = 0;
    virtual std::string ProvideKeyResponse(const OrytiCommons::Buffer& response) = 0;
    virtual void RemoveKeys() = 0;
    virtual void RestoreKeys(const std::string& keySetId) = 0;
    virtual void SetPropertyString(const std::string& name, const std::string& value) = 0;

    // Crypto methods
    virtual OrytiCommons::Buffer Decrypt(const OrytiCommons::Buffer& cipherKeyId, const OrytiCommons::Buffer& input, const OrytiCommons::Buffer& iv) = 0;
    virtual OrytiCommons::Buffer Encrypt(const OrytiCommons::Buffer& cipherKeyId, const OrytiCommons::Buffer& input, const OrytiCommons::Buffer& iv) = 0;
    virtual OrytiCommons::Buffer Sign(const OrytiCommons::Buffer& macKeyId, const OrytiCommons::Buffer& message) = 0;
    virtual bool Verify(const OrytiCommons::Buffer& macKeyId, const OrytiCommons::Buffer& message, const OrytiCommons::Buffer& signature ) = 0;

  protected:
    static void RegisterInterface(GET_CRYPTO_SESSION_INTERFACE_FN fn);

  private:
    static std::vector<GET_CRYPTO_SESSION_INTERFACE_FN> s_registeredInterfaces;
  };

} //namespace
