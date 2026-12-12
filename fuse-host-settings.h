/* fuse-host-settings.h: runtime settings source interface
   Copyright (c) 2026 Fredrick Meunier

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License along
   with this program; if not, write to the Free Software Foundation, Inc.,
   51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
*/

#ifndef FUSE_HOST_SETTINGS_H
#define FUSE_HOST_SETTINGS_H

#include "fuse-host.h"
#include "settings.h"

/* Prepare from an initialized record, copied before machine initialization.
   No settings file, command line or legacy UI initialization is performed.
   Startup media paths, communication endpoints and debugger commands are
   rejected before consuming the preparation attempt. Attach media explicitly
   after preparation. CLI help/version and internal-test flags are ignored.
   The ROM provider receives the configured ROM names. */
fuse_init_result fuse_host_prepare_settings(
  const settings_info *settings, const fuse_host_resources *resources );

/* As above, with the same diagnostic contract as
   fuse_host_config_set_diagnostics(). NULL notify selects the original
   behaviour. Validation precedes registration and does not consume the attempt.
   Once accepted, the callback is active before core initialization through
   cleanup. Keep notify and its borrowed context valid until fuse_shutdown()
   returns, or until this call returns FUSE_INIT_FAILED (no retry).
   On the owner thread, copy borrowed messages before returning; do not block,
   pump events or reenter Fuse. Notifications do not replace results or decisions. */
fuse_init_result fuse_host_prepare_settings_with_diagnostics(
  const settings_info *settings, const fuse_host_resources *resources,
  fuse_host_diagnostic_fn notify, void *context );

/* Matching generated settings.h required. Free the owned copy with the
   function below. Runtime emulator options may change; startup fields and
   adapter-owned presentation and persistence fields must remain unchanged. */
fuse_host_operation_result fuse_host_copy_settings( settings_info **copy );
void fuse_host_free_settings( settings_info *copy );
/* NEEDS_RESET leaves settings unchanged. Resubmit with allow_reset = 1.
   Changed printer filenames finalize/close the old output and open the new one;
   NULL disables, empty paths are invalid. Unchanged paths do not reopen.
   Text appends; graphics appends to compatible Fuse PBM, otherwise overwrites.
   Printer open/header/seek failure returns MEDIA_ERROR after applying the batch,
   leaving that output disabled, the new settings retained and the engine usable.
   Legacy finalization does not report prior write/close errors. */
fuse_host_operation_result fuse_host_apply_settings(
  const settings_info *candidate, int allow_reset );

#endif
