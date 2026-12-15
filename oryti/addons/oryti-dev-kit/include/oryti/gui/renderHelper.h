/*
 *  Copyright (C) 2005-2019 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "../AddonBase.h"

#ifdef __cplusplus

namespace oryti
{
namespace gui
{
struct ATTR_DLL_LOCAL IRenderHelper
{
  virtual ~IRenderHelper() = default;
  virtual bool Init() = 0;
  virtual void Begin() = 0;
  virtual void End() = 0;
}; /* class IRenderHelper */
} /* namespace gui */
} /* namespace oryti */

#if defined(WIN32) && defined(HAS_ANGLE)
#include "gl/GLonDX.h"
#else
/*
 * Default background GUI render helper class
 */
namespace oryti
{
namespace gui
{
struct ATTR_DLL_LOCAL CRenderHelperStub : public IRenderHelper
{
  bool Init() override { return true; }
  void Begin() override {}
  void End() override {}
}; /* class CRenderHelperStub */

using CRenderHelper = CRenderHelperStub;
} /* namespace gui */
} /* namespace oryti */
#endif

namespace oryti
{
namespace gui
{

/*
 * Create render background handler, e.g. becomes on "Windows" Angle used
 * to emulate GL.
 *
 * This only be used internal and not from addon's direct.
 *
 * Function defines here and not in CAddonBase because of a hen and egg problem.
 */
inline std::shared_ptr<IRenderHelper> ATTR_DLL_LOCAL GetRenderHelper()
{
  using namespace ::oryti::addon;
  if (static_cast<CAddonBase*>(CPrivateBase::m_interface->addonBase)->m_renderHelper)
    return static_cast<CAddonBase*>(CPrivateBase::m_interface->addonBase)->m_renderHelper;

  std::shared_ptr<oryti::gui::IRenderHelper> renderHelper(new CRenderHelper());
  if (!renderHelper->Init())
    return nullptr;

  static_cast<CAddonBase*>(CPrivateBase::m_interface->addonBase)->m_renderHelper =
      renderHelper; // Hold on base for other types
  return renderHelper;
}

} /* namespace gui */
} /* namespace oryti */

#endif /* __cplusplus */
