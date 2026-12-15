/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "utils/MemUtils.h"

#include "platform/android/activity/ORYTIApp.h"

#include <stdlib.h>

namespace ORYTI
{
namespace MEMORY
{

void* AlignedMalloc(size_t s, size_t alignTo)
{
  void* p;
  posix_memalign(&p, alignTo, s);

  return p;
}

void AlignedFree(void* p)
{
  free(p);
}

void GetMemoryStatus(MemoryStatus* buffer)
{
  if (!buffer)
    return;

  long availMem = 0;
  long totalMem = 0;

  if (CORYTIApp::Get().GetMemoryInfo(availMem, totalMem))
  {
    *buffer = {};
    buffer->totalPhys = static_cast<unsigned long>(totalMem);
    buffer->availPhys = static_cast<unsigned long>(availMem);
  }
}

}
}
