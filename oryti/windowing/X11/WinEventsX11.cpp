/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "WinEventsX11.h"

#include "ServiceBroker.h"
#include "application/AppInboundProtocol.h"
#include "application/Application.h"
#include "cores/AudioEngine/Interfaces/AE.h"
#include "guilib/GUIComponent.h"
#include "guilib/GUIWindowManager.h"
#include "input/InputManager.h"
#include "input/mouse/MouseStat.h"
#include "messaging/ApplicationMessenger.h"
#include "utils/CharsetConverter.h"
#include "utils/log.h"
#include "windowing/WinEvents.h"
#include "windowing/X11/WinSystemX11.h"

#include <stdexcept>

#include <X11/XF86keysym.h>
#include <X11/Xlib.h>
#include <X11/extensions/Xrandr.h>
#include <X11/keysymdef.h>

using namespace ORYTI::WINDOWING::X11;

static uint32_t SymMappingsX11[][2] =
{
  {XK_BackSpace, ORYTIK_BACKSPACE}
, {XK_Tab, ORYTIK_TAB}
, {XK_Clear, ORYTIK_CLEAR}
, {XK_Return, ORYTIK_RETURN}
, {XK_Pause, ORYTIK_PAUSE}
, {XK_Escape, ORYTIK_ESCAPE}
, {XK_Delete, ORYTIK_DELETE}
// multi-media keys
, {XF86XK_Back, ORYTIK_BROWSER_BACK}
, {XF86XK_Forward, ORYTIK_BROWSER_FORWARD}
, {XF86XK_Refresh, ORYTIK_BROWSER_REFRESH}
, {XF86XK_Stop, ORYTIK_BROWSER_STOP}
, {XF86XK_Search, ORYTIK_BROWSER_SEARCH}
, {XF86XK_Favorites, ORYTIK_BROWSER_FAVORITES}
, {XF86XK_HomePage, ORYTIK_BROWSER_HOME}
, {XF86XK_AudioMute, ORYTIK_VOLUME_MUTE}
, {XF86XK_AudioLowerVolume, ORYTIK_VOLUME_DOWN}
, {XF86XK_AudioRaiseVolume, ORYTIK_VOLUME_UP}
, {XF86XK_AudioNext, ORYTIK_MEDIA_NEXT_TRACK}
, {XF86XK_AudioPrev, ORYTIK_MEDIA_PREV_TRACK}
, {XF86XK_AudioStop, ORYTIK_MEDIA_STOP}
, {XF86XK_AudioPause, ORYTIK_MEDIA_PLAY_PAUSE}
, {XF86XK_Mail, ORYTIK_LAUNCH_MAIL}
, {XF86XK_Select, ORYTIK_LAUNCH_MEDIA_SELECT}
, {XF86XK_Launch0, ORYTIK_LAUNCH_APP1}
, {XF86XK_Launch1, ORYTIK_LAUNCH_APP2}
, {XF86XK_WWW, ORYTIK_LAUNCH_FILE_BROWSER}
, {XF86XK_AudioMedia, ORYTIK_LAUNCH_MEDIA_CENTER }
  // Numeric keypad
, {XK_KP_0, ORYTIK_KP0}
, {XK_KP_1, ORYTIK_KP1}
, {XK_KP_2, ORYTIK_KP2}
, {XK_KP_3, ORYTIK_KP3}
, {XK_KP_4, ORYTIK_KP4}
, {XK_KP_5, ORYTIK_KP5}
, {XK_KP_6, ORYTIK_KP6}
, {XK_KP_7, ORYTIK_KP7}
, {XK_KP_8, ORYTIK_KP8}
, {XK_KP_9, ORYTIK_KP9}
, {XK_KP_Separator, ORYTIK_KP_PERIOD}
, {XK_KP_Divide, ORYTIK_KP_DIVIDE}
, {XK_KP_Multiply, ORYTIK_KP_MULTIPLY}
, {XK_KP_Subtract, ORYTIK_KP_MINUS}
, {XK_KP_Add, ORYTIK_KP_PLUS}
, {XK_KP_Enter, ORYTIK_KP_ENTER}
, {XK_KP_Equal, ORYTIK_KP_EQUALS}
  // Arrows + Home/End pad
, {XK_Up, ORYTIK_UP}
, {XK_Down, ORYTIK_DOWN}
, {XK_Right, ORYTIK_RIGHT}
, {XK_Left, ORYTIK_LEFT}
, {XK_Insert, ORYTIK_INSERT}
, {XK_Home, ORYTIK_HOME}
, {XK_End, ORYTIK_END}
, {XK_Page_Up, ORYTIK_PAGEUP}
, {XK_Page_Down, ORYTIK_PAGEDOWN}
  // Function keys
, {XK_F1, ORYTIK_F1}
, {XK_F2, ORYTIK_F2}
, {XK_F3, ORYTIK_F3}
, {XK_F4, ORYTIK_F4}
, {XK_F5, ORYTIK_F5}
, {XK_F6, ORYTIK_F6}
, {XK_F7, ORYTIK_F7}
, {XK_F8, ORYTIK_F8}
, {XK_F9, ORYTIK_F9}
, {XK_F10, ORYTIK_F10}
, {XK_F11, ORYTIK_F11}
, {XK_F12, ORYTIK_F12}
, {XK_F13, ORYTIK_F13}
, {XK_F14, ORYTIK_F14}
, {XK_F15, ORYTIK_F15}
  // Key state modifier keys
, {XK_Num_Lock, ORYTIK_NUMLOCK}
, {XK_Caps_Lock, ORYTIK_CAPSLOCK}
, {XK_Scroll_Lock, ORYTIK_SCROLLOCK}
, {XK_Shift_R, ORYTIK_RSHIFT}
, {XK_Shift_L, ORYTIK_LSHIFT}
, {XK_Control_R, ORYTIK_RCTRL}
, {XK_Control_L, ORYTIK_LCTRL}
, {XK_Alt_R, ORYTIK_RALT}
, {XK_Alt_L, ORYTIK_LALT}
, {XK_Meta_R, ORYTIK_RMETA}
, {XK_Meta_L, ORYTIK_LMETA}
, {XK_Super_L, ORYTIK_LSUPER}
, {XK_Super_R, ORYTIK_RSUPER}
, {XK_Mode_switch, ORYTIK_MODE}
, {XK_Multi_key, ORYTIK_COMPOSE}
  // Miscellaneous function keys
, {XK_Help, ORYTIK_HELP}
, {XK_Print, ORYTIK_PRINT}
//, {0, ORYTIK_SYSREQ}
, {XK_Break, ORYTIK_BREAK}
, {XK_Menu, ORYTIK_MENU}
, {XF86XK_PowerOff, ORYTIK_POWER}
, {XF86XK_Sleep, ORYTIK_SLEEP}
, {XK_EcuSign, ORYTIK_EURO}
, {XK_Undo, ORYTIK_UNDO}
  /* Media keys */
, {XF86XK_Eject, ORYTIK_EJECT}
, {XF86XK_Stop, ORYTIK_STOP}
, {XF86XK_AudioRecord, ORYTIK_RECORD}
, {XF86XK_AudioRewind, ORYTIK_REWIND}
, {XF86XK_Phone, ORYTIK_PHONE}
, {XF86XK_AudioPlay, ORYTIK_PLAY}
, {XF86XK_AudioRandomPlay, ORYTIK_SHUFFLE}
, {XF86XK_AudioForward, ORYTIK_FASTFORWARD}
};

CWinEventsX11::CWinEventsX11(CWinSystemX11& winSystem) : m_winSystem(winSystem)
{
}

CWinEventsX11::~CWinEventsX11()
{
  Quit();
}

bool CWinEventsX11::Init(Display *dpy, Window win)
{
  if (m_display)
    return true;

  m_display = dpy;
  m_window = win;
  m_keybuf_len = 32*sizeof(char);
  m_keybuf = (char*)malloc(m_keybuf_len);
  m_keymodState = 0;
  m_wmDeleteMessage = XInternAtom(dpy, "WM_DELETE_WINDOW", False);
  m_structureChanged = false;
  m_xrrEventPending = false;

  // open input method
  char *old_locale = NULL, *old_modifiers = NULL;
  char res_name[8];
  const char *p;

  // set resource name to oryti, not used
  strcpy(res_name, "oryti");

  // save current locale, this should be "C"
  p = setlocale(LC_ALL, NULL);
  if (p)
  {
    old_locale = (char*)malloc(strlen(p) +1);
    strcpy(old_locale, p);
  }
  p = XSetLocaleModifiers(NULL);
  if (p)
  {
    old_modifiers = (char*)malloc(strlen(p) +1);
    strcpy(old_modifiers, p);
  }

  // set users preferences and open input method
  p = setlocale(LC_ALL, "");
  XSetLocaleModifiers("");
  m_xim = XOpenIM(m_display, NULL, res_name, res_name);

  // restore old locale
  if (old_locale)
  {
    setlocale(LC_ALL, old_locale);
    free(old_locale);
  }
  if (old_modifiers)
  {
    XSetLocaleModifiers(old_modifiers);
    free(old_modifiers);
  }

  m_xic = NULL;
  if (m_xim)
  {
    m_xic = XCreateIC(m_xim,
                      XNClientWindow, m_window,
                      XNFocusWindow, m_window,
                      XNInputStyle, XIMPreeditNothing | XIMStatusNothing,
                      XNResourceName, res_name,
                      XNResourceClass, res_name,
                      nullptr);
  }

  if (!m_xic)
    CLog::Log(LOGWARNING,"CWinEventsX11::Init - no input method found");

  // build Keysym lookup table
  for (const auto& symMapping : SymMappingsX11)
  {
    m_symLookupTable[symMapping[0]] = symMapping[1];
  }

  // register for xrandr events
  int iReturn;
  XRRQueryExtension(m_display, &m_RREventBase, &iReturn);
  int numScreens = XScreenCount(m_display);
  for (int i = 0; i < numScreens; i++)
  {
    XRRSelectInput(m_display, RootWindow(m_display, i), RRScreenChangeNotifyMask | RRCrtcChangeNotifyMask | RROutputChangeNotifyMask | RROutputPropertyNotifyMask);
  }

  return true;
}

void CWinEventsX11::Quit()
{
  free(m_keybuf);
  m_keybuf = nullptr;

  if (m_xic)
  {
    XUnsetICFocus(m_xic);
    XDestroyIC(m_xic);
    m_xic = nullptr;
  }

  if (m_xim)
  {
    XCloseIM(m_xim);
    m_xim = nullptr;
  }

  m_symLookupTable.clear();

  m_display = nullptr;
}

bool CWinEventsX11::HasStructureChanged()
{
  if (!m_display)
    return false;

  bool ret = m_structureChanged;
  m_structureChanged = false;
  return ret;
}

void CWinEventsX11::SetXRRFailSafeTimer(std::chrono::milliseconds duration)
{
  if (!m_display)
    return;

  m_xrrFailSafeTimer.Set(duration);
  m_xrrEventPending = true;
}

bool CWinEventsX11::MessagePump()
{
  if (!m_display)
    return false;

  bool ret = false;
  XEvent xevent;
  unsigned long serial = 0;
  std::shared_ptr<CAppInboundProtocol> appPort = CServiceBroker::GetAppPort();

  while (m_display && XPending(m_display))
  {
    memset(&xevent, 0, sizeof (XEvent));
    XNextEvent(m_display, &xevent);

    if (m_display && (xevent.type == m_RREventBase + RRScreenChangeNotify))
    {
      if (xevent.xgeneric.serial == serial)
        continue;

      if (m_xrrEventPending)
      {
        m_winSystem.NotifyXRREvent();
        m_xrrEventPending = false;
        serial = xevent.xgeneric.serial;
      }

      continue;
    }
    else if (m_display && (xevent.type == m_RREventBase + RRNotify))
    {
      if (xevent.xgeneric.serial == serial)
        continue;

      XRRNotifyEvent* rrEvent = reinterpret_cast<XRRNotifyEvent*>(&xevent);
      if (rrEvent->subtype == RRNotify_OutputChange)
      {
        XRROutputChangeNotifyEvent* changeEvent = reinterpret_cast<XRROutputChangeNotifyEvent*>(&xevent);
        if (changeEvent->connection == RR_Connected ||
            changeEvent->connection == RR_Disconnected)
        {
          m_winSystem.NotifyXRREvent();
          CServiceBroker::GetActiveAE()->DeviceChange();
          serial = xevent.xgeneric.serial;
        }
      }

      continue;
    }

    if (XFilterEvent(&xevent, None))
      continue;

    switch (xevent.type)
    {
      case MapNotify:
      {
        if (appPort)
          appPort->SetRenderGUI(true);
        break;
      }

      case UnmapNotify:
      {
        if (appPort)
          appPort->SetRenderGUI(false);
        break;
      }

      case FocusIn:
      {
        if (m_xic)
          XSetICFocus(m_xic);
        g_application.m_AppFocused = true;
        m_keymodState = 0;
        if (serial == xevent.xfocus.serial)
          break;
        m_winSystem.NotifyAppFocusChange(g_application.m_AppFocused);
        break;
      }

      case FocusOut:
      {
        if (m_xic)
          XUnsetICFocus(m_xic);
        g_application.m_AppFocused = false;
        m_winSystem.NotifyAppFocusChange(g_application.m_AppFocused);
        serial = xevent.xfocus.serial;
        break;
      }

      case Expose:
      {
        CServiceBroker::GetGUI()->GetWindowManager().MarkDirty();
        break;
      }

      case ConfigureNotify:
      {
        if (xevent.xconfigure.window != m_window)
          break;

        m_structureChanged = true;
        ORYTI_Event newEvent = {};
        newEvent.type = ORYTI_VIDEORESIZE;
        newEvent.resize.width = xevent.xconfigure.width;
        newEvent.resize.height = xevent.xconfigure.height;
        newEvent.resize.scale = 1.0;
        if (appPort)
          ret |= appPort->OnEvent(newEvent);
        CServiceBroker::GetGUI()->GetWindowManager().MarkDirty();
        break;
      }

      case ClientMessage:
      {
        if ((unsigned int)xevent.xclient.data.l[0] == m_wmDeleteMessage)
          if (!g_application.m_bStop)
            CServiceBroker::GetAppMessenger()->PostMsg(TMSG_QUIT);
        break;
      }

      case KeyPress:
      {
        ORYTI_Event newEvent = {};
        newEvent.type = ORYTI_KEYDOWN;
        KeySym xkeysym;

        // fallback if we have no IM
        if (!m_xic)
        {
          static XComposeStatus state;
          char keybuf[32];
          XLookupString(&xevent.xkey, NULL, 0, &xkeysym, NULL);
          newEvent.key.keysym.sym = LookupOrytiKeySym(xkeysym);
          newEvent.key.keysym.scancode = xevent.xkey.keycode;
          if (XLookupString(&xevent.xkey, keybuf, sizeof(keybuf), NULL, &state))
          {
            newEvent.key.keysym.unicode = keybuf[0];
          }
          ret |= ProcessKey(newEvent);
          break;
        }

        Status status;
        int len;
        len = Xutf8LookupString(m_xic, &xevent.xkey,
                                m_keybuf, m_keybuf_len,
                                &xkeysym, &status);
        if (status == XBufferOverflow)
        {
          m_keybuf_len = len;
          m_keybuf = (char*)realloc(m_keybuf, m_keybuf_len);
          if (m_keybuf == nullptr)
            throw std::runtime_error("Failed to realloc memory, insufficient memory available");
          len = Xutf8LookupString(m_xic, &xevent.xkey,
                                  m_keybuf, m_keybuf_len,
                                  &xkeysym, &status);
        }
        switch (status)
        {
          case XLookupNone:
            break;
          case XLookupChars:
          case XLookupBoth:
          {
            std::string data(m_keybuf, len);
            std::wstring keys;
            g_charsetConverter.utf8ToW(data, keys, false);

            if (keys.length() == 0)
            {
              break;
            }

            for (unsigned int i = 0; i < keys.length() - 1; i++)
            {
              newEvent.key.keysym.sym = ORYTIK_UNKNOWN;
              newEvent.key.keysym.unicode = keys[i];
              ret |= ProcessKey(newEvent);
            }
            if (keys.length() > 0)
            {
              newEvent.key.keysym.scancode = xevent.xkey.keycode;
              XLookupString(&xevent.xkey, NULL, 0, &xkeysym, NULL);
              newEvent.key.keysym.sym = LookupOrytiKeySym(xkeysym);
              newEvent.key.keysym.unicode = keys[keys.length() - 1];

              ret |= ProcessKey(newEvent);
            }
            break;
          }

          case XLookupKeySym:
          {
            newEvent.key.keysym.scancode = xevent.xkey.keycode;
            newEvent.key.keysym.sym = LookupOrytiKeySym(xkeysym);
            ret |= ProcessKey(newEvent);
            break;
          }

        }// switch status
        break;
      } //KeyPress

      case KeyRelease:
      {
        // if we have a queued press directly after, this is a repeat
        if (XEventsQueued(m_display, QueuedAfterReading))
        {
          XEvent next_event;
          XPeekEvent(m_display, &next_event);
          if (next_event.type == KeyPress &&
              next_event.xkey.window == xevent.xkey.window &&
              next_event.xkey.keycode == xevent.xkey.keycode &&
              (next_event.xkey.time - xevent.xkey.time < 2))
            continue;
        }

        ORYTI_Event newEvent = {};
        KeySym xkeysym;
        newEvent.type = ORYTI_KEYUP;
        xkeysym = XLookupKeysym(&xevent.xkey, 0);
        newEvent.key.keysym.scancode = xevent.xkey.keycode;
        newEvent.key.keysym.sym = LookupOrytiKeySym(xkeysym);
        ret |= ProcessKey(newEvent);
        break;
      }

      case EnterNotify:
      {
        break;
      }

      // lose mouse coverage
      case LeaveNotify:
      {
        CServiceBroker::GetInputManager().SetMouseActive(false);
        break;
      }

      case MotionNotify:
      {
        if (xevent.xmotion.window != m_window)
          break;
        ORYTI_Event newEvent = {};
        newEvent.type = ORYTI_MOUSEMOTION;
        newEvent.motion.x = (int16_t)xevent.xmotion.x;
        newEvent.motion.y = (int16_t)xevent.xmotion.y;
        if (appPort)
          ret |= appPort->OnEvent(newEvent);
        break;
      }

      case ButtonPress:
      {
        ORYTI_Event newEvent = {};
        newEvent.type = ORYTI_MOUSEBUTTONDOWN;
        newEvent.button.button = (unsigned char)xevent.xbutton.button;
        newEvent.button.x = (int16_t)xevent.xbutton.x;
        newEvent.button.y = (int16_t)xevent.xbutton.y;
        if (appPort)
          ret |= appPort->OnEvent(newEvent);
        break;
      }

      case ButtonRelease:
      {
        ORYTI_Event newEvent = {};
        newEvent.type = ORYTI_MOUSEBUTTONUP;
        newEvent.button.button = (unsigned char)xevent.xbutton.button;
        newEvent.button.x = (int16_t)xevent.xbutton.x;
        newEvent.button.y = (int16_t)xevent.xbutton.y;
        if (appPort)
          ret |= appPort->OnEvent(newEvent);
        break;
      }

      default:
      {
        break;
      }
    }// switch event.type
  }// while

  if (m_display && m_xrrEventPending && m_xrrFailSafeTimer.IsTimePast())
  {
    CLog::Log(LOGERROR,"CWinEventsX11::MessagePump - missed XRR Events");
    m_winSystem.NotifyXRREvent();
    m_xrrEventPending = false;
  }

  return ret;
}

bool CWinEventsX11::ProcessKey(ORYTI_Event &event)
{
  if (event.type == ORYTI_KEYDOWN)
  {
    // check key modifiers
    switch(event.key.keysym.sym)
    {
      case ORYTIK_LSHIFT:
        m_keymodState |= ORYTIKMOD_LSHIFT;
        break;
      case ORYTIK_RSHIFT:
        m_keymodState |= ORYTIKMOD_RSHIFT;
        break;
      case ORYTIK_LCTRL:
        m_keymodState |= ORYTIKMOD_LCTRL;
        break;
      case ORYTIK_RCTRL:
        m_keymodState |= ORYTIKMOD_RCTRL;
        break;
      case ORYTIK_LALT:
        m_keymodState |= ORYTIKMOD_LALT;
        break;
      case ORYTIK_RALT:
        m_keymodState |= ORYTIKMOD_RCTRL;
        break;
      case ORYTIK_LMETA:
        m_keymodState |= ORYTIKMOD_LMETA;
        break;
      case ORYTIK_RMETA:
        m_keymodState |= ORYTIKMOD_RMETA;
        break;
      case ORYTIK_MODE:
        m_keymodState |= ORYTIKMOD_MODE;
        break;
      default:
        break;
    }
    event.key.keysym.mod = (ORYTIMod)m_keymodState;
  }
  else if (event.type == ORYTI_KEYUP)
  {
    switch(event.key.keysym.sym)
    {
      case ORYTIK_LSHIFT:
        m_keymodState &= ~ORYTIKMOD_LSHIFT;
        break;
      case ORYTIK_RSHIFT:
        m_keymodState &= ~ORYTIKMOD_RSHIFT;
        break;
      case ORYTIK_LCTRL:
        m_keymodState &= ~ORYTIKMOD_LCTRL;
        break;
      case ORYTIK_RCTRL:
        m_keymodState &= ~ORYTIKMOD_RCTRL;
        break;
      case ORYTIK_LALT:
        m_keymodState &= ~ORYTIKMOD_LALT;
        break;
      case ORYTIK_RALT:
        m_keymodState &= ~ORYTIKMOD_RCTRL;
        break;
      case ORYTIK_LMETA:
        m_keymodState &= ~ORYTIKMOD_LMETA;
        break;
      case ORYTIK_RMETA:
        m_keymodState &= ~ORYTIKMOD_RMETA;
        break;
      case ORYTIK_MODE:
        m_keymodState &= ~ORYTIKMOD_MODE;
        break;
      default:
        break;
    }
    event.key.keysym.mod = (ORYTIMod)m_keymodState;
  }

  std::shared_ptr<CAppInboundProtocol> appPort = CServiceBroker::GetAppPort();
  if (appPort)
    appPort->OnEvent(event);
  return true;
}

ORYTIKey CWinEventsX11::LookupOrytiKeySym(KeySym keysym)
{
  // try direct mapping first
  std::map<uint32_t, uint32_t>::iterator it;
  it = m_symLookupTable.find(keysym);
  if (it != m_symLookupTable.end())
  {
    return (ORYTIKey)(it->second);
  }

  // try ascii mappings
  if (keysym>>8 == 0x00)
    return (ORYTIKey)tolower(keysym & 0xFF);

  return (ORYTIKey)keysym;
}
