/*
 *  Copyright (C) 2014-2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "input/joysticks/interfaces/IDriverHandler.h"
#include "input/joysticks/interfaces/IInputReceiver.h"
#include "input/keyboard/interfaces/IKeyboardDriverHandler.h"
#include "input/mouse/interfaces/IMouseDriverHandler.h"

#include <memory>

namespace ORYTI
{
namespace JOYSTICK
{
class IButtonMap;
class IDriverReceiver;
class IInputHandler;
} // namespace JOYSTICK

namespace KEYBOARD
{
class IKeyboardInputHandler;
}

namespace MOUSE
{
class IMouseInputHandler;
}
} // namespace ORYTI

namespace PERIPHERALS
{
class CPeripheral;
class CPeripherals;
class CPeripheralAddon;

/*!
* \ingroup peripherals
*/
class CAddonInputHandling : public ORYTI::JOYSTICK::IDriverHandler,
                            public ORYTI::JOYSTICK::IInputReceiver,
                            public ORYTI::KEYBOARD::IKeyboardDriverHandler,
                            public ORYTI::MOUSE::IMouseDriverHandler
{
public:
  CAddonInputHandling(CPeripherals& manager,
                      CPeripheral* peripheral,
                      std::shared_ptr<CPeripheralAddon> addon,
                      ORYTI::JOYSTICK::IInputHandler* handler,
                      ORYTI::JOYSTICK::IDriverReceiver* receiver);

  CAddonInputHandling(CPeripherals& manager,
                      CPeripheral* peripheral,
                      std::shared_ptr<CPeripheralAddon> addon,
                      ORYTI::KEYBOARD::IKeyboardInputHandler* handler);

  CAddonInputHandling(CPeripherals& manager,
                      CPeripheral* peripheral,
                      std::shared_ptr<CPeripheralAddon> addon,
                      ORYTI::MOUSE::IMouseInputHandler* handler);

  ~CAddonInputHandling(void) override;

  bool Load();

  // implementation of IDriverHandler
  bool OnButtonMotion(unsigned int buttonIndex, bool bPressed) override;
  bool OnHatMotion(unsigned int hatIndex, ORYTI::JOYSTICK::HAT_STATE state) override;
  bool OnAxisMotion(unsigned int axisIndex,
                    float position,
                    int center,
                    unsigned int range) override;
  void OnInputFrame(void) override;

  // implementation of IKeyboardDriverHandler
  bool OnKeyPress(const CKey& key) override;
  void OnKeyRelease(const CKey& key) override;

  // implementation of IMouseDriverHandler
  bool OnPosition(int x, int y) override;
  bool OnButtonPress(ORYTI::MOUSE::BUTTON_ID button) override;
  void OnButtonRelease(ORYTI::MOUSE::BUTTON_ID button) override;

  // implementation of IInputReceiver
  bool SetRumbleState(const ORYTI::JOYSTICK::FeatureName& feature, float magnitude) override;

private:
  // Construction parameters
  CPeripherals& m_manager;
  CPeripheral* const m_peripheral;
  const std::shared_ptr<CPeripheralAddon> m_addon;
  ORYTI::JOYSTICK::IInputHandler* const m_joystickInputHandler{nullptr};
  ORYTI::JOYSTICK::IDriverReceiver* const m_joystickDriverReceiver{nullptr};
  ORYTI::KEYBOARD::IKeyboardInputHandler* m_keyboardInputHandler{nullptr};
  ORYTI::MOUSE::IMouseInputHandler* const m_mouseInputHandler{nullptr};

  // Input parameters
  std::unique_ptr<ORYTI::JOYSTICK::IDriverHandler> m_joystickDriverHandler;
  std::unique_ptr<ORYTI::JOYSTICK::IInputReceiver> m_joystickInputReceiver;
  std::unique_ptr<ORYTI::KEYBOARD::IKeyboardDriverHandler> m_keyboardDriverHandler;
  std::unique_ptr<ORYTI::MOUSE::IMouseDriverHandler> m_mouseDriverHandler;
  std::unique_ptr<ORYTI::JOYSTICK::IButtonMap> m_buttonMap;
};
} // namespace PERIPHERALS
