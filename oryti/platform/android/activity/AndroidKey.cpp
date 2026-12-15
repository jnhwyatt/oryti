/*
 *  Copyright (C) 2012-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "AndroidKey.h"

#include "ServiceBroker.h"
#include "ORYTIApp.h"
#include "input/keyboard/ORYTI_keysym.h"
#include "windowing/android/WinSystemAndroid.h"

#include "platform/android/peripherals/AndroidJoystickTranslator.h"

#include <androidjni/KeyCharacterMap.h>

typedef struct {
  int32_t nativeKey;
  uint16_t orytiKey;
} KeyMap;

static KeyMap keyMap[] = {
  { AKEYCODE_UNKNOWN         , ORYTIK_LAST },
  { AKEYCODE_SOFT_LEFT       , ORYTIK_LEFT },
  { AKEYCODE_SOFT_RIGHT      , ORYTIK_RIGHT },
  { AKEYCODE_HOME            , ORYTIK_HOME },
  { AKEYCODE_BACK            , ORYTIK_BACKSPACE },
  { AKEYCODE_CALL            , ORYTIK_LAST },
  { AKEYCODE_ENDCALL         , ORYTIK_LAST },
  { AKEYCODE_0               , ORYTIK_0 },
  { AKEYCODE_1               , ORYTIK_1 },
  { AKEYCODE_2               , ORYTIK_2 },
  { AKEYCODE_3               , ORYTIK_3 },
  { AKEYCODE_4               , ORYTIK_4 },
  { AKEYCODE_5               , ORYTIK_5 },
  { AKEYCODE_6               , ORYTIK_6 },
  { AKEYCODE_7               , ORYTIK_7 },
  { AKEYCODE_8               , ORYTIK_8 },
  { AKEYCODE_9               , ORYTIK_9 },
  { AKEYCODE_STAR            , ORYTIK_ASTERISK },
  { AKEYCODE_POUND           , ORYTIK_HASH },
  { AKEYCODE_DPAD_UP         , ORYTIK_UP },
  { AKEYCODE_DPAD_DOWN       , ORYTIK_DOWN },
  { AKEYCODE_DPAD_LEFT       , ORYTIK_LEFT },
  { AKEYCODE_DPAD_RIGHT      , ORYTIK_RIGHT },
  { AKEYCODE_DPAD_CENTER     , ORYTIK_RETURN },
  { AKEYCODE_VOLUME_UP       , ORYTIK_LAST },
  { AKEYCODE_VOLUME_DOWN     , ORYTIK_LAST },
  { AKEYCODE_POWER           , ORYTIK_LAST },
  { AKEYCODE_CAMERA          , ORYTIK_LAST },
  { AKEYCODE_CLEAR           , ORYTIK_LAST },
  { AKEYCODE_A               , ORYTIK_a },
  { AKEYCODE_B               , ORYTIK_b },
  { AKEYCODE_C               , ORYTIK_c },
  { AKEYCODE_D               , ORYTIK_d },
  { AKEYCODE_E               , ORYTIK_e },
  { AKEYCODE_F               , ORYTIK_f },
  { AKEYCODE_G               , ORYTIK_g },
  { AKEYCODE_H               , ORYTIK_h },
  { AKEYCODE_I               , ORYTIK_i },
  { AKEYCODE_J               , ORYTIK_j },
  { AKEYCODE_K               , ORYTIK_k },
  { AKEYCODE_L               , ORYTIK_l },
  { AKEYCODE_M               , ORYTIK_m },
  { AKEYCODE_N               , ORYTIK_n },
  { AKEYCODE_O               , ORYTIK_o },
  { AKEYCODE_P               , ORYTIK_p },
  { AKEYCODE_Q               , ORYTIK_q },
  { AKEYCODE_R               , ORYTIK_r },
  { AKEYCODE_S               , ORYTIK_s },
  { AKEYCODE_T               , ORYTIK_t },
  { AKEYCODE_U               , ORYTIK_u },
  { AKEYCODE_V               , ORYTIK_v },
  { AKEYCODE_W               , ORYTIK_w },
  { AKEYCODE_X               , ORYTIK_x },
  { AKEYCODE_Y               , ORYTIK_y },
  { AKEYCODE_Z               , ORYTIK_z },
  { AKEYCODE_COMMA           , ORYTIK_COMMA },
  { AKEYCODE_PERIOD          , ORYTIK_PERIOD },
  { AKEYCODE_ALT_LEFT        , ORYTIK_LALT },
  { AKEYCODE_ALT_RIGHT       , ORYTIK_RALT },
  { AKEYCODE_SHIFT_LEFT      , ORYTIK_LSHIFT },
  { AKEYCODE_SHIFT_RIGHT     , ORYTIK_RSHIFT },
  { AKEYCODE_TAB             , ORYTIK_TAB },
  { AKEYCODE_SPACE           , ORYTIK_SPACE },
  { AKEYCODE_SYM             , ORYTIK_LAST },
  { AKEYCODE_EXPLORER        , ORYTIK_LAST },
  { AKEYCODE_ENVELOPE        , ORYTIK_LAST },
  { AKEYCODE_ENTER           , ORYTIK_RETURN },
  { AKEYCODE_DEL             , ORYTIK_BACKSPACE },
  { AKEYCODE_GRAVE           , ORYTIK_BACKQUOTE },
  { AKEYCODE_MINUS           , ORYTIK_MINUS },
  { AKEYCODE_EQUALS          , ORYTIK_EQUALS },
  { AKEYCODE_LEFT_BRACKET    , ORYTIK_LEFTBRACKET },
  { AKEYCODE_RIGHT_BRACKET   , ORYTIK_RIGHTBRACKET },
  { AKEYCODE_BACKSLASH       , ORYTIK_BACKSLASH },
  { AKEYCODE_SEMICOLON       , ORYTIK_SEMICOLON },
  { AKEYCODE_APOSTROPHE      , ORYTIK_QUOTE },
  { AKEYCODE_SLASH           , ORYTIK_SLASH },
  { AKEYCODE_AT              , ORYTIK_AT },
  { AKEYCODE_NUM             , ORYTIK_NUMLOCK },
  { AKEYCODE_HEADSETHOOK     , ORYTIK_LAST },
  { AKEYCODE_FOCUS           , ORYTIK_LAST },   // *Camera* focus
  { AKEYCODE_PLUS            , ORYTIK_PLUS },
  { AKEYCODE_MENU            , ORYTIK_MENU },
  { AKEYCODE_NOTIFICATION    , ORYTIK_LAST },
  { AKEYCODE_MUTE            , ORYTIK_LAST },
  { AKEYCODE_PAGE_UP         , ORYTIK_PAGEUP },
  { AKEYCODE_PAGE_DOWN       , ORYTIK_PAGEDOWN },
  { AKEYCODE_MOVE_HOME       , ORYTIK_HOME },
  { AKEYCODE_MOVE_END        , ORYTIK_END },
  { AKEYCODE_PICTSYMBOLS     , ORYTIK_LAST },
  { AKEYCODE_SWITCH_CHARSET  , ORYTIK_LAST },
  { AKEYCODE_BUTTON_A        , ORYTIK_LAST },
  { AKEYCODE_BUTTON_B        , ORYTIK_LAST },
  { AKEYCODE_BUTTON_C        , ORYTIK_LAST },
  { AKEYCODE_BUTTON_X        , ORYTIK_LAST },
  { AKEYCODE_BUTTON_Y        , ORYTIK_LAST },
  { AKEYCODE_BUTTON_Z        , ORYTIK_LAST },
  { AKEYCODE_BUTTON_L1       , ORYTIK_PAGEDOWN },
  { AKEYCODE_BUTTON_R1       , ORYTIK_PAGEUP },
  { AKEYCODE_BUTTON_L2       , ORYTIK_LAST },
  { AKEYCODE_BUTTON_R2       , ORYTIK_LAST },
  { AKEYCODE_BUTTON_THUMBL   , ORYTIK_LAST },
  { AKEYCODE_BUTTON_THUMBR   , ORYTIK_LAST },
  { AKEYCODE_BUTTON_START    , ORYTIK_LAST },
  { AKEYCODE_BUTTON_SELECT   , ORYTIK_LAST },
  { AKEYCODE_BUTTON_MODE     , ORYTIK_LAST },
  { AKEYCODE_ESCAPE          , ORYTIK_ESCAPE },
  { AKEYCODE_FORWARD_DEL     , ORYTIK_DELETE },
  { AKEYCODE_CTRL_LEFT       , ORYTIK_LCTRL },
  { AKEYCODE_CTRL_RIGHT      , ORYTIK_RCTRL },
  { AKEYCODE_CAPS_LOCK       , ORYTIK_CAPSLOCK },
  { AKEYCODE_SCROLL_LOCK     , ORYTIK_SCROLLOCK },
  { AKEYCODE_INSERT          , ORYTIK_INSERT },
  { AKEYCODE_FORWARD         , ORYTIK_MEDIA_FASTFORWARD },
  { AKEYCODE_GUIDE           , ORYTIK_GUIDE },
  { AKEYCODE_SETTINGS        , ORYTIK_SETTINGS },
  { AKEYCODE_INFO            , ORYTIK_INFO },
  { AKEYCODE_PROG_RED        , ORYTIK_RED },
  { AKEYCODE_PROG_GREEN      , ORYTIK_GREEN },
  { AKEYCODE_PROG_YELLOW     , ORYTIK_YELLOW },
  { AKEYCODE_PROG_BLUE       , ORYTIK_BLUE },
  { AKEYCODE_CHANNEL_UP      , ORYTIK_PAGEUP },
  { AKEYCODE_CHANNEL_DOWN    , ORYTIK_PAGEDOWN },

  { AKEYCODE_F1              , ORYTIK_F1 },
  { AKEYCODE_F2              , ORYTIK_F2 },
  { AKEYCODE_F3              , ORYTIK_F3 },
  { AKEYCODE_F4              , ORYTIK_F4 },
  { AKEYCODE_F5              , ORYTIK_F5 },
  { AKEYCODE_F6              , ORYTIK_F6 },
  { AKEYCODE_F7              , ORYTIK_F7 },
  { AKEYCODE_F8              , ORYTIK_F8 },
  { AKEYCODE_F9              , ORYTIK_F9 },
  { AKEYCODE_F10             , ORYTIK_F10 },
  { AKEYCODE_F11             , ORYTIK_F11 },
  { AKEYCODE_F12             , ORYTIK_F12 },
};

static KeyMap MediakeyMap[] = {
  { AKEYCODE_MEDIA_PLAY_PAUSE, ORYTIK_MEDIA_PLAY_PAUSE },
  { AKEYCODE_MEDIA_STOP      , ORYTIK_MEDIA_STOP },
  { AKEYCODE_MEDIA_NEXT      , ORYTIK_MEDIA_NEXT_TRACK },
  { AKEYCODE_MEDIA_PREVIOUS  , ORYTIK_MEDIA_PREV_TRACK },
  { AKEYCODE_MEDIA_REWIND    , ORYTIK_MEDIA_REWIND },
  { AKEYCODE_MEDIA_FAST_FORWARD , ORYTIK_MEDIA_FASTFORWARD },
  { AKEYCODE_MEDIA_PLAY      , ORYTIK_MEDIA_PLAY_PAUSE },
  { AKEYCODE_MEDIA_PAUSE     , ORYTIK_MEDIA_PLAY_PAUSE },
  { AKEYCODE_MEDIA_RECORD    , ORYTIK_RECORD },
  { AKEYCODE_MEDIA_EJECT     , ORYTIK_EJECT },
};

static KeyMap SearchkeyMap[] = {
  { AKEYCODE_SEARCH          , ORYTIK_BROWSER_SEARCH },
};

bool CAndroidKey::m_handleMediaKeys = true;
bool CAndroidKey::m_handleSearchKeys = false;

bool CAndroidKey::onKeyboardEvent(AInputEvent *event)
{
  if (event == NULL)
    return false;

  bool ret = true;

  int32_t flags   = AKeyEvent_getFlags(event);
  int32_t state   = AKeyEvent_getMetaState(event);
  int32_t action  = AKeyEvent_getAction(event);
  int32_t repeat  = AKeyEvent_getRepeatCount(event);
  int32_t keycode = AKeyEvent_getKeyCode(event);
  int32_t source = AInputEvent_getSource(event);

  int32_t deviceId = AInputEvent_getDeviceId(event);
  uint16_t unicode = 0;
  CJNIKeyCharacterMap map = CJNIKeyCharacterMap::load(deviceId);
  if (map)
    unicode = map.get(keycode, state);

  // Check if we got some special key
  uint16_t sym = ORYTIK_UNKNOWN;
  for (unsigned int index = 0; index < sizeof(keyMap) / sizeof(KeyMap); index++)
  {
    if (keycode == keyMap[index].nativeKey)
    {
      sym = keyMap[index].orytiKey;
      break;
    }
  }
  if (sym == ORYTIK_UNKNOWN && m_handleMediaKeys)
  {
    for (unsigned int index = 0; index < sizeof(MediakeyMap) / sizeof(KeyMap); index++)
    {
      if (keycode == MediakeyMap[index].nativeKey)
      {
        sym = MediakeyMap[index].orytiKey;
        break;
      }
    }
  }

  if (sym == ORYTIK_UNKNOWN && m_handleSearchKeys)
  {
    for (unsigned int index = 0; index < sizeof(SearchkeyMap) / sizeof(KeyMap); index++)
    {
      if (keycode == SearchkeyMap[index].nativeKey)
      {
        sym = SearchkeyMap[index].orytiKey;
        break;
      }
    }
  }

  // check if this is a key we don't want to handle
  if (sym == ORYTIK_LAST || sym == ORYTIK_UNKNOWN)
  {
    CORYTIApp::android_printf("CAndroidKey: key ignored (code: %d)", keycode);
    return false;
  }

  uint16_t modifiers = 0;
  if (state & AMETA_ALT_LEFT_ON)
    modifiers |= ORYTIKMOD_LALT;
  if (state & AMETA_ALT_RIGHT_ON)
    modifiers |= ORYTIKMOD_RALT;
  if (state & AMETA_SHIFT_LEFT_ON)
    modifiers |= ORYTIKMOD_LSHIFT;
  if (state & AMETA_SHIFT_RIGHT_ON)
    modifiers |= ORYTIKMOD_RSHIFT;
  if (state & AMETA_CTRL_LEFT_ON)
    modifiers |= ORYTIKMOD_LCTRL;
  if (state & AMETA_CTRL_RIGHT_ON)
    modifiers |= ORYTIKMOD_RCTRL;
  //! @todo implement
  /*
  if (state & AMETA_SYM_ON)
    modifiers |= 0x000?;*/

  switch (action)
  {
    case AKEY_EVENT_ACTION_DOWN:
      CORYTIApp::android_printf("CAndroidKey: key down (dev: %d; src: %d; code: %d (%s); repeat: "
                               "%d; flags: 0x%0X; alt: %s; shift: %s; sym: %s)",
                               deviceId, source, keycode,
                               PERIPHERALS::CAndroidJoystickTranslator::TranslateKeyCode(keycode),
                               repeat, flags, (state & AMETA_ALT_ON) ? "yes" : "no",
                               (state & AMETA_SHIFT_ON) ? "yes" : "no",
                               (state & AMETA_SYM_ON) ? "yes" : "no");
      ORYTI_Key(static_cast<uint32_t>(keycode), sym, modifiers, unicode, false);
      break;

    case AKEY_EVENT_ACTION_UP:
      CORYTIApp::android_printf("CAndroidKey: key up (dev: %d; src: %d; code: %d (%s); repeat: %d; "
                               "flags: 0x%0X; alt: %s; shift: %s; sym: %s)",
                               deviceId, source, keycode,
                               PERIPHERALS::CAndroidJoystickTranslator::TranslateKeyCode(keycode),
                               repeat, flags, (state & AMETA_ALT_ON) ? "yes" : "no",
                               (state & AMETA_SHIFT_ON) ? "yes" : "no",
                               (state & AMETA_SYM_ON) ? "yes" : "no");
      ORYTI_Key(static_cast<uint32_t>(keycode), sym, modifiers, unicode, true);
      break;

    case AKEY_EVENT_ACTION_MULTIPLE:
      CORYTIApp::android_printf("CAndroidKey: key multiple (dev: %d; src: %d; code: %d (%s); "
                               "repeat: %d; flags: 0x%0X; alt: %s; shift: %s; sym: %s)",
                               deviceId, source, keycode,
                               PERIPHERALS::CAndroidJoystickTranslator::TranslateKeyCode(keycode),
                               repeat, flags, (state & AMETA_ALT_ON) ? "yes" : "no",
                               (state & AMETA_SHIFT_ON) ? "yes" : "no",
                               (state & AMETA_SYM_ON) ? "yes" : "no");
      return false;
      break;

    default:
      CORYTIApp::android_printf("CAndroidKey: unknown key (dev: %d; src: %d; code: %d (%s); repeat: "
                               "%d; flags: 0x%0X; alt: %s; shift: %s; sym: %s)",
                               deviceId, source, keycode,
                               PERIPHERALS::CAndroidJoystickTranslator::TranslateKeyCode(keycode),
                               repeat, flags, (state & AMETA_ALT_ON) ? "yes" : "no",
                               (state & AMETA_SHIFT_ON) ? "yes" : "no",
                               (state & AMETA_SYM_ON) ? "yes" : "no");
      return false;
      break;
  }

  return ret;
}

void CAndroidKey::ORYTI_Key(
    uint32_t code, uint16_t key, uint16_t modifiers, uint16_t unicode, bool up)
{
  CWinSystemAndroid* winSystem(dynamic_cast<CWinSystemAndroid*>(CServiceBroker::GetWinSystem()));
  if (!winSystem)
    return;

  ORYTI_Event newEvent = {};

  unsigned char type = up ? ORYTI_KEYUP : ORYTI_KEYDOWN;
  newEvent.type = type;
  newEvent.key.keysym.scancode = code;
  newEvent.key.keysym.sym = (ORYTIKey)key;
  newEvent.key.keysym.unicode = unicode;
  newEvent.key.keysym.mod = (ORYTIMod)modifiers;

  //CORYTIApp::android_printf("ORYTI_Key(%u, %u, 0x%04X, %d)", code, key, modifiers, up);
  winSystem->MessagePush(&newEvent);
}
