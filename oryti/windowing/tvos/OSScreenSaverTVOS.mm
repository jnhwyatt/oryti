/*
 *  Copyright (C) 2017-2019 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#import "OSScreenSaverTVOS.h"

#import "platform/darwin/tvos/ORYTIController.h"

void COSScreenSaverTVOS::Inhibit()
{
  [g_orytiController disableScreenSaver];
}

void COSScreenSaverTVOS::Uninhibit()
{
  [g_orytiController enableScreenSaver];
}
