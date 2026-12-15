/*
 *  Copyright (C) 2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <memory>

namespace spdlog
{
class logger;
}

using Logger = std::shared_ptr<spdlog::logger>;
