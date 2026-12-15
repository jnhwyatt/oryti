/*
 *  Copyright (C) 2017-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "pch.h"

#include "platform/win10/Win10App.h"

using namespace ORYTI::PLATFORM::WINDOWS10;

int __stdcall WinMain(HINSTANCE, HINSTANCE, PCSTR, int)
{
  winrt::init_apartment();
  winrt::Windows::ApplicationModel::Core::CoreApplication::Run(winrt::make<App>());
}
