/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "LibInputPointer.h"

#include "ServiceBroker.h"
#include "application/AppInboundProtocol.h"
#include "input/mouse/MouseStat.h"
#include "utils/log.h"
#include "windowing/GraphicContext.h"

#include <algorithm>
#include <string.h>

#include <linux/input.h>

void CLibInputPointer::ProcessButton(libinput_event_pointer *e)
{
  const uint32_t b = libinput_event_pointer_get_button(e);
  const bool pressed = libinput_event_pointer_get_button_state(e) == LIBINPUT_BUTTON_STATE_PRESSED;
  unsigned char oryti_button = 0;

  switch (b)
  {
    case BTN_LEFT:
      oryti_button = ORYTI_BUTTON_LEFT;
      break;
    case BTN_RIGHT:
      oryti_button = ORYTI_BUTTON_RIGHT;
      break;
    case BTN_MIDDLE:
      oryti_button = ORYTI_BUTTON_MIDDLE;
      break;
    case BTN_SIDE:
      oryti_button = ORYTI_BUTTON_X1;
      break;
    case BTN_EXTRA:
      oryti_button = ORYTI_BUTTON_X2;
       break;
    case BTN_FORWARD:
      oryti_button = ORYTI_BUTTON_X3;
      break;
    case BTN_BACK:
      oryti_button = ORYTI_BUTTON_X4;
      break;
    default:
      break;
  }

  ORYTI_Event event = {};

  event.type = pressed ? ORYTI_MOUSEBUTTONDOWN : ORYTI_MOUSEBUTTONUP;
  event.button.button = oryti_button;
  event.button.x = static_cast<uint16_t>(m_pos.X);
  event.button.y = static_cast<uint16_t>(m_pos.Y);

  CLog::Log(LOGDEBUG,
            "CLibInputPointer::{} - event.type: {}, event.button.button: {}, event.button.x: {}, "
            "event.button.y: {}",
            __FUNCTION__, event.type, event.button.button, event.button.x, event.button.y);

  std::shared_ptr<CAppInboundProtocol> appPort = CServiceBroker::GetAppPort();
  if (appPort)
    appPort->OnEvent(event);
}

void CLibInputPointer::ProcessMotion(libinput_event_pointer *e)
{
  const double dx = libinput_event_pointer_get_dx(e);
  const double dy = libinput_event_pointer_get_dy(e);

  m_pos.X += static_cast<int>(dx);
  m_pos.Y += static_cast<int>(dy);

  // limit the mouse to the screen width
  m_pos.X = std::min(CServiceBroker::GetWinSystem()->GetGfxContext().GetWidth(), m_pos.X);
  m_pos.X = std::max(0, m_pos.X);

  // limit the mouse to the screen height
  m_pos.Y = std::min(CServiceBroker::GetWinSystem()->GetGfxContext().GetHeight(), m_pos.Y);
  m_pos.Y = std::max(0, m_pos.Y);

  ORYTI_Event event = {};

  event.type = ORYTI_MOUSEMOTION;
  event.motion.x = static_cast<uint16_t>(m_pos.X);
  event.motion.y = static_cast<uint16_t>(m_pos.Y);

  CLog::Log(LOGDEBUG,
            "CLibInputPointer::{} - event.type: {}, event.motion.x: {}, event.motion.y: {}",
            __FUNCTION__, event.type, event.motion.x, event.motion.y);

  std::shared_ptr<CAppInboundProtocol> appPort = CServiceBroker::GetAppPort();
  if (appPort)
    appPort->OnEvent(event);
}

void CLibInputPointer::ProcessMotionAbsolute(libinput_event_pointer *e)
{
  m_pos.X = static_cast<int>(libinput_event_pointer_get_absolute_x_transformed(e, CServiceBroker::GetWinSystem()->GetGfxContext().GetWidth()));
  m_pos.Y = static_cast<int>(libinput_event_pointer_get_absolute_y_transformed(e, CServiceBroker::GetWinSystem()->GetGfxContext().GetHeight()));

  ORYTI_Event event = {};
  event.type = ORYTI_MOUSEMOTION;
  event.motion.x = static_cast<uint16_t>(m_pos.X);
  event.motion.y = static_cast<uint16_t>(m_pos.Y);

  CLog::Log(LOGDEBUG,
            "CLibInputPointer::{} - event.type: {}, event.motion.x: {}, event.motion.y: {}",
            __FUNCTION__, event.type, event.motion.x, event.motion.y);

  std::shared_ptr<CAppInboundProtocol> appPort = CServiceBroker::GetAppPort();
  if (appPort)
    appPort->OnEvent(event);
}

void CLibInputPointer::ProcessAxis(libinput_event_pointer *e)
{
  unsigned char scroll = 0;
  if (!libinput_event_pointer_has_axis(e, LIBINPUT_POINTER_AXIS_SCROLL_VERTICAL))
    return;

  const double v = libinput_event_pointer_get_axis_value(e, LIBINPUT_POINTER_AXIS_SCROLL_VERTICAL);
  if (v < 0)
    scroll = ORYTI_BUTTON_WHEELUP;
  else
    scroll = ORYTI_BUTTON_WHEELDOWN;

  ORYTI_Event event = {};

  event.type = ORYTI_MOUSEBUTTONDOWN;
  event.button.button = scroll;
  event.button.x = static_cast<uint16_t>(m_pos.X);
  event.button.y = static_cast<uint16_t>(m_pos.Y);

  CLog::Log(LOGDEBUG, "CLibInputPointer::{} - scroll: {}, event.button.x: {}, event.button.y: {}",
            __FUNCTION__, scroll == ORYTI_BUTTON_WHEELUP ? "up" : "down", event.button.x,
            event.button.y);

  std::shared_ptr<CAppInboundProtocol> appPort = CServiceBroker::GetAppPort();
  if (appPort)
    appPort->OnEvent(event);

  event.type = ORYTI_MOUSEBUTTONUP;

  if (appPort)
    appPort->OnEvent(event);
}
