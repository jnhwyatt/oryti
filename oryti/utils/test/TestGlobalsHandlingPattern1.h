/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "utils/GlobalsHandling.h"

#include <iostream>

namespace orytiutil
{
  namespace test
  {
    class TestGlobalPattern1
    {
    public:
      static bool ctorCalled;
      static bool dtorCalled;

      int somethingToAccess = 0;

      TestGlobalPattern1() { ctorCalled = true; }
      ~TestGlobalPattern1()
      {
        std::cout << "Clean shutdown of TestGlobalPattern1" << std::endl << std::flush;
        dtorCalled = true;
      }

      void beHappy() { if (somethingToAccess) throw somethingToAccess; }
    };
  }
}

ORYTI_GLOBAL_REF(orytiutil::test::TestGlobalPattern1,g_testGlobalPattern1);
#define g_testGlobalPattern1 ORYTI_GLOBAL_USE(orytiutil::test::TestGlobalPattern1)
