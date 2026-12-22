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

#ifndef SRC_ARCHIVE_BACKEND_LIBARCHIVE_BACKEND_LIBARCHIVE_BACKEND_H_
#define SRC_ARCHIVE_BACKEND_LIBARCHIVE_BACKEND_LIBARCHIVE_BACKEND_H_

#include "src/archive_backend/archive_backend.h"

namespace gxde {
namespace roller {
namespace core {

// Fallback backend backed by the vendored libarchive, used for RAR archives
// when the system unrar executable is unavailable.
/**
 * @brief The backend that calls for internal libarchive handler.
 * @note For normal zip file handling, @c gxde::roller::core::SevenZipBackend
 *       is supposed to be used, and for @c .rar files, we suggest you to
 *       check if @c gxde::roller::core::Unrarbackend is available, and use
 *       this backend only as a fallback.
 */
class LibArchiveBackend final : public ArchiveBackend {
 public:
  /**
   * @brief The constructor of libarchive backend.
   */
  LibArchiveBackend();

  /**
   * @brief The destructor of libarchive backend.
   */
  ~LibArchiveBackend() override = default;

  /**
   * @brief Get the type of the current backend.
   * @return The type of the current backend.
   */
  ArchiveBackendType GetType() const override;

  /**
   * @brief Gets the display string of the current backend type.
   * @return The display string of the current backend type.
   */
  QString GetName() const override;

  /**
   * @brief Returns if the backend is available.
   * @return @c true if the backend is avaliable, @c false otherwise.
   */
  bool IsAvailable() const override;
};

}  // namespace core
}  // namespace roller
}  // namespace gxde

#endif  // SRC_ARCHIVE_BACKEND_LIBARCHIVE_BACKEND_LIBARCHIVE_BACKEND_H_
