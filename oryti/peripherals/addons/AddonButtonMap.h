/*
 *  Copyright (C) 2014-2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "PeripheralAddon.h" // for FeatureMap
#include "input/joysticks/DriverPrimitive.h"
#include "input/joysticks/JoystickTypes.h"
#include "input/joysticks/interfaces/IButtonMap.h"
#include "peripherals/PeripheralTypes.h"
#include "threads/CriticalSection.h"

namespace PERIPHERALS
{
class CPeripheral;
class CPeripherals;

/*!
 * \ingroup peripherals
 */
class CAddonButtonMap : public ORYTI::JOYSTICK::IButtonMap
{
public:
  CAddonButtonMap(CPeripheral* device,
                  const std::weak_ptr<CPeripheralAddon>& addon,
                  const std::string& strControllerId,
                  CPeripherals& manager);

  ~CAddonButtonMap(void) override;

  // Implementation of IButtonMap
  std::string ControllerID(void) const override { return m_strControllerId; }

  std::string Location(void) const override;

  bool Load(void) override;

  void Reset(void) override;

  bool IsEmpty(void) const override;

  std::string GetAppearance() const override;

  bool SetAppearance(const std::string& controllerId) const override;

  bool GetFeature(const ORYTI::JOYSTICK::CDriverPrimitive& primitive,
                  ORYTI::JOYSTICK::FeatureName& feature) override;

  ORYTI::JOYSTICK::FEATURE_TYPE GetFeatureType(const ORYTI::JOYSTICK::FeatureName& feature) override;

  bool GetScalar(const ORYTI::JOYSTICK::FeatureName& feature,
                 ORYTI::JOYSTICK::CDriverPrimitive& primitive) override;

  void AddScalar(const ORYTI::JOYSTICK::FeatureName& feature,
                 const ORYTI::JOYSTICK::CDriverPrimitive& primitive) override;

  bool GetAnalogStick(const ORYTI::JOYSTICK::FeatureName& feature,
                      ORYTI::JOYSTICK::ANALOG_STICK_DIRECTION direction,
                      ORYTI::JOYSTICK::CDriverPrimitive& primitive) override;

  void AddAnalogStick(const ORYTI::JOYSTICK::FeatureName& feature,
                      ORYTI::JOYSTICK::ANALOG_STICK_DIRECTION direction,
                      const ORYTI::JOYSTICK::CDriverPrimitive& primitive) override;

  bool GetRelativePointer(const ORYTI::JOYSTICK::FeatureName& feature,
                          ORYTI::JOYSTICK::RELATIVE_POINTER_DIRECTION direction,
                          ORYTI::JOYSTICK::CDriverPrimitive& primitive) override;

  void AddRelativePointer(const ORYTI::JOYSTICK::FeatureName& feature,
                          ORYTI::JOYSTICK::RELATIVE_POINTER_DIRECTION direction,
                          const ORYTI::JOYSTICK::CDriverPrimitive& primitive) override;

  bool GetAccelerometer(const ORYTI::JOYSTICK::FeatureName& feature,
                        ORYTI::JOYSTICK::CDriverPrimitive& positiveX,
                        ORYTI::JOYSTICK::CDriverPrimitive& positiveY,
                        ORYTI::JOYSTICK::CDriverPrimitive& positiveZ) override;

  void AddAccelerometer(const ORYTI::JOYSTICK::FeatureName& feature,
                        const ORYTI::JOYSTICK::CDriverPrimitive& positiveX,
                        const ORYTI::JOYSTICK::CDriverPrimitive& positiveY,
                        const ORYTI::JOYSTICK::CDriverPrimitive& positiveZ) override;

  bool GetWheel(const ORYTI::JOYSTICK::FeatureName& feature,
                ORYTI::JOYSTICK::WHEEL_DIRECTION direction,
                ORYTI::JOYSTICK::CDriverPrimitive& primitive) override;

  void AddWheel(const ORYTI::JOYSTICK::FeatureName& feature,
                ORYTI::JOYSTICK::WHEEL_DIRECTION direction,
                const ORYTI::JOYSTICK::CDriverPrimitive& primitive) override;

  bool GetThrottle(const ORYTI::JOYSTICK::FeatureName& feature,
                   ORYTI::JOYSTICK::THROTTLE_DIRECTION direction,
                   ORYTI::JOYSTICK::CDriverPrimitive& primitive) override;

  void AddThrottle(const ORYTI::JOYSTICK::FeatureName& feature,
                   ORYTI::JOYSTICK::THROTTLE_DIRECTION direction,
                   const ORYTI::JOYSTICK::CDriverPrimitive& primitive) override;

  bool GetKey(const ORYTI::JOYSTICK::FeatureName& feature,
              ORYTI::JOYSTICK::CDriverPrimitive& primitive) override;

  void AddKey(const ORYTI::JOYSTICK::FeatureName& feature,
              const ORYTI::JOYSTICK::CDriverPrimitive& primitive) override;

  void SetIgnoredPrimitives(
      const std::vector<ORYTI::JOYSTICK::CDriverPrimitive>& primitives) override;

  bool IsIgnored(const ORYTI::JOYSTICK::CDriverPrimitive& primitive) override;

  bool GetAxisProperties(unsigned int axisIndex, int& center, unsigned int& range) override;

  void SaveButtonMap() override;

  void RevertButtonMap() override;

private:
  typedef std::map<ORYTI::JOYSTICK::CDriverPrimitive, ORYTI::JOYSTICK::FeatureName> DriverMap;
  typedef std::vector<ORYTI::JOYSTICK::CDriverPrimitive> JoystickPrimitiveVector;

  // Utility functions
  static DriverMap CreateLookupTable(const FeatureMap& features);

  static JOYSTICK_FEATURE_PRIMITIVE GetAnalogStickIndex(ORYTI::JOYSTICK::ANALOG_STICK_DIRECTION dir);
  static JOYSTICK_FEATURE_PRIMITIVE GetRelativePointerIndex(
      ORYTI::JOYSTICK::RELATIVE_POINTER_DIRECTION dir);
  static JOYSTICK_FEATURE_PRIMITIVE GetPrimitiveIndex(ORYTI::JOYSTICK::WHEEL_DIRECTION dir);
  static JOYSTICK_FEATURE_PRIMITIVE GetPrimitiveIndex(ORYTI::JOYSTICK::THROTTLE_DIRECTION dir);

  // Construction parameters
  CPeripheral* const m_device;
  const std::weak_ptr<CPeripheralAddon> m_addon;
  const std::string m_strControllerId;
  CPeripherals& m_manager;

  // Button map state
  std::string m_controllerAppearance;
  FeatureMap m_features;
  DriverMap m_driverMap;
  JoystickPrimitiveVector m_ignoredPrimitives;

  // Synchronization parameters
  mutable CCriticalSection m_mutex;
};
} // namespace PERIPHERALS
