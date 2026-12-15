/*
 *  Copyright (C) 2005-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "../../AddonBase.h"
#include "../../c-api/addon-instance/pvr/pvr_menu_hook.h"

//¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯
// "C++" Definitions group 7 - Menu hook
#ifdef __cplusplus

namespace oryti
{
namespace addon
{

//==============================================================================
/// @defgroup cpp_oryti_addon_pvr_Defs_Menuhook_PVRMenuhook class PVRMenuhook
/// @ingroup cpp_oryti_addon_pvr_Defs_Menuhook
/// @brief **Context menu hook**\n
/// Menu hooks that are available in the context menus while playing a stream via this add-on.
/// And in the Live TV settings dialog.
///
/// Possible menu's given to Oryti.
///
/// This can be becomes used on this, if @ref oryti::addon::CInstancePVRClient::AddMenuHook()
/// was set to related type:
/// - @ref oryti::addon::CInstancePVRClient::CallSettingsMenuHook()
/// - @ref oryti::addon::CInstancePVRClient::CallChannelMenuHook()
/// - @ref oryti::addon::CInstancePVRClient::CallEPGMenuHook()
/// - @ref oryti::addon::CInstancePVRClient::CallRecordingMenuHook()
/// - @ref oryti::addon::CInstancePVRClient::CallTimerMenuHook()
///
/// ----------------------------------------------------------------------------
///
/// @copydetails cpp_oryti_addon_pvr_Defs_Menuhook_PVRMenuhook_Help
///
///@{
class PVRMenuhook : public CStructHdl<PVRMenuhook, PVR_MENUHOOK>
{
  friend class CInstancePVRClient;

public:
  /// @addtogroup cpp_oryti_addon_pvr_Defs_Menuhook_PVRMenuhook
  /// @brief Optional class constructor with value set.
  ///
  /// @param[in] hookId This hook's identifier
  /// @param[in] localizedStringId Localized string identifier
  /// @param[in] category Category of menu hook, defined with @ref PVR_MENUHOOK_CAT
  ///
  ///
  /// --------------------------------------------------------------------------
  ///
  /// Example:
  /// ~~~~~~~~~~~~~{.cpp}
  /// AddMenuHook(oryti::addon::PVRMenuhook(1, 30001, PVR_MENUHOOK_CHANNEL));
  /// ~~~~~~~~~~~~~
  ///
  PVRMenuhook(unsigned int hookId, unsigned int localizedStringId, PVR_MENUHOOK_CAT category)
  {
    m_cStructure->iHookId = hookId;
    m_cStructure->iLocalizedStringId = localizedStringId;
    m_cStructure->category = category;
  }

  /*! \cond PRIVATE */
  PVRMenuhook()
  {
    m_cStructure->iHookId = 0;
    m_cStructure->iLocalizedStringId = 0;
    m_cStructure->category = PVR_MENUHOOK_UNKNOWN;
  }
  PVRMenuhook(const PVRMenuhook& data) : CStructHdl(data) {}
  /*! \endcond */

  /// @defgroup cpp_oryti_addon_pvr_Defs_Menuhook_PVRMenuhook_Help Value Help
  /// @ingroup cpp_oryti_addon_pvr_Defs_Menuhook_PVRMenuhook
  ///
  /// <b>The following table contains values that can be set with @ref cpp_oryti_addon_pvr_Defs_Menuhook_PVRMenuhook :</b>
  /// | Name | Type | Set call | Get call | Usage
  /// |------|------|----------|----------|-----------
  /// | **This hook's identifier** | `unsigned int` | @ref PVRMenuhook::SetHookId "SetHookId" | @ref PVRMenuhook::GetHookId "GetHookId" | *required to set*
  /// | **Localized string Identifier** | `unsigned int` | @ref PVRMenuhook::SetLocalizedStringId "SetLocalizedStringId" | @ref PVRMenuhook::GetLocalizedStringId "GetLocalizedStringId" | *required to set*
  /// | **Category of menu hook** | @ref PVR_MENUHOOK_CAT | @ref PVRMenuhook::SetCategory "SetCategory" | @ref PVRMenuhook::GetCategory "GetCategory" | *required to set*

  /// @addtogroup cpp_oryti_addon_pvr_Defs_Menuhook_PVRMenuhook
  ///@{

  /// @brief **required**\n
  /// This hook's identifier.
  void SetHookId(unsigned int hookId) { m_cStructure->iHookId = hookId; }

  /// @brief To get with @ref SetHookId() changed values.
  unsigned int GetHookId() const { return m_cStructure->iHookId; }

  /// @brief **required**\n
  /// The id of the label for this hook in @ref oryti::GetLocalizedString().
  void SetLocalizedStringId(unsigned int localizedStringId)
  {
    m_cStructure->iLocalizedStringId = localizedStringId;
  }

  /// @brief To get with @ref SetLocalizedStringId() changed values.
  unsigned int GetLocalizedStringId() const { return m_cStructure->iLocalizedStringId; }

  /// @brief **required**\n
  /// Category of menu hook.
  void SetCategory(PVR_MENUHOOK_CAT category) { m_cStructure->category = category; }

  /// @brief To get with @ref SetCategory() changed values.
  PVR_MENUHOOK_CAT GetCategory() const { return m_cStructure->category; }
  ///@}

private:
  PVRMenuhook(const PVR_MENUHOOK* data) : CStructHdl(data) {}
  PVRMenuhook(PVR_MENUHOOK* data) : CStructHdl(data) {}
};
///@}
//------------------------------------------------------------------------------

} /* namespace addon */
} /* namespace oryti */

#endif /* __cplusplus */
