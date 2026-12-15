/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "PlayList.h"

namespace PLAYLIST
{
class CPlayListURL :
      public CPlayList
{
public:
  CPlayListURL(void);
  ~CPlayListURL(void) override;
  bool Load(const std::string& strFileName) override;
};
}
