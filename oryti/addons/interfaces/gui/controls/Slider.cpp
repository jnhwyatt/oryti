/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "Slider.h"

#include "ServiceBroker.h"
#include "addons/binary-addons/AddonDll.h"
#include "addons/oryti-dev-kit/include/oryti/gui/controls/Slider.h"
#include "guilib/GUIComponent.h"
#include "guilib/GUISliderControl.h"
#include "guilib/GUIWindowManager.h"
#include "utils/log.h"

namespace ADDON
{

void Interface_GUIControlSlider::Init(AddonGlobalInterface* addonInterface)
{
  addonInterface->toOryti->oryti_gui->control_slider =
      new AddonToOrytiFuncTable_oryti_gui_control_slider();

  addonInterface->toOryti->oryti_gui->control_slider->set_visible = set_visible;
  addonInterface->toOryti->oryti_gui->control_slider->set_enabled = set_enabled;

  addonInterface->toOryti->oryti_gui->control_slider->reset = reset;
  addonInterface->toOryti->oryti_gui->control_slider->get_description = get_description;

  addonInterface->toOryti->oryti_gui->control_slider->set_int_range = set_int_range;
  addonInterface->toOryti->oryti_gui->control_slider->set_int_value = set_int_value;
  addonInterface->toOryti->oryti_gui->control_slider->get_int_value = get_int_value;
  addonInterface->toOryti->oryti_gui->control_slider->set_int_interval = set_int_interval;

  addonInterface->toOryti->oryti_gui->control_slider->set_percentage = set_percentage;
  addonInterface->toOryti->oryti_gui->control_slider->get_percentage = get_percentage;

  addonInterface->toOryti->oryti_gui->control_slider->set_float_range = set_float_range;
  addonInterface->toOryti->oryti_gui->control_slider->set_float_value = set_float_value;
  addonInterface->toOryti->oryti_gui->control_slider->get_float_value = get_float_value;
  addonInterface->toOryti->oryti_gui->control_slider->set_float_interval = set_float_interval;
}

void Interface_GUIControlSlider::DeInit(AddonGlobalInterface* addonInterface)
{
  delete addonInterface->toOryti->oryti_gui->control_slider;
}

void Interface_GUIControlSlider::set_visible(ORYTI_HANDLE orytiBase,
                                             ORYTI_GUI_CONTROL_HANDLE handle,
                                             bool visible)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetVisible(visible);
}

void Interface_GUIControlSlider::set_enabled(ORYTI_HANDLE orytiBase,
                                             ORYTI_GUI_CONTROL_HANDLE handle,
                                             bool enabled)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetEnabled(enabled);
}

void Interface_GUIControlSlider::reset(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  CGUIMessage msg(GUI_MSG_LABEL_RESET, control->GetParentID(), control->GetID());
  CServiceBroker::GetGUI()->GetWindowManager().SendThreadMessage(msg, control->GetParentID());
}

char* Interface_GUIControlSlider::get_description(ORYTI_HANDLE orytiBase,
                                                  ORYTI_GUI_CONTROL_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return nullptr;
  }

  return strdup(control->GetDescription().c_str());
}

void Interface_GUIControlSlider::set_int_range(ORYTI_HANDLE orytiBase,
                                               ORYTI_GUI_CONTROL_HANDLE handle,
                                               int start,
                                               int end)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetType(SLIDER_CONTROL_TYPE_INT);
  control->SetRange(start, end);
}

void Interface_GUIControlSlider::set_int_value(ORYTI_HANDLE orytiBase,
                                               ORYTI_GUI_CONTROL_HANDLE handle,
                                               int value)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetType(SLIDER_CONTROL_TYPE_INT);
  control->SetIntValue(value);
}

int Interface_GUIControlSlider::get_int_value(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return -1;
  }

  return control->GetIntValue();
}

void Interface_GUIControlSlider::set_int_interval(ORYTI_HANDLE orytiBase,
                                                  ORYTI_GUI_CONTROL_HANDLE handle,
                                                  int interval)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetIntInterval(interval);
}

void Interface_GUIControlSlider::set_percentage(ORYTI_HANDLE orytiBase,
                                                ORYTI_GUI_CONTROL_HANDLE handle,
                                                float percent)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetType(SLIDER_CONTROL_TYPE_PERCENTAGE);
  control->SetPercentage(percent);
}

float Interface_GUIControlSlider::get_percentage(ORYTI_HANDLE orytiBase,
                                                 ORYTI_GUI_CONTROL_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return 0.0f;
  }

  return control->GetPercentage();
}

void Interface_GUIControlSlider::set_float_range(ORYTI_HANDLE orytiBase,
                                                 ORYTI_GUI_CONTROL_HANDLE handle,
                                                 float start,
                                                 float end)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetType(SLIDER_CONTROL_TYPE_FLOAT);
  control->SetFloatRange(start, end);
}

void Interface_GUIControlSlider::set_float_value(ORYTI_HANDLE orytiBase,
                                                 ORYTI_GUI_CONTROL_HANDLE handle,
                                                 float value)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetType(SLIDER_CONTROL_TYPE_FLOAT);
  control->SetFloatValue(value);
}

float Interface_GUIControlSlider::get_float_value(ORYTI_HANDLE orytiBase,
                                                  ORYTI_GUI_CONTROL_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return 0.0f;
  }

  return control->GetFloatValue();
}

void Interface_GUIControlSlider::set_float_interval(ORYTI_HANDLE orytiBase,
                                                    ORYTI_GUI_CONTROL_HANDLE handle,
                                                    float interval)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUISliderControl* control = static_cast<CGUISliderControl*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlSlider::{} - invalid handler data (orytiBase='{}', "
              "handle='{}') on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetFloatInterval(interval);
}

} /* namespace ADDON */
