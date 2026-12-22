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
 * The backend that calls for internal 7-Zip handler.
 */

#ifndef SRC_ARCHIVE_BACKEND_SEVEN_ZIP_BACKEND_SEVEN_ZIP_BACKEND_H_
#define SRC_ARCHIVE_BACKEND_SEVEN_ZIP_BACKEND_SEVEN_ZIP_BACKEND_H_

#include "src/archive_backend/archive_backend.h"

namespace gxde {
namespace roller {
namespace core {

/**
 * @brief The backend that calls for internal 7-Zip handler.
 * @note For the integrated 7-Zip integration, the non-free unrar parts has
 *       been removed. If you want to use the non-free unrar part, you
 *       should install unrar in your system yourself and call the
 *       @c gxde::roller::core::UnrarBackend.
 */
class SevenZipBackend final : public ArchiveBackend {
 public:
  /**
   * @brief The constructor for the 7-Zip backend.
   */
  explicit SevenZipBackend();

    /**
   * @brief The destructor for the 7-Zip backend.
   */
  ~SevenZipBackend();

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

#endif  // SRC_ARCHIVE_BACKEND_SEVEN_ZIP_BACKEND_SEVEN_ZIP_BACKEND_H_
