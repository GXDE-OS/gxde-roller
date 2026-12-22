/*
 * Copyright (C) 2026 CharOfString <root@charofstring.cc>
 *
 * This program is free software: you can redistribute it and/or modify it under
 * the terms of the GNU General Public License as published by the Free Software
 * Foundation, either version 3 of the License, or (at your option) any later
 * version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU General Public License for more
 * details.
 *
 * You should have received a copy of the GNU General Public License along with
 * this program. If not, see <https://www.gnu.org/licenses/>.
 * ----------------------------------------------------------------------------
 * The backend that calls for internal libarchive handler.
 */

#include <absl/log/log.h>

#include "src/archive_backend/libarchive_backend/libarchive_backend.h"

namespace gxde {
namespace roller {
namespace core {

// The constructor for the libarchive backend.
LibArchiveBackend::LibArchiveBackend() {
  LOG(INFO) << "LibArchive backend has been initialized!";
}

// The destructor for the libarchive backend.
LibArchiveBackend::~LibArchiveBackend() {
  LOG(INFO) << "LibArchive backend has been destructed.";
}

// Get the type of the current backend.
ArchiveBackendType LibArchiveBackend::GetType() const {
  return ArchiveBackendType::kLibArchive;
}

// Gets the display string of the current backend type.
QString LibArchiveBackend::GetName() const {
  return QStringLiteral("libarchive");
}

// Returns if the backend is available.
bool LibArchiveBackend::IsAvailable() const {
  return true;
}

}  // namespace core
}  // namespace roller
}  // namespace gxde
