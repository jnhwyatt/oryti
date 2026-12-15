/*
 *  Copyright (C) 2005-2020 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#ifndef C_API_GUI_DIALOGS_FILEBROWSER_H
#define C_API_GUI_DIALOGS_FILEBROWSER_H

#include "../definitions.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

  typedef struct AddonToOrytiFuncTable_oryti_gui_dialogFileBrowser
  {
    bool (*show_and_get_directory)(ORYTI_HANDLE orytiBase,
                                   const char* shares,
                                   const char* heading,
                                   const char* path_in,
                                   char** path_out,
                                   bool writeOnly);
    bool (*show_and_get_file)(ORYTI_HANDLE orytiBase,
                              const char* shares,
                              const char* mask,
                              const char* heading,
                              const char* path_in,
                              char** path_out,
                              bool use_thumbs,
                              bool use_file_directories);
    bool (*show_and_get_file_from_dir)(ORYTI_HANDLE orytiBase,
                                       const char* directory,
                                       const char* mask,
                                       const char* heading,
                                       const char* path_in,
                                       char** path_out,
                                       bool use_thumbs,
                                       bool use_file_directories,
                                       bool singleList);
    bool (*show_and_get_file_list)(ORYTI_HANDLE orytiBase,
                                   const char* shares,
                                   const char* mask,
                                   const char* heading,
                                   char*** file_list,
                                   unsigned int* entries,
                                   bool use_thumbs,
                                   bool use_file_directories);
    bool (*show_and_get_source)(ORYTI_HANDLE orytiBase,
                                const char* path_in,
                                char** path_out,
                                bool allow_network_shares,
                                const char* additional_share,
                                const char* type);
    bool (*show_and_get_image)(ORYTI_HANDLE orytiBase,
                               const char* shares,
                               const char* heading,
                               const char* path_in,
                               char** path_out);
    bool (*show_and_get_image_list)(ORYTI_HANDLE orytiBase,
                                    const char* shares,
                                    const char* heading,
                                    char*** file_list,
                                    unsigned int* entries);
    void (*clear_file_list)(ORYTI_HANDLE orytiBase, char*** file_list, unsigned int entries);
  } AddonToOrytiFuncTable_oryti_gui_dialogFileBrowser;

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !C_API_GUI_DIALOGS_FILEBROWSER_H */
