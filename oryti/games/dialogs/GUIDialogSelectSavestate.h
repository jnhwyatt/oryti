/*
 *  Copyright (C) 2020-2021 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <string>

namespace ORYTI
{
namespace GAME
{
class CDialogGameSaves;

/*!
 * \ingroup games
 */
class CGUIDialogSelectSavestate
{
public:
  static bool ShowAndGetSavestate(const std::string& gamePath, std::string& savestatePath);

private:
  static CDialogGameSaves* GetDialog();
};
} // namespace GAME
} // namespace ORYTI
