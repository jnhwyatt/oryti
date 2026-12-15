/*
 *  Copyright (C) 2015-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "WsgiResponseBody.h"

namespace ORYTIAddon
{
  namespace orytiwsgi
  {
    WsgiResponseBody::WsgiResponseBody()
      : m_data()
    { }

    WsgiResponseBody::~WsgiResponseBody() = default;

    void WsgiResponseBody::operator()(const String& data)
    {
      if (data.empty())
        return;

      m_data.append(data);
    }
  }
}
