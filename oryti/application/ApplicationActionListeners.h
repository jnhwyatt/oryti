/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "application/IApplicationComponent.h"

#include <vector>

class CAction;
class CApplication;
class CCriticalSection;

namespace ORYTI
{
namespace ACTION
{
class IActionListener;
} // namespace ACTION
} // namespace ORYTI

/*!
 * \brief Class handling application support for action listeners.
 */
class CApplicationActionListeners : public IApplicationComponent
{
  friend class CApplication;

public:
  CApplicationActionListeners(CCriticalSection& sect);

  /*!
   \brief Register an action listener.
   \param listener The listener to register
   */
  void RegisterActionListener(ORYTI::ACTION::IActionListener* listener);
  /*!
   \brief Unregister an action listener.
   \param listener The listener to unregister
   */
  void UnregisterActionListener(ORYTI::ACTION::IActionListener* listener);

protected:
  /*!
   \brief Delegates the action to all registered action handlers.
   \param action The action
   \return true, if the action was taken by one of the action listener.
   */
  bool NotifyActionListeners(const CAction& action) const;

  std::vector<ORYTI::ACTION::IActionListener*> m_actionListeners;

  CCriticalSection& m_critSection;
};
