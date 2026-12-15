/*
 *  Copyright (C) 2017-2024 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <string>

namespace ORYTI
{
namespace HARDWARE
{
/*!
 * \ingroup hardware
 * \brief Handles events for hardware such as reset buttons on a game console
 */
class IHardwareInput
{
public:
  virtual ~IHardwareInput() = default;

  /*!
   * \brief A hardware reset button has been pressed
   */
  virtual void OnResetButton() = 0;
};
} // namespace HARDWARE
} // namespace ORYTI
