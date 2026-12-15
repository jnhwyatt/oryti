/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "addons/oryti-dev-kit/include/oryti/c-api/gui/controls/rendering.h"
#include "guilib/IRenderingCallback.h"

class CGUIRenderingControl;

extern "C"
{

  struct AddonGlobalInterface;

  namespace ADDON
  {

  class CAddonDll;

  /*!
   * @brief Global gui Add-on to Oryti callback functions
   *
   * To hold general gui functions and initialize also all other gui related types not
   * related to a instance type and usable for every add-on type.
   *
   * Related add-on header is "./oryti/addons/oryti-dev-kit/include/oryti/gui/controls/Rendering.h"
   */
  struct Interface_GUIControlAddonRendering
  {
    static void Init(AddonGlobalInterface* addonInterface);
    static void DeInit(AddonGlobalInterface* addonInterface);

    /*!
     * @brief callback functions from add-on to oryti
     *
     * @note To add a new function use the "_" style to directly identify an
     * add-on callback function. Everything with CamelCase is only to be used
     * in Oryti.
     *
     * The parameter `orytiBase` is used to become the pointer for a `CAddonDll`
     * class.
     */
    //@{
    static void set_callbacks(
        ORYTI_HANDLE orytiBase,
        ORYTI_GUI_CONTROL_HANDLE handle,
        ORYTI_GUI_CLIENT_HANDLE clienthandle,
        bool (*createCB)(ORYTI_GUI_CLIENT_HANDLE, int, int, int, int, ADDON_HARDWARE_CONTEXT),
        void (*renderCB)(ORYTI_GUI_CLIENT_HANDLE),
        void (*stopCB)(ORYTI_GUI_CLIENT_HANDLE),
        bool (*dirtyCB)(ORYTI_GUI_CLIENT_HANDLE));
    static void destroy(ORYTI_HANDLE orytiBase, ORYTI_GUI_CONTROL_HANDLE handle);
    //@}
  };

  class CGUIAddonRenderingControl : public IRenderingCallback
  {
    friend struct Interface_GUIControlAddonRendering;

  public:
    explicit CGUIAddonRenderingControl(CGUIRenderingControl* pControl);
    ~CGUIAddonRenderingControl() override = default;

    bool Create(int x, int y, int w, int h, void* device) override;
    void Render() override;
    void Stop() override;
    bool IsDirty() override;
    virtual void Delete();

  protected:
    bool (*CBCreate)(ORYTI_GUI_CLIENT_HANDLE cbhdl, int x, int y, int w, int h, void* device) =
        nullptr;
    void (*CBRender)(ORYTI_GUI_CLIENT_HANDLE cbhdl) = nullptr;
    void (*CBStop)(ORYTI_GUI_CLIENT_HANDLE cbhdl) = nullptr;
    bool (*CBDirty)(ORYTI_GUI_CLIENT_HANDLE cbhdl) = nullptr;

    ORYTI_GUI_CLIENT_HANDLE m_clientHandle = nullptr;
    CAddonDll* m_addon = nullptr;
    CGUIRenderingControl* m_control;
    int m_refCount = 1;
  };

  } /* namespace ADDON */
} /* extern "C" */
