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
 * The auto-selecter strategy for archive backend.
 */

#ifndef SRC_ARCHIVE_BACKEND_ARCHIVE_BACKEND_FACTORY_ARCHIVE_BACKEND_FACTORY_H_
#define SRC_ARCHIVE_BACKEND_ARCHIVE_BACKEND_FACTORY_ARCHIVE_BACKEND_FACTORY_H_

#include <memory>

#include <QString>

#include "src/archive_backend/archive_backend.h"

namespace gxde {
namespace roller {
namespace core {

/**
 * @brief The strategy selector that selected backends for different archive
 *        files. Here are the strategies:
 *        - Non-RAR file: @c gxde::roller::core::SevenZipBackend.
 *        - RAR file, and non-free unrar is available on system:
 *            @c gxde::roller::core::UnrarBackend.
 *        - RAR file, and non-free unrar is NOT available on system:
 *            @c gxde::roller::core::LibArchiveBackend.
 * @note This is implemented via a simple factory. You may found corresponding
 *       concerete classes in the above class mentioned.
 */
class ArchiveBackendFactory {
 public:
  /**
   * @brief We prohibit you to call the constructor of this class because this
   *        is a factory class. You shall call the @c Create() function
   *        instead.
   */
  ArchiveBackendFactory() = delete;

  /**
   * @brief Creates the backend selected for the archive file.
   * @param archive_path (QString) The path for the archive file.
   * @return A unique pointer to the backend selected for the archive file.
   */
  static std::unique_ptr<ArchiveBackend> Create(const QString& archive_path);

  /**
   * @brief Gets the type of the backend selected for the archive file.
   * @param archive_path (QString) The path for the archive file.
   * @return The type of the backend selected for the archive file.
   */
  static ArchiveBackendType SelectBackendType(const QString& archive_path);

  /**
   * @brief Returns if the file is a RAR archive.
   * @param archive_path (QString) The path for the archive file.
   * @return @c true if the file is a RAR archive, @c false otherwise.
   * @note Checks the RAR4 and RAR5 magic signatures first, then falls back
   *       to the @c .rar suffix if the file cannot be inspected.
   */
  static bool IsRarArchive(const QString& archive_path);
};

}  // namespace core
}  // namespace roller
}  // namespace gxde

#endif  // SRC_ARCHIVE_BACKEND_ARCHIVE_BACKEND_FACTORY_ARCHIVE_BACKEND_FACTORY_H_
