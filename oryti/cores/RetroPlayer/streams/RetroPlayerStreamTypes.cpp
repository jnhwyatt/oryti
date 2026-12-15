/*
 *  Copyright (C) 2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "RetroPlayerStreamTypes.h"

#include "IRetroPlayerStream.h"

using namespace ORYTI;
using namespace RETRO;

void DeleteStream::operator()(IRetroPlayerStream* stream)
{
  delete stream;
}
