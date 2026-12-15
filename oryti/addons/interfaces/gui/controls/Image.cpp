/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "Image.h"

#include "addons/binary-addons/AddonDll.h"
#include "addons/oryti-dev-kit/include/oryti/gui/controls/Image.h"
#include "guilib/GUIImage.h"
#include "utils/log.h"

using namespace ORYTI;

namespace ADDON
{

void Interface_GUIControlImage::Init(AddonGlobalInterface* addonInterface)
{
  addonInterface->toOryti->oryti_gui->control_image =
      new AddonToOrytiFuncTable_oryti_gui_control_image();

  addonInterface->toOryti->oryti_gui->control_image->set_visible = set_visible;
  addonInterface->toOryti->oryti_gui->control_image->set_filename = set_filename;
  addonInterface->toOryti->oryti_gui->control_image->set_color_diffuse = set_color_diffuse;
}

void Interface_GUIControlImage::DeInit(AddonGlobalInterface* addonInterface)
{
  delete addonInterface->toOryti->oryti_gui->control_image;
}

void Interface_GUIControlImage::set_visible(ORYTI_HANDLE orytiBase,
                                            ORYTI_GUI_CONTROL_HANDLE handle,
                                            bool visible)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIImage* control = static_cast<CGUIImage*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlImage::{} - invalid handler data (orytiBase='{}', handle='{}') "
              "on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetVisible(visible);
}

void Interface_GUIControlImage::set_filename(ORYTI_HANDLE orytiBase,
                                             ORYTI_GUI_CONTROL_HANDLE handle,
                                             const char* filename,
                                             bool use_cache)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIImage* control = static_cast<CGUIImage*>(handle);
  if (!addon || !control || !filename)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlImage::{} - invalid handler data (orytiBase='{}', handle='{}', "
              "filename='{}') on addon '{}'",
              __func__, orytiBase, handle, static_cast<const void*>(filename),
              addon ? addon->ID() : "unknown");
    return;
  }

  control->SetFileName(filename, false, use_cache);
}

void Interface_GUIControlImage::set_color_diffuse(ORYTI_HANDLE orytiBase,
                                                  ORYTI_GUI_CONTROL_HANDLE handle,
                                                  uint32_t colorDiffuse)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  CGUIImage* control = static_cast<CGUIImage*>(handle);
  if (!addon || !control)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIControlImage::{} - invalid handler data (orytiBase='{}', handle='{}') "
              "on addon '{}'",
              __func__, orytiBase, handle, addon ? addon->ID() : "unknown");
    return;
  }

  control->SetColorDiffuse(GUILIB::GUIINFO::CGUIInfoColor(colorDiffuse));
}

} /* namespace ADDON */
