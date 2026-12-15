/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "SpecialProtocolFile.h"

#include "URL.h"
#include "filesystem/SpecialProtocol.h"

using namespace XFILE;

CSpecialProtocolFile::CSpecialProtocolFile(void)
  : COverrideFile(true)
{ }

CSpecialProtocolFile::~CSpecialProtocolFile(void) = default;

std::string CSpecialProtocolFile::TranslatePath(const CURL& url)
{
  return CSpecialProtocol::TranslatePath(url);
}
