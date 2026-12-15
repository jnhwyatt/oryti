/*
 *  Copyright (C) 2018 Tyler Szabo
 *  Copyright (C) 2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "URL.h"
#include "playlists/PlayList.h"
#include "playlists/PlayListFactory.h"
#include "playlists/PlayListXSPF.h"
#include "test/TestUtils.h"

#include <gtest/gtest.h>

using namespace PLAYLIST;


TEST(TestPlayListFactory, XSPF)
{
  std::string filename = ORYTI_REF_FILE_PATH("/oryti/playlists/test/newfile.xspf");
  CURL url("http://example.com/playlists/playlist.xspf");
  CPlayList* playlist = nullptr;

  EXPECT_TRUE(CPlayListFactory::IsPlaylist(url));
  EXPECT_TRUE(CPlayListFactory::IsPlaylist(filename));

  playlist = CPlayListFactory::Create(filename);
  EXPECT_NE(playlist, nullptr);

  if (playlist)
  {
    EXPECT_NE(dynamic_cast<CPlayListXSPF*>(playlist), nullptr);
    delete playlist;
  }
}
