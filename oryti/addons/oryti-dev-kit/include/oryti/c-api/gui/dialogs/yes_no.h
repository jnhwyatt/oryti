/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_DIALOGS_YES_NO_H
#define C_API_GUI_DIALOGS_YES_NO_H

#include "../definitions.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef struct AddonToOrytiFuncTable_oryti_gui_dialogYesNo
  {
    bool (*show_and_get_input_single_text)(ORYTI_HANDLE orytiBase,
                                           const char* heading,
                                           const char* text,
                                           bool* canceled,
                                           const char* noLabel,
                                           const char* yesLabel);
    bool (*show_and_get_input_line_text)(ORYTI_HANDLE orytiBase,
                                         const char* heading,
                                         const char* line0,
                                         const char* line1,
                                         const char* line2,
                                         const char* noLabel,
                                         const char* yesLabel);
    bool (*show_and_get_input_line_button_text)(ORYTI_HANDLE orytiBase,
                                                const char* heading,
                                                const char* line0,
                                                const char* line1,
                                                const char* line2,
                                                bool* canceled,
                                                const char* noLabel,
                                                const char* yesLabel);
  } AddonToOrytiFuncTable_oryti_gui_dialogYesNo;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_DIALOGS_YES_NO_H */
