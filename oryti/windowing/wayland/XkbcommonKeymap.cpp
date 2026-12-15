/*
 *  Copyright (C) 2017-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "XkbcommonKeymap.h"

#include "Util.h"
#include "utils/StringUtils.h"
#include "utils/log.h"

#include <iostream>
#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <unordered_map>
#include <vector>

using namespace ORYTI::WINDOWING::WAYLAND;

namespace
{
static const std::unordered_map<xkb_log_level, int> logLevelMap = {
    {XKB_LOG_LEVEL_CRITICAL, LOGERROR},  {XKB_LOG_LEVEL_ERROR, LOGERROR},
    {XKB_LOG_LEVEL_WARNING, LOGWARNING}, {XKB_LOG_LEVEL_INFO, LOGINFO},
    {XKB_LOG_LEVEL_DEBUG, LOGDEBUG},
};

static void xkbLogger(xkb_context* context,
                      xkb_log_level priority,
                      const char* format,
                      va_list args)
{
  const std::string message = StringUtils::FormatV(format, args);
  auto logLevel = logLevelMap.find(priority);
  CLog::Log(logLevel != logLevelMap.end() ? logLevel->second : LOGDEBUG, "[xkb] {}", message);
}

struct ModifierNameORYTIMapping
{
  const char* name;
  ORYTIMod oryti;
};

static const std::vector<ModifierNameORYTIMapping> ModifierNameORYTIMappings = {
    {XKB_MOD_NAME_CTRL, ORYTIKMOD_LCTRL},
    {XKB_MOD_NAME_SHIFT, ORYTIKMOD_LSHIFT},
    {XKB_MOD_NAME_LOGO, ORYTIKMOD_LSUPER},
    {XKB_MOD_NAME_ALT, ORYTIKMOD_LALT},
    {"Meta", ORYTIKMOD_LMETA},
    {"RControl", ORYTIKMOD_RCTRL},
    {"RShift", ORYTIKMOD_RSHIFT},
    {"Hyper", ORYTIKMOD_RSUPER},
    {"AltGr", ORYTIKMOD_RALT},
    {XKB_LED_NAME_CAPS, ORYTIKMOD_CAPS},
    {XKB_LED_NAME_NUM, ORYTIKMOD_NUM},
    {XKB_LED_NAME_SCROLL, ORYTIKMOD_MODE}};

static const std::map<xkb_keycode_t, ORYTIKey> XkbKeycodeORYTIMappings = {
    // Function keys before start of ASCII printable character range
    {XKB_KEY_BackSpace, ORYTIK_BACKSPACE},
    {XKB_KEY_Tab, ORYTIK_TAB},
    {XKB_KEY_Clear, ORYTIK_CLEAR},
    {XKB_KEY_Return, ORYTIK_RETURN},
    {XKB_KEY_Pause, ORYTIK_PAUSE},
    {XKB_KEY_Escape, ORYTIK_ESCAPE},

    // ASCII printable range - not included here

    // Function keys after end of ASCII printable character range
    {XKB_KEY_Delete, ORYTIK_DELETE},

    // Multimedia keys
    {XKB_KEY_XF86Back, ORYTIK_BROWSER_BACK},
    {XKB_KEY_XF86Forward, ORYTIK_BROWSER_FORWARD},
    {XKB_KEY_XF86Refresh, ORYTIK_BROWSER_REFRESH},
    {XKB_KEY_XF86Stop, ORYTIK_BROWSER_STOP},
    {XKB_KEY_XF86Search, ORYTIK_BROWSER_SEARCH},
    // XKB_KEY_XF86Favorites could be ORYTIK_BROWSER_FAVORITES or ORYTIK_FAVORITES,
    // ORYTIK_FAVORITES was chosen here because it is more general
    {XKB_KEY_XF86HomePage, ORYTIK_BROWSER_HOME},
    {XKB_KEY_XF86AudioMute, ORYTIK_VOLUME_MUTE},
    {XKB_KEY_XF86AudioLowerVolume, ORYTIK_VOLUME_DOWN},
    {XKB_KEY_XF86AudioRaiseVolume, ORYTIK_VOLUME_UP},
    {XKB_KEY_XF86AudioNext, ORYTIK_MEDIA_NEXT_TRACK},
    {XKB_KEY_XF86AudioPrev, ORYTIK_MEDIA_PREV_TRACK},
    {XKB_KEY_XF86AudioStop, ORYTIK_MEDIA_STOP},
    {XKB_KEY_XF86AudioPause, ORYTIK_MEDIA_PLAY_PAUSE},
    {XKB_KEY_XF86Mail, ORYTIK_LAUNCH_MAIL},
    {XKB_KEY_XF86Select, ORYTIK_LAUNCH_MEDIA_SELECT},
    {XKB_KEY_XF86Launch0, ORYTIK_LAUNCH_APP1},
    {XKB_KEY_XF86Launch1, ORYTIK_LAUNCH_APP2},
    {XKB_KEY_XF86WWW, ORYTIK_LAUNCH_FILE_BROWSER},
    {XKB_KEY_XF86AudioMedia, ORYTIK_LAUNCH_MEDIA_CENTER},
    {XKB_KEY_XF86AudioRewind, ORYTIK_MEDIA_REWIND},
    {XKB_KEY_XF86AudioForward, ORYTIK_MEDIA_FASTFORWARD},

    // Numeric keypad
    {XKB_KEY_KP_0, ORYTIK_KP0},
    {XKB_KEY_KP_1, ORYTIK_KP1},
    {XKB_KEY_KP_2, ORYTIK_KP2},
    {XKB_KEY_KP_3, ORYTIK_KP3},
    {XKB_KEY_KP_4, ORYTIK_KP4},
    {XKB_KEY_KP_5, ORYTIK_KP5},
    {XKB_KEY_KP_6, ORYTIK_KP6},
    {XKB_KEY_KP_7, ORYTIK_KP7},
    {XKB_KEY_KP_8, ORYTIK_KP8},
    {XKB_KEY_KP_9, ORYTIK_KP9},
    {XKB_KEY_KP_Decimal, ORYTIK_KP_PERIOD},
    {XKB_KEY_KP_Divide, ORYTIK_KP_DIVIDE},
    {XKB_KEY_KP_Multiply, ORYTIK_KP_MULTIPLY},
    {XKB_KEY_KP_Subtract, ORYTIK_KP_MINUS},
    {XKB_KEY_KP_Add, ORYTIK_KP_PLUS},
    {XKB_KEY_KP_Enter, ORYTIK_KP_ENTER},
    {XKB_KEY_KP_Equal, ORYTIK_KP_EQUALS},

    // Arrows + Home/End pad
    {XKB_KEY_Up, ORYTIK_UP},
    {XKB_KEY_Down, ORYTIK_DOWN},
    {XKB_KEY_Right, ORYTIK_RIGHT},
    {XKB_KEY_Left, ORYTIK_LEFT},
    {XKB_KEY_Insert, ORYTIK_INSERT},
    {XKB_KEY_Home, ORYTIK_HOME},
    {XKB_KEY_End, ORYTIK_END},
    {XKB_KEY_Page_Up, ORYTIK_PAGEUP},
    {XKB_KEY_Page_Down, ORYTIK_PAGEDOWN},

    // Function keys
    {XKB_KEY_F1, ORYTIK_F1},
    {XKB_KEY_F2, ORYTIK_F2},
    {XKB_KEY_F3, ORYTIK_F3},
    {XKB_KEY_F4, ORYTIK_F4},
    {XKB_KEY_F5, ORYTIK_F5},
    {XKB_KEY_F6, ORYTIK_F6},
    {XKB_KEY_F7, ORYTIK_F7},
    {XKB_KEY_F8, ORYTIK_F8},
    {XKB_KEY_F9, ORYTIK_F9},
    {XKB_KEY_F10, ORYTIK_F10},
    {XKB_KEY_F11, ORYTIK_F11},
    {XKB_KEY_F12, ORYTIK_F12},
    {XKB_KEY_F13, ORYTIK_F13},
    {XKB_KEY_F14, ORYTIK_F14},
    {XKB_KEY_F15, ORYTIK_F15},

    // Key state modifier keys
    {XKB_KEY_Num_Lock, ORYTIK_NUMLOCK},
    {XKB_KEY_Caps_Lock, ORYTIK_CAPSLOCK},
    {XKB_KEY_Scroll_Lock, ORYTIK_SCROLLOCK},
    {XKB_KEY_Shift_R, ORYTIK_RSHIFT},
    {XKB_KEY_Shift_L, ORYTIK_LSHIFT},
    {XKB_KEY_Control_R, ORYTIK_RCTRL},
    {XKB_KEY_Control_L, ORYTIK_LCTRL},
    {XKB_KEY_Alt_R, ORYTIK_RALT},
    {XKB_KEY_Alt_L, ORYTIK_LALT},
    {XKB_KEY_Meta_R, ORYTIK_RMETA},
    {XKB_KEY_Meta_L, ORYTIK_LMETA},
    {XKB_KEY_Super_R, ORYTIK_RSUPER},
    {XKB_KEY_Super_L, ORYTIK_LSUPER},
    // XKB does not have ORYTIK_MODE/"Alt Gr" - probably equal to XKB_KEY_Alt_R
    {XKB_KEY_Multi_key, ORYTIK_COMPOSE},

    // Miscellaneous function keys
    {XKB_KEY_Help, ORYTIK_HELP},
    {XKB_KEY_Print, ORYTIK_PRINT},
    // Unmapped: ORYTIK_SYSREQ
    {XKB_KEY_Break, ORYTIK_BREAK},
    {XKB_KEY_Menu, ORYTIK_MENU},
    {XKB_KEY_XF86PowerOff, ORYTIK_POWER},
    {XKB_KEY_EcuSign, ORYTIK_EURO},
    {XKB_KEY_Undo, ORYTIK_UNDO},
    {XKB_KEY_XF86Sleep, ORYTIK_SLEEP},
    // Unmapped: ORYTIK_GUIDE, ORYTIK_SETTINGS, ORYTIK_INFO
    {XKB_KEY_XF86Red, ORYTIK_RED},
    {XKB_KEY_XF86Green, ORYTIK_GREEN},
    {XKB_KEY_XF86Yellow, ORYTIK_YELLOW},
    {XKB_KEY_XF86Blue, ORYTIK_BLUE},
    // Unmapped: ORYTIK_ZOOM, ORYTIK_TEXT
    {XKB_KEY_XF86Favorites, ORYTIK_FAVORITES},
    {XKB_KEY_XF86HomePage, ORYTIK_HOMEPAGE},
    // Unmapped: ORYTIK_CONFIG, ORYTIK_EPG

    // Media keys
    {XKB_KEY_XF86Eject, ORYTIK_EJECT},
    // ORYTIK_STOP clashes with ORYTIK_MEDIA_STOP
    {XKB_KEY_XF86AudioRecord, ORYTIK_RECORD},
    // ORYTIK_REWIND clashes with ORYTIK_MEDIA_REWIND
    {XKB_KEY_XF86Phone, ORYTIK_PHONE},
    {XKB_KEY_XF86AudioPlay, ORYTIK_PLAY},
    {XKB_KEY_XF86AudioRandomPlay, ORYTIK_SHUFFLE}
    // ORYTIK_FASTFORWARD clashes with ORYTIK_MEDIA_FASTFORWARD

#if defined(TARGET_WEBOS)
    // WebOS remote
    ,
    {XKB_KEY_WEBOS_BLUE, ORYTIK_BLUE},
    {XKB_KEY_WEBOS_GREEN, ORYTIK_GREEN},
    {XKB_KEY_WEBOS_YELLOW, ORYTIK_YELLOW},
    {XKB_KEY_WEBOS_RED, ORYTIK_RED},
    {XKB_KEY_WEBOS_BACK, ORYTIK_BROWSER_BACK},
    {XKB_KEY_WEBOS_MEDIA_PLAY, ORYTIK_PLAY},
    {XKB_KEY_WEBOS_MEDIA_PAUSE, ORYTIK_PAUSE},
    {XKB_KEY_WEBOS_MEDIA_STOP, ORYTIK_STOP},
    {XKB_KEY_WEBOS_MEDIA_RECORD, ORYTIK_RECORD},
    {XKB_KEY_WEBOS_MEDIA_PREVIOUS, ORYTIK_MEDIA_PREV_TRACK},
    {XKB_KEY_WEBOS_MEDIA_NEXT, ORYTIK_MEDIA_NEXT_TRACK},
    {XKB_KEY_WEBOS_CHANNEL_DOWN, ORYTIK_PAGEDOWN},
    {XKB_KEY_WEBOS_CHANNEL_UP, ORYTIK_PAGEUP},
    {XKB_KEY_WEBOS_INFO, ORYTIK_INFO},
    {XKB_KEY_WEBOS_CURSOR_HIDE, ORYTIK_UNKNOWN},
    {XKB_KEY_WEBOS_CURSOR_SHOW, ORYTIK_UNKNOWN},
    {XKB_KEY_WEBOS_INVALID, ORYTIK_UNKNOWN},
#endif
};

static const std::unordered_map<xkb_keycode_t, ORYTIKey> XkbDeadKeyORYTIMapping = {
    {XKB_KEY_dead_grave, ORYTIK_GRAVE},
    {XKB_KEY_dead_tilde, ORYTIK_TILDE},
    {XKB_KEY_dead_acute, ORYTIK_ACUTE},
    {XKB_KEY_dead_circumflex, ORYTIK_CIRCUMFLEX},
    {XKB_KEY_dead_perispomeni, ORYTIK_PERISPOMENI},
    {XKB_KEY_dead_macron, ORYTIK_MACRON},
    {XKB_KEY_dead_breve, ORYTIK_BREVE},
    {XKB_KEY_dead_abovedot, ORYTIK_ABOVEDOT},
    {XKB_KEY_dead_diaeresis, ORYTIK_DIAERESIS},
    {XKB_KEY_dead_abovering, ORYTIK_ABOVERING},
    {XKB_KEY_dead_doubleacute, ORYTIK_DOUBLEACUTE},
    {XKB_KEY_dead_caron, ORYTIK_CARON},
    {XKB_KEY_dead_cedilla, ORYTIK_CEDILLA},
    {XKB_KEY_dead_ogonek, ORYTIK_OGONEK},
    {XKB_KEY_dead_iota, ORYTIK_IOTA},
    {XKB_KEY_dead_voiced_sound, ORYTIK_VOICESOUND},
    {XKB_KEY_dead_semivoiced_sound, ORYTIK_SEMIVOICESOUND},
    {XKB_KEY_dead_belowdot, ORYTIK_BELOWDOT},
    {XKB_KEY_dead_hook, ORYTIK_HOOK},
    {XKB_KEY_dead_horn, ORYTIK_HORN},
    {XKB_KEY_dead_stroke, ORYTIK_STROKE},
    {XKB_KEY_dead_abovecomma, ORYTIK_ABOVECOMMA},
    {XKB_KEY_dead_psili, ORYTIK_ABOVECOMMA},
    {XKB_KEY_dead_abovereversedcomma, ORYTIK_ABOVEREVERSEDCOMMA},
    {XKB_KEY_dead_dasia, ORYTIK_OGONEK},
    {XKB_KEY_dead_doublegrave, ORYTIK_DOUBLEGRAVE},
    {XKB_KEY_dead_belowring, ORYTIK_BELOWRING},
    {XKB_KEY_dead_belowmacron, ORYTIK_BELOWMACRON},
    {XKB_KEY_dead_belowcircumflex, ORYTIK_BELOWCIRCUMFLEX},
    {XKB_KEY_dead_belowtilde, ORYTIK_BELOWTILDE},
    {XKB_KEY_dead_belowbreve, ORYTIK_BELOWBREVE},
    {XKB_KEY_dead_belowdiaeresis, ORYTIK_BELOWDIAERESIS},
    {XKB_KEY_dead_invertedbreve, ORYTIK_INVERTEDBREVE},
    {XKB_KEY_dead_belowcomma, ORYTIK_BELOWCOMMA},
    {XKB_KEY_dead_a, ORYTIK_DEAD_A},
    {XKB_KEY_dead_A, ORYTIK_DEAD_A},
    {XKB_KEY_dead_e, ORYTIK_DEAD_E},
    {XKB_KEY_dead_E, ORYTIK_DEAD_E},
    {XKB_KEY_dead_i, ORYTIK_DEAD_I},
    {XKB_KEY_dead_I, ORYTIK_DEAD_I},
    {XKB_KEY_dead_o, ORYTIK_DEAD_O},
    {XKB_KEY_dead_O, ORYTIK_DEAD_O},
    {XKB_KEY_dead_u, ORYTIK_DEAD_U},
    {XKB_KEY_dead_U, ORYTIK_DEAD_U},
    {XKB_KEY_dead_small_schwa, ORYTIK_SCHWA},
    {XKB_KEY_dead_capital_schwa, ORYTIK_SCHWA},
};

std::optional<ORYTIKey> TranslateDeadKey(uint32_t keySym)
{
  auto mapping = XkbDeadKeyORYTIMapping.find(keySym);
  return mapping != XkbDeadKeyORYTIMapping.end() ? std::optional<ORYTIKey>(mapping->second)
                                                : std::nullopt;
}
}

CXkbcommonContext::CXkbcommonContext(xkb_context_flags flags)
: m_context{xkb_context_new(flags), XkbContextDeleter()}
{
  if (!m_context)
  {
    throw std::runtime_error("Failed to create xkb context");
  }

  // install logger
  xkb_context_set_log_level(m_context.get(), XKB_LOG_LEVEL_DEBUG);
  xkb_context_set_log_fn(m_context.get(), &xkbLogger);
}

void CXkbcommonContext::XkbContextDeleter::operator()(xkb_context* ctx) const
{
  xkb_context_unref(ctx);
}

std::unique_ptr<CXkbcommonKeymap> CXkbcommonContext::LocalizedKeymapFromString(
    const std::string& keymap, const std::string& locale)
{

  std::unique_ptr<xkb_keymap, CXkbcommonKeymap::XkbKeymapDeleter> xkbKeymap{xkb_keymap_new_from_string(m_context.get(), keymap.c_str(), XKB_KEYMAP_FORMAT_TEXT_V1, XKB_KEYMAP_COMPILE_NO_FLAGS), CXkbcommonKeymap::XkbKeymapDeleter()};

  if (!xkbKeymap)
  {
    throw std::runtime_error("Failed to compile keymap");
  }

  std::unique_ptr<xkb_compose_table, CXkbcommonKeymap::XkbComposeTableDeleter> xkbComposeTable{
      xkb_compose_table_new_from_locale(m_context.get(), locale.c_str(),
                                        XKB_COMPOSE_COMPILE_NO_FLAGS),
      CXkbcommonKeymap::XkbComposeTableDeleter()};

  if (!xkbComposeTable)
  {
    CLog::LogF(LOGWARNING,
               "Failed to compile localized compose table, composed key support will be disabled");
  }
  return std::make_unique<CXkbcommonKeymap>(std::move(xkbKeymap), std::move(xkbComposeTable));
}

std::unique_ptr<xkb_state, CXkbcommonKeymap::XkbStateDeleter> CXkbcommonKeymap::
    CreateXkbStateFromKeymap(xkb_keymap* keymap)
{
  std::unique_ptr<xkb_state, XkbStateDeleter> state{xkb_state_new(keymap), XkbStateDeleter()};

  if (!state)
  {
    throw std::runtime_error("Failed to create keyboard state");
  }

  return state;
}

std::unique_ptr<xkb_compose_state, CXkbcommonKeymap::XkbComposeStateDeleter> CXkbcommonKeymap::
    CreateXkbComposedStateStateFromTable(xkb_compose_table* composeTable)
{
  std::unique_ptr<xkb_compose_state, XkbComposeStateDeleter> state{
      xkb_compose_state_new(composeTable, XKB_COMPOSE_STATE_NO_FLAGS), XkbComposeStateDeleter()};

  if (!state)
  {
    throw std::runtime_error("Failed to create keyboard composer");
  }

  return state;
}

CXkbcommonKeymap::CXkbcommonKeymap(std::unique_ptr<xkb_keymap, XkbKeymapDeleter> keymap,
                                   std::unique_ptr<xkb_compose_table, XkbComposeTableDeleter> table)
  : m_keymap{std::move(keymap)}, m_state{CreateXkbStateFromKeymap(m_keymap.get())}
{
  if (table)
  {
    m_composeState = CreateXkbComposedStateStateFromTable(table.get());
  }

  // Lookup modifier indices and create new map - this is more efficient
  // than looking the modifiers up by name each time
  for (auto const& nameMapping : ModifierNameORYTIMappings)
  {
    xkb_mod_index_t index = xkb_keymap_mod_get_index(m_keymap.get(), nameMapping.name);
    if (index != XKB_MOD_INVALID)
    {
      m_modifierMappings.emplace_back(index, nameMapping.oryti);
    }
  }
}

void CXkbcommonKeymap::XkbStateDeleter::operator()(xkb_state* state) const
{
  xkb_state_unref(state);
}

void CXkbcommonKeymap::XkbComposeStateDeleter::operator()(xkb_compose_state* state) const
{
  xkb_compose_state_unref(state);
}

void CXkbcommonKeymap::XkbKeymapDeleter::operator()(xkb_keymap* keymap) const
{
  xkb_keymap_unref(keymap);
}

void CXkbcommonKeymap::XkbComposeTableDeleter::operator()(xkb_compose_table* table) const
{
  xkb_compose_table_unref(table);
}

xkb_keysym_t CXkbcommonKeymap::KeysymForKeycode(xkb_keycode_t code) const
{
  return xkb_state_key_get_one_sym(m_state.get(), code);
}

xkb_mod_mask_t CXkbcommonKeymap::CurrentModifiers() const
{
  return xkb_state_serialize_mods(m_state.get(), XKB_STATE_MODS_EFFECTIVE);
}

void CXkbcommonKeymap::UpdateMask(xkb_mod_mask_t depressed, xkb_mod_mask_t latched, xkb_mod_mask_t locked, xkb_mod_mask_t group)
{
  xkb_state_update_mask(m_state.get(), depressed, latched, locked, 0, 0, group);
}

ORYTIMod CXkbcommonKeymap::ActiveORYTIModifiers() const
{
  xkb_mod_mask_t mask(CurrentModifiers());
  ORYTIMod orytiModifiers = ORYTIKMOD_NONE;

  for (auto const& mapping : m_modifierMappings)
  {
    if (mask & (1 << mapping.xkb))
    {
      orytiModifiers = static_cast<ORYTIMod> (orytiModifiers | mapping.oryti);
    }
  }

  return orytiModifiers;
}

ORYTIKey CXkbcommonKeymap::ORYTIKeyForKeysym(xkb_keysym_t sym)
{
  if (sym >= 'A' && sym <= 'Z')
  {
    // Uppercase ASCII characters must be lowercased as ORYTIKey is modifier-invariant
    return static_cast<ORYTIKey> (sym + 'a' - 'A');
  }
  else if (sym >= 0x20 /* ASCII space */ && sym <= 0x7E /* ASCII tilde */)
  {
    // Rest of ASCII printable character range is code-compatible
    return static_cast<ORYTIKey> (sym);
  }

  // Try mapping
  auto mapping = XkbKeycodeORYTIMappings.find(sym);
  if (mapping != XkbKeycodeORYTIMappings.end())
  {
    return mapping->second;
  }
  else
  {
    return ORYTIK_UNKNOWN;
  }
}

ORYTIKey CXkbcommonKeymap::ORYTIKeyForKeycode(xkb_keycode_t code) const
{
  return ORYTIKeyForKeysym(KeysymForKeycode(code));
}

bool CXkbcommonKeymap::SupportsKeyComposition() const
{
  return m_composeState != nullptr;
}

KeyComposerStatus CXkbcommonKeymap::KeyComposerFeed(xkb_keycode_t code)
{
  KeyComposerStatus composerStatus;
  const uint32_t keysym = xkb_state_key_get_one_sym(m_state.get(), code);
  // store the pressed deadkey unicode value
  const std::optional<ORYTIKey> orytiKey = TranslateDeadKey(keysym);
  if (orytiKey)
  {
    composerStatus.keysym = orytiKey.value();
  }
  xkb_compose_state_feed(m_composeState.get(), keysym);
  const xkb_compose_status composeStatus = xkb_compose_state_get_status(m_composeState.get());
  // started composing a key
  if (composeStatus == XKB_COMPOSE_COMPOSING)
  {
    composerStatus.state = KeyComposerState::COMPOSING;
  }
  // managed to compose a key from the buffer/key sequence
  else if (composeStatus == XKB_COMPOSE_COMPOSED)
  {
    composerStatus.state = KeyComposerState::FINISHED;
  }
  // cancelled key composition, composer state should be reset
  else if (composeStatus == XKB_COMPOSE_CANCELLED)
  {
    composerStatus.state = KeyComposerState::CANCELLED;
  }
  return composerStatus;
}

void CXkbcommonKeymap::KeyComposerFlush()
{
  xkb_compose_state_reset(m_composeState.get());
}

std::uint32_t CXkbcommonKeymap::UnicodeCodepointForKeycode(xkb_keycode_t code) const
{
  uint32_t unicode;

  if (SupportsKeyComposition())
  {
    const xkb_compose_status composerStatus = xkb_compose_state_get_status(m_composeState.get());
    if (composerStatus == XKB_COMPOSE_COMPOSED)
    {
      const uint32_t keysym = xkb_compose_state_get_one_sym(m_composeState.get());
      unicode = xkb_keysym_to_utf32(keysym);
    }
    else
    {
      unicode = xkb_state_key_get_utf32(m_state.get(), code);
    }
  }
  else
  {
    unicode = xkb_state_key_get_utf32(m_state.get(), code);
  }

  // check if it is a dead key and try to translate
  if (unicode == ORYTIK_UNKNOWN)
  {
    const uint32_t keysym = xkb_state_key_get_one_sym(m_state.get(), code);
    const std::optional<ORYTIKey> orytiKey = TranslateDeadKey(keysym);
    if (orytiKey)
    {
      unicode = orytiKey.value();
    }
  }

  return unicode;
}

bool CXkbcommonKeymap::ShouldKeycodeRepeat(xkb_keycode_t code) const
{
  return xkb_keymap_key_repeats(m_keymap.get(), code);
}
