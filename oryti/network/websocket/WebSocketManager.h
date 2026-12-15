/*
 *  Copyright (C) 2011-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <string>

class CWebSocket;

class CWebSocketManager
{
public:
  static CWebSocket* Handle(const char* data, unsigned int length, std::string &response);
};
