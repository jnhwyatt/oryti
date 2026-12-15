/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_GENERAL_H
#define C_API_GUI_GENERAL_H

#include "definitions.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  //==============================================================================
  /// @ingroup cpp_oryti_gui_general
  /// @brief **Adjust refresh rate enum**\n
  /// Used to get the Adjust refresh rate status info.
  ///
  typedef enum AdjustRefreshRateStatus
  {
    ADJUST_REFRESHRATE_STATUS_OFF = 0,
    ADJUST_REFRESHRATE_STATUS_ALWAYS,
    ADJUST_REFRESHRATE_STATUS_ON_STARTSTOP,
    ADJUST_REFRESHRATE_STATUS_ON_START,
  } AdjustRefreshRateStatus;
  //------------------------------------------------------------------------------

  typedef struct AddonToOrytiFuncTable_oryti_gui_general
  {
    void (*lock)();
    void (*unlock)();
    int (*get_screen_height)(ORYTI_HANDLE orytiBase);
    int (*get_screen_width)(ORYTI_HANDLE orytiBase);
    int (*get_video_resolution)(ORYTI_HANDLE orytiBase);
    int (*get_current_window_dialog_id)(ORYTI_HANDLE orytiBase);
    int (*get_current_window_id)(ORYTI_HANDLE orytiBase);
    ADDON_HARDWARE_CONTEXT (*get_hw_context)(ORYTI_HANDLE orytiBase);
    AdjustRefreshRateStatus (*get_adjust_refresh_rate_status)(ORYTI_HANDLE orytiBase);
  } AddonToOrytiFuncTable_oryti_gui_general;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_GENERAL_H */
