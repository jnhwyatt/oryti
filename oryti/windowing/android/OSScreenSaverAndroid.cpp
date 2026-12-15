/*
 *  Copyright (C) 2018 Chris Browet
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "OSScreenSaverAndroid.h"

#include "platform/android/activity/ORYTIApp.h"

void COSScreenSaverAndroid::Inhibit()
{
  CORYTIApp::Get().KeepScreenOn(true);
}

void COSScreenSaverAndroid::Uninhibit()
{
  CORYTIApp::Get().KeepScreenOn(false);
}
