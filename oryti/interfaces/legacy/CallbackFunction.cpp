/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "CallbackFunction.h"

namespace ORYTIAddon
{
  Callback::~Callback() { ORYTI_TRACE; deallocating(); }
}
