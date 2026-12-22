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

#include <array>
#include <cstring>
#include <memory>
#include <utility>

#include <QByteArray>
#include <QFile>
#include <QString>

#include <absl/log/log.h>

#include "src/archive_backend/archive_backend_factory/archive_backend_factory.h"
#include "src/archive_backend/libarchive_backend/libarchive_backend.h"
#include "src/archive_backend/seven_zip_backend/seven_zip_backend.h"
#include "src/archive_backend/unrar_backend/unrar_backend.h"

namespace gxde {
namespace roller {
namespace core {
namespace {

/**
 * @brief The magic word for RAR4 file.
 */
constexpr std::array<char, 7> kRar4Magic = {
'R',  'a',  'r', '!', 0x1a, 0x07, 0x00
};

/**
 * @brief The magic word for RAR5 file.
 */
constexpr std::array<char, 8> kRar5Magic = {
'R',  'a',  'r',  '!', 0x1a, 0x07, 0x01, 0x00
};

/**
 * @brief The backend selection information.
 */
struct BackendSelection {
  ArchiveBackendType type;
  QString unrar_executable;
};

/**
 * @brief Gets the backend according to the file.
 *
 * @param archive_path The path for the archive file.
 * @return The backend selected according to the file.
 */
BackendSelection ResolveBackend(const QString& archive_path) {
  if (!ArchiveBackendFactory::IsRarArchive(archive_path)) {
    return { ArchiveBackendType::kSevenZip, QString() };
  }

  QString unrar_executable = UnrarBackend::FindSystemUnrar();
  if (!unrar_executable.isEmpty()) {
    return { ArchiveBackendType::kUnrar, std::move(unrar_executable) };
  }

  return { ArchiveBackendType::kLibArchive, QString() };
}

}  // namespace

// Creates the backend selected for the archive file.
std::unique_ptr<ArchiveBackend> ArchiveBackendFactory::Create(
    const QString& archive_path) {
  BackendSelection selection = ResolveBackend(archive_path);
  switch (selection.type) {
    case ArchiveBackendType::kSevenZip:
      LOG(INFO) << "Selecting bundled 7-Zip backend for archive: "
                << archive_path.toStdString();
      return std::make_unique<SevenZipBackend>();

    case ArchiveBackendType::kUnrar:
      LOG(INFO) << "Selecting system unrar backend ("
                << selection.unrar_executable.toStdString()
                << ") for RAR archive: " << archive_path.toStdString();
      return std::make_unique<UnrarBackend>(
          std::move(selection.unrar_executable));

    case ArchiveBackendType::kLibArchive:
      LOG(WARNING) << "System unrar is unavailable; falling back to bundled "
                      "libarchive backend for RAR archive: "
                   << archive_path.toStdString();
      return std::make_unique<LibArchiveBackend>();
  }

  return nullptr;
}

// Gets the type of the backend selected for the archive file.
ArchiveBackendType ArchiveBackendFactory::SelectBackendType(
    const QString& archive_path) {
  return ResolveBackend(archive_path).type;
}

// Returns if the file is a RAR archive.
bool ArchiveBackendFactory::IsRarArchive(const QString& archive_path) {
  if (archive_path.isEmpty()) {
    return false;
  }

  QFile file(archive_path);
  if (file.open(QIODevice::ReadOnly)) {
    const QByteArray header = file.read(8);
    if (header.size() >= static_cast<qsizetype>(kRar4Magic.size())) {
      if (std::memcmp(header.constData(), kRar4Magic.data(),
                      kRar4Magic.size()) == 0) {
        return true;
      }
      if (header.size() >= static_cast<qsizetype>(kRar5Magic.size()) &&
          std::memcmp(header.constData(), kRar5Magic.data(),
                      kRar5Magic.size()) == 0) {
        return true;
      }
      return false;
    }
  }

  // Fall back to the suffix when the file cannot be inspected, such as a path
  // that does not exist yet.
  return archive_path.endsWith(QStringLiteral(".rar"), Qt::CaseInsensitive);
}

}  // namespace core
}  // namespace roller
}  // namespace gxde
