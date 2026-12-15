/*
 *  Copyright (C) 2014-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "filesystem/OverrideDirectory.h"

namespace XFILE
{
  class CResourceDirectory : public COverrideDirectory
  {
  public:
    CResourceDirectory();
    ~CResourceDirectory() override;

    bool GetDirectory(const CURL& url, CFileItemList &items) override;

  protected:
    std::string TranslatePath(const CURL &url) override;
  };
}
