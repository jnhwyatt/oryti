/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "../swig.h"

#include <gtest/gtest.h>

using namespace PythonBindings;

TEST(TestSwig, TypeConversion)
{
  EXPECT_TRUE(isParameterRightType("p.ORYTIAddon::orytigui::ListItem","p.ORYTIAddon::orytigui::ListItem","ORYTIAddon::oryti::"));
  EXPECT_TRUE(isParameterRightType("p.ORYTIAddon::oryti::PlayList","p.PlayList","ORYTIAddon::oryti::"));
  EXPECT_TRUE(isParameterRightType("p.PlayList","p.ORYTIAddon::oryti::PlayList","ORYTIAddon::oryti::"));
}

