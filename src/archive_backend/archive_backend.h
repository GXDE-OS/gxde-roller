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
 * Shared backend header for archive managers.
 */

#ifndef SRC_ARCHIVE_BACKEND_ARCHIVE_BACKEND_H_
#define SRC_ARCHIVE_BACKEND_ARCHIVE_BACKEND_H_

#include <QString>

namespace gxde {
namespace roller {
namespace core {

/**
 * @brief The type of the backend used for archive manager in use.
 */
enum class ArchiveBackendType {
  kSevenZip,
  kUnrar,
  kLibArchive,
};

/**
 * @brief The abstract strategy for archive backend.
 *
 * @note This is a simple factory. Their corresponding contrete backends are
 *       created separately.
 */
class ArchiveBackend {
 public:
  virtual ~ArchiveBackend() = default;

  virtual ArchiveBackendType GetType() const = 0;
  virtual QString GetName() const = 0;
  virtual bool IsAvailable() const = 0;
};

}  // namespace core
}  // namespace roller
}  // namespace gxde

#endif  // SRC_ARCHIVE_BACKEND_ARCHIVE_BACKEND_H_
