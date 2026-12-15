/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_DIALOGS_NUMERIC_H
#define C_API_GUI_DIALOGS_NUMERIC_H

#include "../definitions.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef struct AddonToOrytiFuncTable_oryti_gui_dialogNumeric
  {
    bool (*show_and_verify_new_password)(ORYTI_HANDLE orytiBase, char** password);
    int (*show_and_verify_password)(ORYTI_HANDLE orytiBase,
                                    const char* password,
                                    const char* heading,
                                    int retries);
    bool (*show_and_verify_input)(ORYTI_HANDLE orytiBase,
                                  const char* verify_in,
                                  char** verify_out,
                                  const char* heading,
                                  bool verify_input);
    bool (*show_and_get_time)(ORYTI_HANDLE orytiBase, struct tm* time, const char* heading);
    bool (*show_and_get_date)(ORYTI_HANDLE orytiBase, struct tm* date, const char* heading);
    bool (*show_and_get_ip_address)(ORYTI_HANDLE orytiBase,
                                    const char* ip_address_in,
                                    char** ip_address_out,
                                    const char* heading);
    bool (*show_and_get_number)(ORYTI_HANDLE orytiBase,
                                const char* input_in,
                                char** input_out,
                                const char* heading,
                                unsigned int auto_close_ms);
    bool (*show_and_get_seconds)(ORYTI_HANDLE orytiBase,
                                 const char* time_in,
                                 char** time_out,
                                 const char* heading);
  } AddonToOrytiFuncTable_oryti_gui_dialogNumeric;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_DIALOGS_NUMERIC_H */
