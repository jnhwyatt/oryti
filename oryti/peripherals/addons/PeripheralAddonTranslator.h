/*
 *  Copyright (C) 2015-2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "addons/oryti-dev-kit/include/oryti/addon-instance/Peripheral.h"
#include "input/joysticks/DriverPrimitive.h"
#include "input/joysticks/JoystickTypes.h"
#include "input/mouse/MouseTypes.h"
#include "peripherals/PeripheralTypes.h"

#include <vector>

namespace PERIPHERALS
{
/*!
 * \ingroup peripherals
 */
class CPeripheralAddonTranslator
{
public:
  static const char* TranslateError(PERIPHERAL_ERROR error);

  static PeripheralType TranslateType(PERIPHERAL_TYPE type);
  static PERIPHERAL_TYPE TranslateType(PeripheralType type);

  static ORYTI::JOYSTICK::CDriverPrimitive TranslatePrimitive(
      const oryti::addon::DriverPrimitive& primitive);
  static oryti::addon::DriverPrimitive TranslatePrimitive(
      const ORYTI::JOYSTICK::CDriverPrimitive& primitive);

  static std::vector<ORYTI::JOYSTICK::CDriverPrimitive> TranslatePrimitives(
      const std::vector<oryti::addon::DriverPrimitive>& primitives);
  static std::vector<oryti::addon::DriverPrimitive> TranslatePrimitives(
      const std::vector<ORYTI::JOYSTICK::CDriverPrimitive>& primitives);

  static ORYTI::JOYSTICK::HAT_DIRECTION TranslateHatDirection(JOYSTICK_DRIVER_HAT_DIRECTION dir);
  static JOYSTICK_DRIVER_HAT_DIRECTION TranslateHatDirection(ORYTI::JOYSTICK::HAT_DIRECTION dir);

  static ORYTI::JOYSTICK::HAT_STATE TranslateHatState(JOYSTICK_STATE_HAT state);

  static ORYTI::JOYSTICK::SEMIAXIS_DIRECTION TranslateSemiAxisDirection(
      JOYSTICK_DRIVER_SEMIAXIS_DIRECTION dir);
  static JOYSTICK_DRIVER_SEMIAXIS_DIRECTION TranslateSemiAxisDirection(
      ORYTI::JOYSTICK::SEMIAXIS_DIRECTION dir);

  static ORYTI::MOUSE::BUTTON_ID TranslateMouseButton(JOYSTICK_DRIVER_MOUSE_INDEX button);
  static JOYSTICK_DRIVER_MOUSE_INDEX TranslateMouseButton(ORYTI::MOUSE::BUTTON_ID button);

  static ORYTI::JOYSTICK::RELATIVE_POINTER_DIRECTION TranslateRelPointerDirection(
      JOYSTICK_DRIVER_RELPOINTER_DIRECTION dir);
  static JOYSTICK_DRIVER_RELPOINTER_DIRECTION TranslateRelPointerDirection(
      ORYTI::JOYSTICK::RELATIVE_POINTER_DIRECTION dir);

  static ORYTI::JOYSTICK::FEATURE_TYPE TranslateFeatureType(JOYSTICK_FEATURE_TYPE type);
  static JOYSTICK_FEATURE_TYPE TranslateFeatureType(ORYTI::JOYSTICK::FEATURE_TYPE type);

  static oryti::addon::DriverPrimitive Opposite(const oryti::addon::DriverPrimitive& semiaxis);
};
} // namespace PERIPHERALS
