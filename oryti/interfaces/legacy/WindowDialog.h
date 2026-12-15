/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "Window.h"
#include "WindowDialogMixin.h"

namespace ORYTIAddon
{
  namespace orytigui
  {
    //
    /// \defgroup python_orytigui_window_dialog Subclass - WindowDialog
    /// \ingroup python_orytigui_window
    /// @{
    /// @brief __GUI window dialog class for Add-Ons.__
    ///
    /// \python_class{ orytigui.WindowDialog(int windowId): }
    ///
    /// Creates a new window from Add-On usable dialog class. This is to create
    /// window for related controls by system calls.
    ///
    /// @param windowId                  [opt] Specify an id to use an existing
    ///                                  window.
    /// @throws ValueError               if supplied window Id does not exist.
    /// @throws Exception                if more then 200 windows are created.
    ///
    /// Deleting this window will activate the old window that was active
    /// and resets (not delete) all controls that are associated with this
    /// window.
    ///
    ///
    ///--------------------------------------------------------------------------
    ///
    /// **Example:**
    /// ~~~~~~~~~~~~~{.py}
    /// ..
    /// dialog = orytigui.WindowDialog()
    /// width = dialog.getWidth()
    /// ..
    /// ~~~~~~~~~~~~~
    ///
    ///
    //
    class WindowDialog : public Window, private WindowDialogMixin
    {
    public:
      WindowDialog();
      ~WindowDialog() override;

#ifndef SWIG
      bool OnMessage(CGUIMessage& message) override;
      bool OnAction(const CAction& action) override;
      void OnDeinitWindow(int nextWindowID) override;

      bool IsDialogRunning() const override { return WindowDialogMixin::IsDialogRunning(); }
      bool IsModalDialog() const override
      {
        ORYTI_TRACE;
        return true;
      };
      bool IsDialog() const override
      {
        ORYTI_TRACE;
        return true;
      };

      inline void show() override
      {
        ORYTI_TRACE;
        WindowDialogMixin::show();
      }
      inline void close() override
      {
        ORYTI_TRACE;
        WindowDialogMixin::close();
      }
#endif
    };
    ///@}
  }
}
