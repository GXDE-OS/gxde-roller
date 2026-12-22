# Backend Selection Strategy
## Background
`unrar` is non-free, so we excluded its source code from our vendored 7-Zip library.

Additionally, one may use `libarchive` to handle `.rar` file, but the performance may be wrose
than the non-free `unrar`.

## Actual Strategy Selected
- **Non-RAR file**: `gxde::roller::core::SevenZipBackend` (Vendored 7-Zip).
- **RAR file, and non-free unrar is available on system**: `gxde::roller::core::UnrarBackend` 
(System `unrar`).
- **RAR file, and non-free unrar is NOT available on system**:
`gxde::roller::core::LibArchiveBackend` (Vendored `libarchive`).
