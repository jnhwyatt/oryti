/*
 *  Copyright (C) 2012-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "WinEventsOSXImpl.h"

#include "ServiceBroker.h"
#include "application/AppInboundProtocol.h"
#include "input/actions/Action.h"
#include "input/actions/ActionIDs.h"
#include "input/mouse/MouseStat.h"
#include "messaging/ApplicationMessenger.h"
#include "utils/log.h"

#include <mutex>
#include <optional>
#include <queue>

#import <AppKit/AppKit.h>
#import <Foundation/Foundation.h>

#pragma mark - objc implementation

@implementation CWinEventsOSXImpl
{
  std::queue<ORYTI_Event> events;
  CCriticalSection m_inputlock;
  bool m_inputEnabled;

  //! macOS requires the calls the NSCursor hide/unhide to be balanced
  enum class NSCursorVisibilityBalancer
  {
    NONE,
    HIDE,
    UNHIDE
  };
  NSCursorVisibilityBalancer m_lastAppCursorVisibilityAction;
}

#pragma mark - init

- (instancetype)init
{
  self = [super init];

  m_lastAppCursorVisibilityAction = NSCursorVisibilityBalancer::NONE;
  [self enableInputEvents];
  return self;
}

- (void)MessagePush:(ORYTI_Event*)newEvent
{
  std::unique_lock<CCriticalSection> lock(m_inputlock);
  events.emplace(*newEvent);
}

- (bool)MessagePump
{

  bool ret = false;

  // Do not always loop, only pump the initial queued count events. else if ui keep pushing
  // events the loop won't finish then it will block oryti main message loop.
  for (size_t pumpEventCount = [self GetQueueSize]; pumpEventCount > 0; --pumpEventCount)
  {
    // Pop up only one event per time since in App::OnEvent it may init modal dialog which init
    // deeper message loop and call the deeper MessagePump from there.
    ORYTI_Event pumpEvent = {};
    {
      std::unique_lock<CCriticalSection> lock(m_inputlock);
      if (events.size() == 0)
        return ret;
      pumpEvent = events.front();
      events.pop();
    }
    std::shared_ptr<CAppInboundProtocol> appPort = CServiceBroker::GetAppPort();
    if (appPort)
      ret |= appPort->OnEvent(pumpEvent);
  }
  return ret;
}

- (size_t)GetQueueSize
{
  std::unique_lock<CCriticalSection> lock(m_inputlock);
  return events.size();
}

- (unichar)OsxKey2OrytiKey:(unichar)character
{
  switch (character)
  {
    case NSLeftArrowFunctionKey:
      return ORYTIK_LEFT;
    case NSRightArrowFunctionKey:
      return ORYTIK_RIGHT;
    case NSUpArrowFunctionKey:
      return ORYTIK_UP;
    case NSDownArrowFunctionKey:
      return ORYTIK_DOWN;
    case NSBackspaceCharacter:
    case NSDeleteCharacter:
      return ORYTIK_BACKSPACE;
    case NSCarriageReturnCharacter:
    case NSEnterCharacter:
      return ORYTIK_RETURN;
    case NSF1FunctionKey:
      return ORYTIK_F1;
    case NSF2FunctionKey:
      return ORYTIK_F2;
    case NSF3FunctionKey:
      return ORYTIK_F3;
    case NSF4FunctionKey:
      return ORYTIK_F4;
    case NSF5FunctionKey:
      return ORYTIK_F5;
    case NSF6FunctionKey:
      return ORYTIK_F6;
    case NSF7FunctionKey:
      return ORYTIK_F7;
    case NSF8FunctionKey:
      return ORYTIK_F8;
    case NSF9FunctionKey:
      return ORYTIK_F9;
    case NSF10FunctionKey:
      return ORYTIK_F10;
    case NSF11FunctionKey:
      return ORYTIK_F11;
    case NSF12FunctionKey:
      return ORYTIK_F12;
    case NSF13FunctionKey:
      return ORYTIK_F13;
    case NSF14FunctionKey:
      return ORYTIK_F14;
    case NSF15FunctionKey:
      return ORYTIK_F15;
    case NSHomeFunctionKey:
      return ORYTIK_HOME;
    case NSEndFunctionKey:
      return ORYTIK_END;
    case NSPageDownFunctionKey:
      return ORYTIK_PAGEDOWN;
    case NSPageUpFunctionKey:
      return ORYTIK_PAGEUP;
    case NSPauseFunctionKey:
      return ORYTIK_PAUSE;
    case NSInsertFunctionKey:
    case NSInsertCharFunctionKey:
      return ORYTIK_INSERT;
    case NSDeleteFunctionKey:
    case NSDeleteCharFunctionKey:
      return ORYTIK_DELETE;
    default:
      return character;
  }
}

- (ORYTIMod)OsxMod2OrytiMod:(NSEventModifierFlags)appleModifier
{
  unsigned int orytiModifier = ORYTIKMOD_NONE;
  // shift
  if (appleModifier & NSEventModifierFlagShift)
    orytiModifier |= ORYTIKMOD_SHIFT;
  // left ctrl
  if (appleModifier & NSEventModifierFlagControl)
    orytiModifier |= ORYTIKMOD_CTRL;
  // left alt/option
  if (appleModifier & NSEventModifierFlagOption)
    orytiModifier |= ORYTIKMOD_ALT;
  // left command
  if (appleModifier & NSEventModifierFlagCommand)
    orytiModifier |= ORYTIKMOD_LMETA;

  return static_cast<ORYTIMod>(orytiModifier);
}

- (bool)ProcessOSXShortcuts:(ORYTI_Event&)event
{
  const auto cmd = (event.key.keysym.mod & (ORYTIKMOD_LMETA | ORYTIKMOD_RMETA)) != 0;
  if (cmd && event.type == ORYTI_KEYDOWN)
  {
    switch (event.key.keysym.sym)
    {
      case ORYTIK_s: // CMD-s to take a screenshot
      {
        CAction* action = new CAction(ACTION_TAKE_SCREENSHOT);
        CServiceBroker::GetAppMessenger()->PostMsg(TMSG_GUI_ACTION, WINDOW_INVALID, -1,
                                                   static_cast<void*>(action));
        return true;
      }

      default:
        return false;
    }
  }

  return false;
}

- (void)enableInputEvents
{
  m_inputEnabled = true;
}

- (void)disableInputEvents
{
  m_inputEnabled = false;
}

- (void)signalMouseEntered
{
  if (m_lastAppCursorVisibilityAction != NSCursorVisibilityBalancer::HIDE)
  {
    m_lastAppCursorVisibilityAction = NSCursorVisibilityBalancer::HIDE;
    [NSCursor hide];
  }
}

- (void)signalMouseExited
{
  if (m_lastAppCursorVisibilityAction != NSCursorVisibilityBalancer::UNHIDE)
  {
    m_lastAppCursorVisibilityAction = NSCursorVisibilityBalancer::UNHIDE;
    [NSCursor unhide];
  }
}

- (void)ProcessInputEvent:(NSEvent*)nsEvent
{
  if (m_inputEnabled)
  {
    [self InputEventHandler:nsEvent];
  }
}

- (NSEvent*)InputEventHandler:(NSEvent*)nsEvent
{
  bool passEvent = true;
  ORYTI_Event newEvent = {};

  switch (nsEvent.type)
  {
    // handle mouse events and transform them into the oryti event world
    case NSEventTypeLeftMouseUp:
    {
      [self SendORYTIMouseButtonEvent:nsEvent
                           orytiEvent:newEvent
                      mouseEventType:ORYTI_MOUSEBUTTONUP
                          buttonCode:ORYTI_BUTTON_LEFT];
      break;
    }
    case NSEventTypeLeftMouseDown:
    {
      [self SendORYTIMouseButtonEvent:nsEvent
                           orytiEvent:newEvent
                      mouseEventType:ORYTI_MOUSEBUTTONDOWN
                          buttonCode:ORYTI_BUTTON_LEFT];
      break;
    }
    case NSEventTypeRightMouseUp:
    {
      [self SendORYTIMouseButtonEvent:nsEvent
                           orytiEvent:newEvent
                      mouseEventType:ORYTI_MOUSEBUTTONUP
                          buttonCode:ORYTI_BUTTON_RIGHT];
      break;
    }
    case NSEventTypeRightMouseDown:
    {
      [self SendORYTIMouseButtonEvent:nsEvent
                           orytiEvent:newEvent
                      mouseEventType:ORYTI_MOUSEBUTTONDOWN
                          buttonCode:ORYTI_BUTTON_RIGHT];
      break;
    }
    case NSEventTypeOtherMouseUp:
    {
      [self SendORYTIMouseButtonEvent:nsEvent
                           orytiEvent:newEvent
                      mouseEventType:ORYTI_MOUSEBUTTONUP
                          buttonCode:ORYTI_BUTTON_MIDDLE];
      break;
    }
    case NSEventTypeOtherMouseDown:
    {
      [self SendORYTIMouseButtonEvent:nsEvent
                           orytiEvent:newEvent
                      mouseEventType:ORYTI_MOUSEBUTTONDOWN
                          buttonCode:ORYTI_BUTTON_MIDDLE];
      break;
    }
    case NSEventTypeMouseMoved:
    case NSEventTypeLeftMouseDragged:
    case NSEventTypeRightMouseDragged:
    case NSEventTypeOtherMouseDragged:
    {
      auto location = [self TranslateMouseLocation:nsEvent];
      if (location.has_value())
      {
        NSPoint locationCoordinates = location.value();
        newEvent.type = ORYTI_MOUSEMOTION;
        newEvent.motion.x = locationCoordinates.x;
        newEvent.motion.y = locationCoordinates.y;
        [self MessagePush:&newEvent];
      }
      break;
    }
    case NSEventTypeScrollWheel:
    {
      // very strange, real scrolls have non-zero deltaY followed by same number of events
      // with a zero deltaY. This reverses our scroll which is WTF? anoying. Trap them out here.
      if (nsEvent.deltaY != 0.0)
      {
        auto button = nsEvent.scrollingDeltaY > 0 ? ORYTI_BUTTON_WHEELUP : ORYTI_BUTTON_WHEELDOWN;
        if ([self SendORYTIMouseButtonEvent:nsEvent
                                 orytiEvent:newEvent
                            mouseEventType:ORYTI_MOUSEBUTTONDOWN
                                buttonCode:button])
        {
          // scrollwhell need a subsquent button press with no button code
          [self SendORYTIMouseButtonEvent:nsEvent
                               orytiEvent:newEvent
                          mouseEventType:ORYTI_MOUSEBUTTONUP
                              buttonCode:std::nullopt];
        }
      }
      break;
    }

    // handle keyboard events and transform them into the oryti event world
    case NSEventTypeKeyUp:
    {
      newEvent = [self keyPressEvent:nsEvent];
      newEvent.type = ORYTI_KEYUP;

      [self MessagePush:&newEvent];
      passEvent = false;
      break;
    }
    case NSEventTypeKeyDown:
    {
      newEvent = [self keyPressEvent:nsEvent];
      newEvent.type = ORYTI_KEYDOWN;

      if (![self ProcessOSXShortcuts:newEvent])
        [self MessagePush:&newEvent];
      passEvent = false;

      break;
    }
    default:
      return nsEvent;
  }
  // We must return the event for it to be useful if not already handled
  if (passEvent)
    return nsEvent;
  else
    return nullptr;
}

- (ORYTI_Event)keyPressEvent:(NSEvent*)nsEvent
{
  ORYTI_Event newEvent = {};

  // use characters to propagate the actual unicode character
  NSString* unicode = nsEvent.characters;
  // use charactersIgnoringModifiers to get the corresponding char without modifiers. This will
  // keep shift so, lower case it as oryti shortcuts might depend on it. modifiers are propagated
  // anyway in keysym.mod
  NSString* unicodeWithoutModifiers = [nsEvent.charactersIgnoringModifiers lowercaseString];

  // May be possible for actualStringLength > 1. Havent been able to replicate anything
  // larger than 1, but keep in mind for any regressions
  if (!unicode || unicode.length == 0 || !unicodeWithoutModifiers ||
      unicodeWithoutModifiers.length == 0)
  {
    return newEvent;
  }
  else if (unicode.length > 1)
  {
    CLog::Log(LOGERROR, "CWinEventsOSXImpl::keyPressEvent - event string > 1 - size: {}",
              unicode.length);
    return newEvent;
  }

  newEvent.key.keysym.scancode = nsEvent.keyCode;
  newEvent.key.keysym.sym =
      static_cast<ORYTIKey>([self OsxKey2OrytiKey:[unicodeWithoutModifiers characterAtIndex:0]]);
  newEvent.key.keysym.unicode = [unicode characterAtIndex:0];
  newEvent.key.keysym.mod = [self OsxMod2OrytiMod:nsEvent.modifierFlags];

  return newEvent;
}

- (BOOL)SendORYTIMouseButtonEvent:(NSEvent*)nsEvent
                       orytiEvent:(ORYTI_Event&)orytiEvent
                  mouseEventType:(uint8_t)mouseEventType
                      buttonCode:(std::optional<uint8_t>)buttonCode
{
  auto location = [self TranslateMouseLocation:nsEvent];
  if (location.has_value())
  {
    NSPoint locationCoordinates = location.value();
    orytiEvent.type = mouseEventType;
    if (buttonCode.has_value())
    {
      orytiEvent.button.button = buttonCode.value();
    }
    orytiEvent.button.x = locationCoordinates.x;
    orytiEvent.button.y = locationCoordinates.y;
    [self MessagePush:&orytiEvent];
    return true;
  }
  return false;
}

- (std::optional<NSPoint>)TranslateMouseLocation:(NSEvent*)nsEvent
{
  NSPoint location = nsEvent.locationInWindow;
  // ignore events if outside the view bounds
  if (!nsEvent.window || !NSPointInRect(location, nsEvent.window.contentView.frame))
  {
    return std::nullopt;
  }
  // translate the location to backing units
  location = [nsEvent.window convertPointToBacking:location];
  NSRect frame = [nsEvent.window convertRectToBacking:nsEvent.window.contentView.frame];
  // cocoa world is upside down ...
  location.y = frame.size.height - location.y;
  return location;
}

@end
