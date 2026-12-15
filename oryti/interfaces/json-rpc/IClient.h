/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

namespace JSONRPC
{
  class IClient
  {
  public:
    virtual ~IClient() = default;
    virtual int GetPermissionFlags() = 0;
    virtual int GetAnnouncementFlags() = 0;
    virtual bool SetAnnouncementFlags(int flags) = 0;
  };
}
