/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "addons/oryti-dev-kit/include/oryti/c-api/gui/input/action_ids.h"

namespace ADDON
{

/*!
 * \brief Translates data types from GUI API to the corresponding format in Oryti.
 *
 * This class is stateless.
 */
class CAddonGUITranslator
{
  CAddonGUITranslator() = delete;

public:
  /*!
   * \brief Translate Oryti's action id's to addon
   * \param orytiId Oryti's action identifier
   * \return Addon action identifier
   */
  static ADDON_ACTION TranslateActionIdToAddon(int orytiId);

  /*!
   * \brief Translate addon's action id's to Oryti
   * \param addonId Addon's action identifier
   * \return Oryti action identifier
   */
  static int TranslateActionIdToOryti(ADDON_ACTION addonId);
};

} /* namespace ADDON */
