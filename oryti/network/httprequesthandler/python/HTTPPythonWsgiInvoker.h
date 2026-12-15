/*
 *  Copyright (C) 2015-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "interfaces/python/PythonInvoker.h"
#include "network/httprequesthandler/python/HTTPPythonInvoker.h"
#include "network/httprequesthandler/python/HTTPPythonRequest.h"

#include <map>
#include <string>

namespace ORYTIAddon
{
  namespace orytiwsgi
  {
    class WsgiResponse;
  }
}

class CHTTPPythonWsgiInvoker : public CHTTPPythonInvoker
{
public:
  CHTTPPythonWsgiInvoker(ILanguageInvocationHandler* invocationHandler, HTTPPythonRequest* request);
  ~CHTTPPythonWsgiInvoker() override;

  static void GlobalInitializeModules(void);

  // implementations of CHTTPPythonInvoker
  HTTPPythonRequest* GetRequest() override;

protected:
  // overrides of CPythonInvoker
  void executeScript(FILE* fp, const std::string& script, PyObject* moduleDict) override;
  const char* getInitializationScript() const override;

private:
  static std::map<std::string, std::string> createCgiEnvironment(
      const HTTPPythonRequest* httpRequest, const ADDON::AddonPtr& addon);
  static void addWsgiEnvironment(HTTPPythonRequest* request, void* environment);

  ORYTIAddon::orytiwsgi::WsgiResponse* m_wsgiResponse;
};
