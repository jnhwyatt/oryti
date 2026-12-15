/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "RadioButton.h"

#include "addons/binary-addons/AddonDll.h"
#include "addons/oryti-dev-kit/include/oryti/gui/controls/RadioButton.h"
#include "guilib/GUIRadioButtonControl.h"
#include "utils/log.h"

namespace ADDON
{

void Interface_GUIControlRadioButton::Init(AddonGlobalInterface* addonInterface)
{
  addonInterface->toOryti->oryti_gui->control_radio_button =
      new AddonToOrytiFuncTable_oryti_gui_control_radio_button();

  addonInterface->toOryti->oryti_gui->control_radio_button->set_visible = set_visible;
  addonInterface->toOryti->oryti_gui->control_radio_button->set_enabled = set_enabled;

  addonInterface->toOryti->oryti_gui->control_radio_button->set_label = set_label;
  addonInterface->toOryti->oryti_gui->control_radio_button->get_label = get_label;

  addonInterface->toOryti->oryti_gui->control_radio_button->set_selected = set_selected;
  addonInterface->toOryti->oryti_gui->control_radio_button->is_selected = is_selected;
}

void Interface_GUIControlRadioButton::DeInit(AddonGlobalInterface* addonInterface)
{
  delete addonInterface->toOryti->oryti_gui->control_radio_button;
}

void Interface_GUIControlRadioButton::set_visible(ORYTI_HANDLE orytiBase,
                                                  ORYTI_GUI_CONTROL_HANDLE handle,
                                                  bool visible)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIRadioButtonControl* control = static_cast<CGUIRadioButtonControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlRadioButton::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetVisible(visible);
}

void Interface_GUIControlRadioButton::set_enabled(ORYTI_HANDLE orytiBase,
                                                  ORYTI_GUI_CONTROL_HANDLE handle,
                                                  bool enabled)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIRadioButtonControl* control = static_cast<CGUIRadioButtonControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlRadioButton::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetEnabled(enabled);
}

void Interface_GUIControlRadioButton::set_label(ORYTI_HANDLE orytiBase,
                                                ORYTI_GUI_CONTROL_HANDLE handle,
                                                const char* label)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIRadioButtonControl* control = static_cast<CGUIRadioButtonControl*>(handle);
  if (!addon || !control || !label)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlRadioButton::{} - invalid handler data (orytiBase='{}', "
              "handle='{}', label='{}') on addon '{}'",
              __func__, orytiBase, handle, static_cast<const void*>(label),
              addon ? addon->ID() : "unknown");
    return;
  }

  control->SetLabel(label);
}

char* Interface_GUIControlRadioButton::get_label(ORYTI_HANDLE orytiBase,
                                                 ORYTI_GUI_CONTROL_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIRadioButtonControl* control = static_cast<CGUIRadioButtonControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlRadioButton::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return nullptr;
  }

  return strdup(control->GetLabel().c_str());
}

void Interface_GUIControlRadioButton::set_selected(ORYTI_HANDLE orytiBase,
                                                   ORYTI_GUI_CONTROL_HANDLE handle,
                                                   bool selected)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIRadioButtonControl* control = static_cast<CGUIRadioButtonControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlRadioButton::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetSelected(selected);
}

bool Interface_GUIControlRadioButton::is_selected(ORYTI_HANDLE orytiBase,
                                                  ORYTI_GUI_CONTROL_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIRadioButtonControl* control = static_cast<CGUIRadioButtonControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlRadioButton::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return false;
  }

  return control->IsSelected();
}

} /* namespace ADDON */
