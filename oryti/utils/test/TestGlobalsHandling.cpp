/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "utils/test/TestGlobalsHandlingPattern1.h"

#include <gtest/gtest.h>

using namespace orytiutil;
using namespace test;

bool TestGlobalPattern1::ctorCalled = false;
bool TestGlobalPattern1::dtorCalled = false;

TEST(TestGlobal, Pattern1)
{
  EXPECT_TRUE(TestGlobalPattern1::ctorCalled);
  {
    std::shared_ptr<TestGlobalPattern1> ptr = g_testGlobalPattern1Ref;
  }
}
