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

#include <utility>

#include <QFileInfo>
#include <QStandardPaths>
#include <QStringList>

#include <absl/log/log.h>
#include <absl/strings/str_cat.h>

#include "src/archive_backend/unrar_backend/unrar_backend.h"

namespace gxde {
namespace roller {
namespace core {

// The constructor for unrar backend.
UnrarBackend::UnrarBackend(QString executable_path) {
  executable_path_ = std::move(executable_path);
  LOG(INFO) << "Unrar backend has been initialized.";
}

// Gets the path for the system unrar ELF.
QString UnrarBackend::FindSystemUnrar() {
  QString executable = QStandardPaths::findExecutable(QStringLiteral("unrar"));
  if (!executable.isEmpty()) {
    LOG(INFO) << absl::StrCat("QStandardpaths findExecutable hit!! ",
                              "System unrar path has been identified.");
    return executable;
  }

  // Manually retry with specified range if Qt findExecutable failed.
  static const QStringList kFallbackDirectories = {
      QStringLiteral("/usr/bin"),
      QStringLiteral("/usr/sbin"),
      QStringLiteral("/usr/local/bin"),
      QStringLiteral("/usr/local/sbin"),
      QStringLiteral("/bin"),
      QStringLiteral("/sbin"),
  };

  QString result_gen = QStandardPaths::findExecutable(QStringLiteral("unrar"),
                                                      kFallbackDirectories);
  if (result_gen.isEmpty()) {
    LOG(WARNING) << "Couldn't find system unrar executable.";
  } else {
    LOG(INFO) << absl::StrCat("QStandardpaths findExecutable manual run hit!!",
                              " System unrar path has been identified.");
  }

  return result_gen;
}

// Gets the type of the backend.
ArchiveBackendType UnrarBackend::GetType() const {
  return ArchiveBackendType::kUnrar;
}

// Gets the display name of the backend.
QString UnrarBackend::GetName() const {
  return QStringLiteral("unrar");
}

// Returns if the backend is available.
bool UnrarBackend::IsAvailable() const {
  bool result_gen = false;
  if (executable_path_.isEmpty()) {
    LOG(WARNING) << absl::StrCat("Unrar backend unavailable because system ",
                                 "unrar is NOT found.");
  } else {
    const QFileInfo executable_file_info(executable_path_);
    if (!executable_file_info.isFile()) {
      LOG(WARNING) << absl::StrCat("Unrar backend unavailable because system ",
                                   "unrar file detected is NOT a file.");
    } else if (!executable_file_info.isExecutable()) {
      LOG(WARNING) << absl::StrCat("Unrar backend unavailable because system ",
                                   "unrar file detected is NOT a executable.");
    } else {
      result_gen =  true;
    }
  }

  return result_gen;
}

// Gets the executable path of system unrar.
const QString& UnrarBackend::GetExecutablePath() const {
  return executable_path_;
}

}  // namespace core
}  // namespace roller
}  // namespace gxde
