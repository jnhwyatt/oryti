/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "Progress.h"

#include "addons/binary-addons/AddonDll.h"
#include "addons/oryti-dev-kit/include/oryti/gui/controls/Progress.h"
#include "guilib/GUIProgressControl.h"
#include "guilib/GUIWindowManager.h"
#include "utils/log.h"

namespace ADDON
{

void Interface_GUIControlProgress::Init(AddonGlobalInterface* addonInterface)
{
  addonInterface->toOryti->oryti_gui->control_progress =
      new AddonToOrytiFuncTable_oryti_gui_control_progress();

  addonInterface->toOryti->oryti_gui->control_progress->set_visible = set_visible;
  addonInterface->toOryti->oryti_gui->control_progress->set_percentage = set_percentage;
  addonInterface->toOryti->oryti_gui->control_progress->get_percentage = get_percentage;
}

void Interface_GUIControlProgress::DeInit(AddonGlobalInterface* addonInterface)
{
  delete addonInterface->toOryti->oryti_gui->control_progress;
}

void Interface_GUIControlProgress::set_visible(ORYTI_HANDLE orytiBase,
                                               ORYTI_GUI_CONTROL_HANDLE handle,
                                               bool visible)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIProgressControl* control = static_cast<CGUIProgressControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlProgress::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetVisible(visible);
}

void Interface_GUIControlProgress::set_percentage(ORYTI_HANDLE orytiBase,
                                                  ORYTI_GUI_CONTROL_HANDLE handle,
                                                  float percent)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIProgressControl* control = static_cast<CGUIProgressControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlProgress::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetPercentage(percent);
}

float Interface_GUIControlProgress::get_percentage(ORYTI_HANDLE orytiBase,
                                                   ORYTI_GUI_CONTROL_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIProgressControl* control = static_cast<CGUIProgressControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlProgress::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return 0.0f;
  }

  return control->GetPercentage();
}

} /* namespace ADDON */
