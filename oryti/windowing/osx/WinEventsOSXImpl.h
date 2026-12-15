/*
 *  Copyright (C) 2011-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "windowing/osx/WinEventsOSX.h"

#import <Foundation/Foundation.h>

@class NSEvent;

@interface CWinEventsOSXImpl : NSObject

- (void)MessagePush:(ORYTI_Event*)newEvent;
- (size_t)GetQueueSize;
- (bool)MessagePump;
- (void)enableInputEvents;
- (void)disableInputEvents;
- (ORYTI_Event)keyPressEvent:(NSEvent*)nsEvent;

- (void)signalMouseEntered;
- (void)signalMouseExited;
- (void)ProcessInputEvent:(NSEvent*)nsEvent;

@end
