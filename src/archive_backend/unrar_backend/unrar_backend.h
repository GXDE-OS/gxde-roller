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
 * The backend that calls for external (non-free) unrar.
 */

#ifndef SRC_ARCHIVE_BACKEND_UNRAR_BACKEND_UNRAR_BACKEND_H_
#define SRC_ARCHIVE_BACKEND_UNRAR_BACKEND_UNRAR_BACKEND_H_

#include <QString>

#include "src/archive_backend/archive_backend.h"

namespace gxde {
namespace roller {
namespace core {

/**
 * @brief Backend that invokes the system's non-free unrar executable (if
 *        installed).
 */
class UnrarBackend final : public ArchiveBackend {
 public:
  /**
   * @brief The constructor for unrar backend.
   * @param executable_path (QString) The executable path for @c unrar.
   */
  explicit UnrarBackend(QString executable_path);

  /**
   * @brief The default destructor for unrar backend.
   */
  ~UnrarBackend() override = default;

  /**
   * @brief Gets the path for the system @c unrar ELF.
   * @return The path for the system @c unrar executable, or an empty string if
   *         not found.
   */
  static QString FindSystemUnrar();

  /**
   * @brief Gets the type of the backend.
   * @return The type of the backend.
   */
  ArchiveBackendType GetType() const override;

  /**
   * @brief Gets the display name of the backend.
   * @return The display name of the backend.
   */
  QString GetName() const override;

  /**
   * @brief Returns if the backend is available.
   * @return @c true if the backend is avaliable, @c false otherwise.
   */
  bool IsAvailable() const override;

  /**
   * @brief Gets the executable path of system unrar.
   * @return The executable path of system unrar.
   */
  const QString& GetExecutablePath() const;

 private:
 /**
  * @brief The executable path of system unrar.
  */
  QString executable_path_;
};

}  // namespace core
}  // namespace roller
}  // namespace gxde

#endif  // SRC_ARCHIVE_BACKEND_UNRAR_BACKEND_UNRAR_BACKEND_H_
