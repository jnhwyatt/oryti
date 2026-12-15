/*
 *  Copyright (C) 2021 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "InfoTagGame.h"

#include "AddonUtils.h"
#include "games/tags/GameInfoTag.h"

using namespace ORYTI::GAME;
using namespace ORYTIAddonUtils;

namespace ORYTIAddon
{
namespace oryti
{

InfoTagGame::InfoTagGame(bool offscreen /* = false */)
  : infoTag(new CGameInfoTag), offscreen(offscreen), owned(true)
{
}

InfoTagGame::InfoTagGame(const CGameInfoTag* tag)
  : infoTag(new CGameInfoTag(*tag)), offscreen(true), owned(true)
{
}

InfoTagGame::InfoTagGame(CGameInfoTag* tag, bool offscreen /* = false */)
  : infoTag(tag), offscreen(offscreen), owned(false)
{
}

InfoTagGame::~InfoTagGame()
{
  if (owned)
    delete infoTag;
}

String InfoTagGame::getTitle()
{
  return infoTag->GetTitle();
}

String InfoTagGame::getPlatform()
{
  return infoTag->GetPlatform();
}

std::vector<String> InfoTagGame::getGenres()
{
  return infoTag->GetGenres();
}

String InfoTagGame::getPublisher()
{
  return infoTag->GetPublisher();
}

String InfoTagGame::getDeveloper()
{
  return infoTag->GetDeveloper();
}

String InfoTagGame::getOverview()
{
  return infoTag->GetOverview();
}

unsigned int InfoTagGame::getYear()
{
  return infoTag->GetYear();
}

String InfoTagGame::getGameClient()
{
  return infoTag->GetGameClient();
}

void InfoTagGame::setTitle(const String& title)
{
  ORYTIAddonUtils::GuiLock lock(languageHook, offscreen);
  setTitleRaw(infoTag, title);
}

void InfoTagGame::setPlatform(const String& platform)
{
  ORYTIAddonUtils::GuiLock lock(languageHook, offscreen);
  setPlatformRaw(infoTag, platform);
}

void InfoTagGame::setGenres(const std::vector<String>& genres)
{
  ORYTIAddonUtils::GuiLock lock(languageHook, offscreen);
  setGenresRaw(infoTag, genres);
}

void InfoTagGame::setPublisher(const String& publisher)
{
  ORYTIAddonUtils::GuiLock lock(languageHook, offscreen);
  setPublisherRaw(infoTag, publisher);
}

void InfoTagGame::setDeveloper(const String& developer)
{
  ORYTIAddonUtils::GuiLock lock(languageHook, offscreen);
  setDeveloperRaw(infoTag, developer);
}

void InfoTagGame::setOverview(const String& overview)
{
  ORYTIAddonUtils::GuiLock lock(languageHook, offscreen);
  setOverviewRaw(infoTag, overview);
}

void InfoTagGame::setYear(unsigned int year)
{
  ORYTIAddonUtils::GuiLock lock(languageHook, offscreen);
  setYearRaw(infoTag, year);
}

void InfoTagGame::setGameClient(const String& gameClient)
{
  ORYTIAddonUtils::GuiLock lock(languageHook, offscreen);
  setGameClientRaw(infoTag, gameClient);
}

void InfoTagGame::setTitleRaw(ORYTI::GAME::CGameInfoTag* infoTag, const String& title)
{
  infoTag->SetTitle(title);
}

void InfoTagGame::setPlatformRaw(ORYTI::GAME::CGameInfoTag* infoTag, const String& platform)
{
  infoTag->SetPlatform(platform);
}

void InfoTagGame::setGenresRaw(ORYTI::GAME::CGameInfoTag* infoTag, const std::vector<String>& genres)
{
  infoTag->SetGenres(genres);
}

void InfoTagGame::setPublisherRaw(ORYTI::GAME::CGameInfoTag* infoTag, const String& publisher)
{
  infoTag->SetPublisher(publisher);
}

void InfoTagGame::setDeveloperRaw(ORYTI::GAME::CGameInfoTag* infoTag, const String& developer)
{
  infoTag->SetDeveloper(developer);
}

void InfoTagGame::setOverviewRaw(ORYTI::GAME::CGameInfoTag* infoTag, const String& overview)
{
  infoTag->SetOverview(overview);
}

void InfoTagGame::setYearRaw(ORYTI::GAME::CGameInfoTag* infoTag, unsigned int year)
{
  infoTag->SetYear(year);
}

void InfoTagGame::setGameClientRaw(ORYTI::GAME::CGameInfoTag* infoTag, const String& gameClient)
{
  infoTag->SetGameClient(gameClient);
}

} // namespace oryti
} // namespace ORYTIAddon
