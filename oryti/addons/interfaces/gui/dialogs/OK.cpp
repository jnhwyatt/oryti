/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "OK.h"

#include "addons/binary-addons/AddonDll.h"
#include "addons/oryti-dev-kit/include/oryti/gui/dialogs/OK.h"
#include "messaging/helpers/DialogOKHelper.h"
#include "utils/Variant.h"
#include "utils/log.h"

using namespace ORYTI::MESSAGING;

namespace ADDON
{

void Interface_GUIDialogOK::Init(AddonGlobalInterface* addonInterface)
{
  addonInterface->toOryti->oryti_gui->dialogOK = new AddonToOrytiFuncTable_oryti_gui_dialogOK();

  addonInterface->toOryti->oryti_gui->dialogOK->show_and_get_input_single_text =
      show_and_get_input_single_text;
  addonInterface->toOryti->oryti_gui->dialogOK->show_and_get_input_line_text =
      show_and_get_input_line_text;
}

void Interface_GUIDialogOK::DeInit(AddonGlobalInterface* addonInterface)
{
  delete addonInterface->toOryti->oryti_gui->dialogOK;
}

void Interface_GUIDialogOK::show_and_get_input_single_text(ORYTI_HANDLE orytiBase,
                                                           const char* heading,
                                                           const char* text)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon || !heading || !text)
  {
    CLog::Log(
        LOGERROR, "Interface_GUIDialogOK:{} - invalid data (addon='{}', heading='{}', text='{}')",
        __func__, orytiBase, static_cast<const void*>(heading), static_cast<const void*>(text));
    return;
  }

  HELPERS::ShowOKDialogText(CVariant{heading}, CVariant{text});
}

void Interface_GUIDialogOK::show_and_get_input_line_text(ORYTI_HANDLE orytiBase,
                                                         const char* heading,
                                                         const char* line0,
                                                         const char* line1,
                                                         const char* line2)
{
  CAddonDll* addon = static_cast<CAddonDll*>(orytiBase);
  if (!addon || !heading || !line0 || !line1 || !line2)
  {
    CLog::Log(LOGERROR,
              "Interface_GUIDialogOK::{} - invalid data (addon='{}', heading='{}', line0='{}', "
              "line1='{}', line2='{}')",
              __func__, orytiBase, static_cast<const void*>(heading),
              static_cast<const void*>(line0), static_cast<const void*>(line1),
              static_cast<const void*>(line2));
    return;
  }
  HELPERS::ShowOKDialogLines(CVariant{heading}, CVariant{line0}, CVariant{line1}, CVariant{line2});
}

} /* namespace ADDON */
