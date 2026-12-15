/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_ADDONINSTANCE_SCREENSAVER_H
#define C_API_ADDONINSTANCE_SCREENSAVER_H

#include "../addon_base.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef ORYTI_ADDON_INSTANCE_HDL ORYTI_ADDON_SCREENSAVER_HDL;

  struct ORYTI_ADDON_SCREENSAVER_PROPS
  {
    ADDON_HARDWARE_CONTEXT device;
    int x;
    int y;
    int width;
    int height;
    float pixelRatio;
  };

  typedef bool(ATTR_APIENTRYP PFN_ORYTI_ADDON_SCREENSAVER_START_V1)(
      const ORYTI_ADDON_SCREENSAVER_HDL hdl);
  typedef void(ATTR_APIENTRYP PFN_ORYTI_ADDON_SCREENSAVER_STOP_V1)(
      const ORYTI_ADDON_SCREENSAVER_HDL hdl);
  typedef void(ATTR_APIENTRYP PFN_ORYTI_ADDON_SCREENSAVER_RENDER_V1)(
      const ORYTI_ADDON_SCREENSAVER_HDL hdl);

  typedef struct OrytiToAddonFuncTable_Screensaver
  {
    PFN_ORYTI_ADDON_SCREENSAVER_START_V1 start;
    PFN_ORYTI_ADDON_SCREENSAVER_STOP_V1 stop;
    PFN_ORYTI_ADDON_SCREENSAVER_RENDER_V1 render;
  } OrytiToAddonFuncTable_Screensaver;

  typedef struct AddonToOrytiFuncTable_Screensaver
  {
    void (*get_properties)(const ORYTI_HANDLE hdl, struct ORYTI_ADDON_SCREENSAVER_PROPS* props);
  } AddonToOrytiFuncTable_Screensaver;

  typedef struct AddonInstance_Screensaver
  {
    struct AddonToOrytiFuncTable_Screensaver* toOryti;
    struct OrytiToAddonFuncTable_Screensaver* toAddon;
  } AddonInstance_Screensaver;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_ADDONINSTANCE_SCREENSAVER_H */
