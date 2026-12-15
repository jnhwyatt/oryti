/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "Button.h"

#include "addons/binary-addons/AddonDll.h"
#include "addons/oryti-dev-kit/include/oryti/gui/controls/Button.h"
#include "guilib/GUIButtonControl.h"
#include "utils/StringUtils.h"
#include "utils/log.h"

namespace ADDON
{

void Interface_GUIControlButton::Init(AddonGlobalInterface* addonInterface)
{
  addonInterface->toOryti->oryti_gui->control_button =
      new AddonToOrytiFuncTable_oryti_gui_control_button();

  addonInterface->toOryti->oryti_gui->control_button->set_visible = set_visible;
  addonInterface->toOryti->oryti_gui->control_button->set_enabled = set_enabled;

  addonInterface->toOryti->oryti_gui->control_button->set_label = set_label;
  addonInterface->toOryti->oryti_gui->control_button->get_label = get_label;

  addonInterface->toOryti->oryti_gui->control_button->set_label2 = set_label2;
  addonInterface->toOryti->oryti_gui->control_button->get_label2 = get_label2;
}

void Interface_GUIControlButton::DeInit(AddonGlobalInterface* addonInterface)
{
  delete addonInterface->toOryti->oryti_gui->control_button;
}

void Interface_GUIControlButton::set_visible(ORYTI_HANDLE orytiBase,
                                             ORYTI_GUI_CONTROL_HANDLE handle,
                                             bool visible)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIButtonControl* control = static_cast<CGUIButtonControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlButton::{} - invalid handler data (orytiBase='{}', handle='{}') "
              "on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetVisible(visible);
}

void Interface_GUIControlButton::set_enabled(ORYTI_HANDLE orytiBase,
                                             ORYTI_GUI_CONTROL_HANDLE handle,
                                             bool enabled)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIButtonControl* control = static_cast<CGUIButtonControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlButton::{} - invalid handler data (orytiBase='{}', handle='{}') "
              "on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetEnabled(enabled);
}

void Interface_GUIControlButton::set_label(ORYTI_HANDLE orytiBase,
                                           ORYTI_GUI_CONTROL_HANDLE handle,
                                           const char* label)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIButtonControl* control = static_cast<CGUIButtonControl*>(handle);
  if (!addon || !control || !label)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlButton::{} - invalid handler data (orytiBase='{}', handle='{}', "
              "label='{}') on addon '{}'",
              __func__, orytiBase, handle, static_cast<const void*>(label),
              addon ? addon->ID() : "unknown");
    return;
  }

  control->SetLabel(label);
}

char* Interface_GUIControlButton::get_label(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIButtonControl* control = static_cast<CGUIButtonControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlButton::{} - invalid handler data (orytiBase='{}', handle='{}') "
              "on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return nullptr;
  }

  return strdup(control->GetLabel().c_str());
}

void Interface_GUIControlButton::set_label2(ORYTI_HANDLE orytiBase,
                                            ORYTI_GUI_CONTROL_HANDLE handle,
                                            const char* label)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIButtonControl* control = static_cast<CGUIButtonControl*>(handle);
  if (!addon || !control || !label)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlButton::{} - invalid handler data (orytiBase='{}', handle='{}', "
              "label='{}') on addon '{}'",
              __func__, orytiBase, handle, static_cast<const void*>(label),
              addon ? addon->ID() : "unknown");
    return;
  }

  control->SetLabel2(label);
}

char* Interface_GUIControlButton::get_label2(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIButtonControl* control = static_cast<CGUIButtonControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlButton::{} - invalid handler data (orytiBase='{}', handle='{}') "
              "on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return nullptr;
  }

  return strdup(control->GetLabel2().c_str());
}

} /* namespace ADDON */
