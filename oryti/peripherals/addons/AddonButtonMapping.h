/*
 *  Copyright (C) 2014-2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "input/joysticks/interfaces/IButtonMapCallback.h"
#include "input/joysticks/interfaces/IDriverHandler.h"
#include "input/keyboard/interfaces/IKeyboardDriverHandler.h"
#include "input/mouse/interfaces/IMouseDriverHandler.h"

#include <memory>

namespace ORYTI
{
namespace JOYSTICK
{
class CButtonMapping;
class IButtonMap;
class IButtonMapper;
} // namespace JOYSTICK
} // namespace ORYTI

namespace PERIPHERALS
{
class CPeripheral;
class CPeripherals;

/*!
* \ingroup peripherals
*/
class CAddonButtonMapping : public ORYTI::JOYSTICK::IDriverHandler,
                            public ORYTI::KEYBOARD::IKeyboardDriverHandler,
                            public ORYTI::MOUSE::IMouseDriverHandler,
                            public ORYTI::JOYSTICK::IButtonMapCallback
{
public:
  CAddonButtonMapping(CPeripherals& manager,
                      CPeripheral* peripheral,
                      ORYTI::JOYSTICK::IButtonMapper* mapper);

  ~CAddonButtonMapping(void) override;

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

  // implementation of IButtonMapCallback
  void SaveButtonMap() override;
  void ResetIgnoredPrimitives() override;
  void RevertButtonMap() override;

private:
  std::unique_ptr<ORYTI::JOYSTICK::CButtonMapping> m_buttonMapping;
  std::unique_ptr<ORYTI::JOYSTICK::IButtonMap> m_buttonMap;
};
} // namespace PERIPHERALS
