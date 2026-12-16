/*
 *  Copyright (C) 2016-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "addons/Repository.h"
#include "addons/addoninfo/AddonInfo.h"
#include "addons/addoninfo/AddonInfoBuilder.h"
#include "addons/addoninfo/AddonType.h"
#include "utils/ORYTITinyXML.h"

#include <set>

#include <gtest/gtest.h>

using namespace ADDON;

const std::string addonXML = R"xml(
<addon id="metadata.blablabla.org"
       name="The Bla Bla Bla Addon"
       version="1.2.3"
       provider-name="Team Oryti">
  <requires>
    <import addon="oryti.metadata" version="2.1.0"/>
    <import addon="metadata.common.imdb.com" minversion="2.9.2" version="2.9.2"/>
    <import addon="metadata.common.themoviedb.org" minversion="3.1.0" version="3.1.0"/>
    <import addon="plugin.video.youtube" minversion="4.4.0" version="4.4.10" optional="true"/>
  </requires>
  <extension point="oryti.metadata.scraper.movies"
             language="en"
             library="blablabla.xml"/>
  <extension point="oryti.python.module"
             library="lib.so"/>
  <extension point="oryti.addon.metadata">
    <summary lang="en">Summary bla bla bla</summary>
    <description lang="en">Description bla bla bla</description>
    <disclaimer lang="en">Disclaimer bla bla bla</disclaimer>
    <platform>all</platform>
    <language>marsian</language>
    <license>GPL v2.0</license>
    <forum>https://forum.oryti.tv</forum>
    <website>https://oryti.tv</website>
    <email>a@a.dummy</email>
    <source>https://github.com/oryti/oryti</source>
  </extension>
</addon>
)xml";

class TestAddonInfoBuilder : public ::testing::Test
{
protected:
  TestAddonInfoBuilder() = default;
};

TEST_F(TestAddonInfoBuilder, ShouldFailWhenIdIsNotSet)
{
  AddonInfoPtr addon = CAddonInfoBuilder::Generate("", AddonType::UNKNOWN);
  EXPECT_EQ(nullptr, addon);
}

TEST_F(TestAddonInfoBuilder, TestGenerate_Id_Type)
{
  AddonInfoPtr addon = CAddonInfoBuilder::Generate("foo.baz", AddonType::VISUALIZATION);
  EXPECT_NE(nullptr, addon);
  EXPECT_EQ(addon->ID(), "foo.baz");
  EXPECT_EQ(addon->MainType(), AddonType::VISUALIZATION);
  EXPECT_TRUE(addon->HasType(AddonType::VISUALIZATION));
  EXPECT_FALSE(addon->HasType(AddonType::SCREENSAVER));
}

TEST_F(TestAddonInfoBuilder, TestGenerate_Repo)
{
  CORYTITinyXML doc;
  EXPECT_TRUE(doc.Parse(addonXML));
  ASSERT_NE(nullptr, doc.RootElement());

  RepositoryDirInfo repo;
  AddonInfoPtr addon = CAddonInfoBuilder::Generate(doc.RootElement(), repo);
  ASSERT_NE(nullptr, addon);
  EXPECT_EQ(addon->ID(), "metadata.blablabla.org");

  EXPECT_EQ(addon->MainType(), AddonType::SCRAPER_MOVIES);
  EXPECT_TRUE(addon->HasType(AddonType::SCRAPER_MOVIES));
  EXPECT_EQ(addon->Type(AddonType::SCRAPER_MOVIES)->LibName(), "blablabla.xml");
  EXPECT_EQ(addon->Type(AddonType::SCRAPER_MOVIES)->GetValue("@language").asString(), "en");

  EXPECT_TRUE(addon->HasType(AddonType::SCRIPT_MODULE));
  EXPECT_EQ(addon->Type(AddonType::SCRIPT_MODULE)->LibName(), "lib.so");
  EXPECT_FALSE(addon->HasType(AddonType::SCRAPER_ARTISTS));

  EXPECT_EQ(addon->Name(), "The Bla Bla Bla Addon");
  EXPECT_EQ(addon->Author(), "Team Oryti");
  EXPECT_EQ(addon->Version().asString(), "1.2.3");

  EXPECT_EQ(addon->Summary(), "Summary bla bla bla");
  EXPECT_EQ(addon->Description(), "Description bla bla bla");
  EXPECT_EQ(addon->Disclaimer(), "Disclaimer bla bla bla");
  EXPECT_EQ(addon->License(), "GPL v2.0");
  EXPECT_EQ(addon->Forum(), "https://forum.oryti.tv");
  EXPECT_EQ(addon->Website(), "https://oryti.tv");
  EXPECT_EQ(addon->EMail(), "a@a.dummy");
  EXPECT_EQ(addon->Source(), "https://github.com/oryti/oryti");

  const std::vector<DependencyInfo>& dependencies = addon->GetDependencies();
  ASSERT_EQ(dependencies.size(), (long unsigned int)4);
  EXPECT_EQ(dependencies[0].id, "oryti.metadata");
  EXPECT_EQ(dependencies[0].optional, false);
  EXPECT_EQ(dependencies[0].versionMin.asString(), "2.1.0");
  EXPECT_EQ(dependencies[0].version.asString(), "2.1.0");
  EXPECT_EQ(dependencies[1].id, "metadata.common.imdb.com");
  EXPECT_EQ(dependencies[1].optional, false);
  EXPECT_EQ(dependencies[1].versionMin.asString(), "2.9.2");
  EXPECT_EQ(dependencies[1].version.asString(), "2.9.2");
  EXPECT_EQ(dependencies[2].id, "metadata.common.themoviedb.org");
  EXPECT_EQ(dependencies[2].optional, false);
  EXPECT_EQ(dependencies[2].versionMin.asString(), "3.1.0");
  EXPECT_EQ(dependencies[2].version.asString(), "3.1.0");
  EXPECT_EQ(dependencies[3].id, "plugin.video.youtube");
  EXPECT_EQ(dependencies[3].optional, true);
  EXPECT_EQ(dependencies[3].versionMin.asString(), "4.4.0");
  EXPECT_EQ(dependencies[3].version.asString(), "4.4.10");

  auto info = addon->ExtraInfo().find("language");
  ASSERT_NE(info, addon->ExtraInfo().end());
  EXPECT_EQ(info->second, "marsian");
}

TEST_F(TestAddonInfoBuilder, TestGenerate_DBEntry)
{
  CAddonInfoBuilderFromDB builder;
  builder.SetId("video.blablabla.org");
  builder.SetVersion(CAddonVersion("1.2.3"));
  CAddonType addonType(AddonType::PLUGIN);
  addonType.Insert("provides", "video audio");
  builder.SetExtensions(addonType);
  builder.SetName("The Bla Bla Bla Addon");
  builder.SetAuthor("Team Oryti");
  builder.SetSummary("Summary bla bla bla");
  builder.SetDescription("Description bla bla bla");
  builder.SetDisclaimer("Disclaimer bla bla bla");
  builder.SetLicense("GPL v2.0");
  builder.SetForum("https://forum.oryti.tv");
  builder.SetWebsite("https://oryti.tv");
  builder.SetEMail("a@a.dummy");
  builder.SetSource("https://github.com/oryti/oryti");
  InfoMap extrainfo;
  extrainfo["language"] = "marsian";
  builder.SetExtrainfo(extrainfo);

  AddonInfoPtr addon = builder.get();
  ASSERT_NE(nullptr, addon);
  EXPECT_EQ(addon->ID(), "video.blablabla.org");

  EXPECT_EQ(addon->MainType(), AddonType::PLUGIN);
  EXPECT_TRUE(addon->HasType(AddonType::PLUGIN));
  EXPECT_TRUE(addon->HasType(AddonType::VIDEO));
  EXPECT_TRUE(addon->HasType(AddonType::AUDIO));
  EXPECT_FALSE(addon->HasType(AddonType::GAME));

  EXPECT_EQ(addon->Name(), "The Bla Bla Bla Addon");
  EXPECT_EQ(addon->Author(), "Team Oryti");
  EXPECT_EQ(addon->Version().asString(), "1.2.3");

  EXPECT_EQ(addon->Summary(), "Summary bla bla bla");
  EXPECT_EQ(addon->Description(), "Description bla bla bla");
  EXPECT_EQ(addon->Disclaimer(), "Disclaimer bla bla bla");
  EXPECT_EQ(addon->License(), "GPL v2.0");
  EXPECT_EQ(addon->Forum(), "https://forum.oryti.tv");
  EXPECT_EQ(addon->Website(), "https://oryti.tv");
  EXPECT_EQ(addon->EMail(), "a@a.dummy");
  EXPECT_EQ(addon->Source(), "https://github.com/oryti/oryti");

  auto info = addon->ExtraInfo().find("language");
  ASSERT_NE(info, addon->ExtraInfo().end());
  EXPECT_EQ(info->second, "marsian");
}

// Verify the original Kodi Omega extension identifiers without altering third-party manifests.
TEST_F(TestAddonInfoBuilder, KodiOmegaExtensionAliases)
{
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.metadata.scraper.albums"), AddonType::SCRAPER_ALBUMS);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.metadata.scraper.artists"), AddonType::SCRAPER_ARTISTS);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.metadata.scraper.movies"), AddonType::SCRAPER_MOVIES);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.metadata.scraper.musicvideos"), AddonType::SCRAPER_MUSICVIDEOS);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.metadata.scraper.tvshows"), AddonType::SCRAPER_TVSHOWS);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.metadata.scraper.library"), AddonType::SCRAPER_LIBRARY);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.ui.screensaver"), AddonType::SCREENSAVER);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.player.musicviz"), AddonType::VISUALIZATION);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.python.pluginsource"), AddonType::PLUGIN);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.python.script"), AddonType::SCRIPT);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.python.weather"), AddonType::SCRIPT_WEATHER);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.python.lyrics"), AddonType::SCRIPT_LYRICS);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.python.library"), AddonType::SCRIPT_LIBRARY);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.python.module"), AddonType::SCRIPT_MODULE);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.subtitle.module"), AddonType::SUBTITLE_MODULE);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.context.item"), AddonType::CONTEXTMENU_ITEM);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.game.controller"), AddonType::GAME_CONTROLLER);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.gui.skin"), AddonType::SKIN);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.webinterface"), AddonType::WEB_INTERFACE);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.addon.repository"), AddonType::REPOSITORY);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.pvrclient"), AddonType::PVRDLL);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.gameclient"), AddonType::GAMEDLL);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.peripheral"), AddonType::PERIPHERALDLL);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.addon.video"), AddonType::VIDEO);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.addon.audio"), AddonType::AUDIO);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.addon.image"), AddonType::IMAGE);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.addon.executable"), AddonType::EXECUTABLE);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.addon.game"), AddonType::GAME);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.audioencoder"), AddonType::AUDIOENCODER);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.audiodecoder"), AddonType::AUDIODECODER);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.service"), AddonType::SERVICE);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.resource.images"), AddonType::RESOURCE_IMAGES);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.resource.language"), AddonType::RESOURCE_LANGUAGE);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.resource.uisounds"), AddonType::RESOURCE_UISOUNDS);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.resource.games"), AddonType::RESOURCE_GAMES);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.resource.font"), AddonType::RESOURCE_FONT);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.inputstream"), AddonType::INPUTSTREAM);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.vfs"), AddonType::VFS);
  EXPECT_EQ(CAddonInfo::TranslateType("kodi.imagedecoder"), AddonType::IMAGEDECODER);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.pvrclient"), AddonType::PVRDLL);
  EXPECT_EQ(CAddonInfo::TranslateType("oryti.python.pluginsource"), AddonType::PLUGIN);
  EXPECT_EQ(CAddonInfo::TranslateType("xbmc.nonexistent.extension"), AddonType::UNKNOWN);
}

TEST_F(TestAddonInfoBuilder, KodiOmegaManifestMetadata)
{
  for (const char* metadataPoint : {"xbmc.addon.metadata", "kodi.addon.metadata",
                                    "oryti.addon.metadata"})
  {
    SCOPED_TRACE(metadataPoint);
    const std::string xml = std::string(R"xml(<addon id="plugin.video.compatibilitytest"
      name="Compatibility test" version="1.0.0" provider-name="Test">
      <extension point="xbmc.python.pluginsource" library="default.py">
        <provides>video</provides>
      </extension>
      <extension point=")xml") + metadataPoint + R"xml(">
        <summary lang="en">Compatibility summary</summary>
        <description lang="en">Compatibility description</description>
        <platform>all</platform>
      </extension>
    </addon>)xml";
    CORYTITinyXML doc;
    ASSERT_TRUE(doc.Parse(xml));
    ASSERT_NE(nullptr, doc.RootElement());
    RepositoryDirInfo repo;
    AddonInfoPtr addon = CAddonInfoBuilder::Generate(doc.RootElement(), repo);
    ASSERT_NE(nullptr, addon);
    EXPECT_EQ(addon->MainType(), AddonType::PLUGIN);
    EXPECT_EQ(addon->Summary(), "Compatibility summary");
    EXPECT_EQ(addon->Description(), "Compatibility description");
  }
}

TEST_F(TestAddonInfoBuilder, KodiOmegaDependencyIdentifiers)
{
  const std::string xml = R"xml(<addon id="plugin.video.compatibilitytest"
      name="Compatibility test" version="1.0.0" provider-name="Test">
      <requires>
        <import addon="xbmc.python" version="3.0.0"/>
        <import addon="xbmc.gui" version="5.17.0"/>
        <import addon="xbmc.unknown" version="1.0.0"/>
        <import addon="script.module.requests" version="2.19.1" optional="true"/>
      </requires>
      <extension point="xbmc.python.pluginsource" library="default.py">
        <provides>video</provides>
      </extension>
    </addon>)xml";
  CORYTITinyXML doc;
  ASSERT_TRUE(doc.Parse(xml));
  ASSERT_NE(nullptr, doc.RootElement());
  RepositoryDirInfo repo;
  AddonInfoPtr addon = CAddonInfoBuilder::Generate(doc.RootElement(), repo);
  ASSERT_NE(nullptr, addon);
  const auto& deps = addon->GetDependencies();
  ASSERT_EQ(deps.size(), 4u);
  EXPECT_EQ(deps[0].id, "oryti.python");
  EXPECT_EQ(deps[0].version.asString(), "3.0.0");
  EXPECT_FALSE(deps[0].optional);
  EXPECT_EQ(deps[1].id, "oryti.gui");
  EXPECT_EQ(deps[2].id, "xbmc.unknown");
  EXPECT_EQ(deps[3].id, "script.module.requests");
  EXPECT_TRUE(deps[3].optional);
}
