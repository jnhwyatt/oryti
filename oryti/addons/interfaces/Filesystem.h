/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "addons/oryti-dev-kit/include/oryti/Filesystem.h"

extern "C"
{

struct VFSDirEntry;
struct AddonGlobalInterface;

namespace ADDON
{

struct Interface_Filesystem
{
  static void Init(AddonGlobalInterface* addonInterface);
  static void DeInit(AddonGlobalInterface* addonInterface);

  static unsigned int TranslateFileReadBitsToOryti(unsigned int addonFlags);

  /*!
   * @brief callback functions from add-on to oryti
   *
   * @note For add of new functions use the "_" style to identify direct a
   * add-on callback function. Everything with CamelCase is only for the
   * usage in Oryti only.
   *
   * The parameter `orytiBase` is used to become the pointer for a `CAddonDll`
   * class.
   */
  ///@{
  static bool can_open_directory(void* orytiBase, const char* url);
  static bool create_directory(void* orytiBase, const char* path);
  static bool directory_exists(void* orytiBase, const char* path);
  static bool remove_directory(void* orytiBase, const char* path);
  static bool remove_directory_recursive(void* orytiBase, const char* path);
  static bool get_directory(void* orytiBase,
                            const char* path,
                            const char* mask,
                            struct VFSDirEntry** items,
                            unsigned int* num_items);
  static void free_directory(void* orytiBase, struct VFSDirEntry* items, unsigned int num_items);

  static bool file_exists(void* orytiBase, const char* filename, bool useCache);
  static bool stat_file(void* orytiBase, const char* filename, struct STAT_STRUCTURE* buffer);
  static bool delete_file(void* orytiBase, const char* filename);
  static bool rename_file(void* orytiBase, const char* filename, const char* newFileName);
  static bool copy_file(void* orytiBase, const char* filename, const char* dest);
  static char* get_file_md5(void* orytiBase, const char* filename);
  static char* get_cache_thumb_name(void* orytiBase, const char* filename);
  static char* make_legal_filename(void* orytiBase, const char* filename);
  static char* make_legal_path(void* orytiBase, const char* path);
  static char* translate_special_protocol(void* orytiBase, const char* strSource);
  static bool get_disk_space(
      void* orytiBase, const char* path, uint64_t* capacity, uint64_t* free, uint64_t* available);
  static bool is_internet_stream(void* orytiBase, const char* path, bool strictCheck);
  static bool is_on_lan(void* orytiBase, const char* path);
  static bool is_remote(void* orytiBase, const char* path);
  static bool is_local(void* orytiBase, const char* path);
  static bool is_url(void* orytiBase, const char* path);

  static bool get_http_header(void* orytiBase, const char* url, struct ORYTI_HTTP_HEADER* headers);
  static bool get_mime_type(void* orytiBase, const char* url, char** content, const char* useragent);
  static bool get_content_type(void* orytiBase,
                               const char* url,
                               char** content,
                               const char* useragent);
  static bool get_cookies(void* orytiBase, const char* url, char** cookies);

  /*!
   * @brief Callback functions addon class oryti::vfs::CFile
   */
  ///@{
  static bool http_header_create(void* orytiBase, struct ORYTI_HTTP_HEADER* headers);
  static void http_header_free(void* orytiBase, struct ORYTI_HTTP_HEADER* headers);

  static char* http_header_get_value(void* orytiBase, void* handle, const char* param);
  static char** http_header_get_values(void* orytiBase,
                                       void* handle,
                                       const char* param,
                                       int* length);
  static char* http_header_get_header(void* orytiBase, void* handle);
  static char* http_header_get_mime_type(void* orytiBase, void* handle);
  static char* http_header_get_charset(void* orytiBase, void* handle);
  static char* http_header_get_proto_line(void* orytiBase, void* handle);
  ///@}

  /*!
   * @brief Callback functions addon class oryti::vfs::CFile
   */
  ///@{
  static void* open_file(void* orytiBase, const char* filename, unsigned int flags);
  static void* open_file_for_write(void* orytiBase, const char* filename, bool overwrite);
  static ssize_t read_file(void* orytiBase, void* file, void* ptr, size_t size);
  static bool read_file_string(void* orytiBase, void* file, char* szLine, int lineLength);
  static ssize_t write_file(void* orytiBase, void* file, const void* ptr, size_t size);
  static void flush_file(void* orytiBase, void* file);
  static int64_t seek_file(void* orytiBase, void* file, int64_t position, int whence);
  static int truncate_file(void* orytiBase, void* file, int64_t size);
  static int64_t get_file_position(void* orytiBase, void* file);
  static int64_t get_file_length(void* orytiBase, void* file);
  static double get_file_download_speed(void* orytiBase, void* file);
  static void close_file(void* orytiBase, void* file);
  static int get_file_chunk_size(void* orytiBase, void* file);
  static bool io_control_get_seek_possible(void* orytiBase, void* file);
  static bool io_control_get_cache_status(void* orytiBase,
                                          void* file,
                                          struct VFS_CACHE_STATUS_DATA* status);
  static bool io_control_set_cache_rate(void* orytiBase, void* file, uint32_t rate);
  static bool io_control_set_retry(void* orytiBase, void* file, bool retry);
  static char** get_property_values(
      void* orytiBase, void* file, int type, const char* name, int* numValues);

  static void* curl_create(void* orytiBase, const char* url);
  static bool curl_add_option(
      void* orytiBase, void* file, int type, const char* name, const char* value);
  static bool curl_open(void* orytiBase, void* file, unsigned int flags);
  ///@}
  ///@}
};

} /* namespace ADDON */
} /* extern "C" */
