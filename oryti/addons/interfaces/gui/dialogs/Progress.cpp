/*
 *  Copyright (C) 2015-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "Progress.h"

#include "ServiceBroker.h"
#include "addons/binary-addons/AddonDll.h"
#include "addons/oryti-dev-kit/include/oryti/gui/dialogs/Progress.h"
#include "dialogs/GUIDialogProgress.h"
#include "guilib/GUIComponent.h"
#include "guilib/GUIWindowManager.h"
#include "utils/Variant.h"
#include "utils/log.h"

namespace ADDON
{

void Interface_GUIDialogProgress::Init(AddonGlobalInterface* addonInterface)
{
  addonInterface->toOryti->oryti_gui->dialogProgress =
      new AddonToOrytiFuncTable_oryti_gui_dialogProgress();

  addonInterface->toOryti->oryti_gui->dialogProgress->new_dialog = new_dialog;
  addonInterface->toOryti->oryti_gui->dialogProgress->delete_dialog = delete_dialog;
  addonInterface->toOryti->oryti_gui->dialogProgress->open = open;
  addonInterface->toOryti->oryti_gui->dialogProgress->set_heading = set_heading;
  addonInterface->toOryti->oryti_gui->dialogProgress->set_line = set_line;
  addonInterface->toOryti->oryti_gui->dialogProgress->set_can_cancel = set_can_cancel;
  addonInterface->toOryti->oryti_gui->dialogProgress->is_canceled = is_canceled;
  addonInterface->toOryti->oryti_gui->dialogProgress->set_percentage = set_percentage;
  addonInterface->toOryti->oryti_gui->dialogProgress->get_percentage = get_percentage;
  addonInterface->toOryti->oryti_gui->dialogProgress->show_progress_bar = show_progress_bar;
  addonInterface->toOryti->oryti_gui->dialogProgress->set_progress_max = set_progress_max;
  addonInterface->toOryti->oryti_gui->dialogProgress->set_progress_advance = set_progress_advance;
  addonInterface->toOryti->oryti_gui->dialogProgress->abort = abort;
}

void Interface_GUIDialogProgress::DeInit(AddonGlobalInterface* addonInterface)
{
  delete addonInterface->toOryti->oryti_gui->dialogProgress;
}

ORYTI_GUI_HANDLE Interface_GUIDialogProgress::new_dialog(ORYTI_HANDLE orytiBase)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon)
  {
    CLog::Log(LOGERROR, "Interface_GUIDialogProgress::{} - invalid data", __func__);
    return nullptr;
  }

  CGUIDialogProgress* dialog =
      CServiceBroker::GetGUI()->GetWindowManager().GetWindow<CGUIDialogProgress>(
          WINDOW_DIALOG_PROGRESS);
  if (!dialog)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogProgress::{} - invalid handler data (dialog='{}') on addon '{}'",
              __func__, static_cast<void*>(dialog), addon->ID());
    return nullptr;
  }

  return dialog;
}

void Interface_GUIDialogProgress::delete_dialog(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon)
  {
    CLog::Log(LOGERROR, "Interface_GUIDialogProgress::{} - invalid data", __func__);
    return;
  }

  if (!handle)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogProgress::{} - invalid handler data (handle='{}') on addon '{}'",
              __func__, handle, addon->ID());
    return;
  }

  static_cast<CGUIDialogProgress*>(handle)->Close();
}

void Interface_GUIDialogProgress::open(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon)
  {
    CLog::Log(LOGERROR, "Interface_GUIDialogProgress::{} - invalid data", __func__);
    return;
  }

  if (!handle)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogProgress::{} - invalid handler data (handle='{}') on addon '{}'",
              __func__, handle, addon->ID());
    return;
  }

  static_cast<CGUIDialogProgress*>(handle)->Open();
}

void Interface_GUIDialogProgress::set_heading(ORYTI_HANDLE orytiBase,
                                              ORYTI_GUI_HANDLE handle,
                                              const char* heading)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon)
  {
    CLog::Log(LOGERROR, "Interface_GUIDialogProgress::{} - invalid data", __func__);
    return;
  }

  if (!handle || !heading)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogProgress::{} - invalid handler data (handle='{}', heading='{}') "
              "on addon '{}'",
              __func__, handle, static_cast<const void*>(heading), addon->ID());
    return;
  }

  static_cast<CGUIDialogProgress*>(handle)->SetHeading(heading);
}

void Interface_GUIDialogProgress::set_line(ORYTI_HANDLE orytiBase,
                                           ORYTI_GUI_HANDLE handle,
                                           unsigned int line,
                                           const char* text)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon)
  {
    CLog::Log(LOGERROR, "Interface_GUIDialogProgress::{} - invalid data", __func__);
    return;
  }

  if (!handle || !text)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogProgress::{} - invalid handler data (handle='{}', text='{}') on "
              "addon '{}'",
              __func__, handle, static_cast<const void*>(text), addon->ID());
    return;
  }

  static_cast<CGUIDialogProgress*>(handle)->SetLine(line, text);
}

void Interface_GUIDialogProgress::set_can_cancel(ORYTI_HANDLE orytiBase,
                                                 ORYTI_GUI_HANDLE handle,
                                                 bool canCancel)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon)
  {
    CLog::Log(LOGERROR, "Interface_GUIDialogProgress::{} - invalid data", __func__);
    return;
  }

  if (!handle)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogProgress::{} - invalid handler data (handle='{}') on addon '{}'",
              __func__, handle, addon->ID());
    return;
  }

  static_cast<CGUIDialogProgress*>(handle)->SetCanCancel(canCancel);
}

bool Interface_GUIDialogProgress::is_canceled(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon)
  {
    CLog::Log(LOGERROR, "Interface_GUIDialogProgress::{} - invalid data", __func__);
    return false;
  }

  if (!handle)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogProgress::{} - invalid handler data (handle='{}') on addon '{}'",
              __func__, handle, addon->ID());
    return false;
  }

  return static_cast<CGUIDialogProgress*>(handle)->IsCanceled();
}

void Interface_GUIDialogProgress::set_percentage(ORYTI_HANDLE orytiBase,
                                                 ORYTI_GUI_HANDLE handle,
                                                 int percentage)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon)
  {
    CLog::Log(LOGERROR, "Interface_GUIDialogProgress::{} - invalid data", __func__);
    return;
  }

  if (!handle)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogProgress::{} - invalid handler data (handle='{}') on addon '{}'",
              __func__, handle, addon->ID());
    return;
  }

  static_cast<CGUIDialogProgress*>(handle)->SetPercentage(percentage);
}

int Interface_GUIDialogProgress::get_percentage(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon)
  {
    CLog::Log(LOGERROR, "Interface_GUIDialogProgress::{} - invalid data", __func__);
    return 0;
  }

  if (!handle)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogProgress::{} - invalid handler data (handle='{}') on addon '{}'",
              __func__, handle, addon->ID());
    return 0;
  }

  return static_cast<CGUIDialogProgress*>(handle)->GetPercentage();
}

void Interface_GUIDialogProgress::show_progress_bar(ORYTI_HANDLE orytiBase,
                                                    ORYTI_GUI_HANDLE handle,
                                                    bool onOff)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon)
  {
    CLog::Log(LOGERROR, "Interface_GUIDialogProgress::{} - invalid data", __func__);
    return;
  }

  if (!handle)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogProgress::{} - invalid handler data (handle='{}') on addon '{}'",
              __func__, handle, addon->ID());
    return;
  }

  static_cast<CGUIDialogProgress*>(handle)->ShowProgressBar(onOff);
}

void Interface_GUIDialogProgress::set_progress_max(ORYTI_HANDLE orytiBase,
                                                   ORYTI_GUI_HANDLE handle,
                                                   int max)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon)
  {
    CLog::Log(LOGERROR, "Interface_GUIDialogProgress::{} - invalid data", __func__);
    return;
  }

  if (!handle)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogProgress::{} - invalid handler data (handle='{}') on addon '{}'",
              __func__, handle, addon->ID());
    return;
  }

  static_cast<CGUIDialogProgress*>(handle)->SetProgressMax(max);
}

void Interface_GUIDialogProgress::set_progress_advance(ORYTI_HANDLE orytiBase,
                                                       ORYTI_GUI_HANDLE handle,
                                                       int nSteps)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon)
  {
    CLog::Log(LOGERROR, "Interface_GUIDialogProgress::{} - invalid data", __func__);
    return;
  }

  if (!handle)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogProgress::{} - invalid handler data (handle='{}') on addon '{}'",
              __func__, handle, addon->ID());
    return;
  }

  static_cast<CGUIDialogProgress*>(handle)->SetProgressAdvance(nSteps);
}

bool Interface_GUIDialogProgress::abort(ORYTI_HANDLE orytiBase, ORYTI_GUI_HANDLE handle)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon)
  {
    CLog::Log(LOGERROR, "Interface_GUIDialogProgress::{} - invalid data", __func__);
    return false;
  }

  if (!handle)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogProgress::{} - invalid handler data (handle='{}') on addon '{}'",
              __func__, handle, addon->ID());
    return false;
  }

  return static_cast<CGUIDialogProgress*>(handle)->Abort();
}

} /* namespace ADDON */
