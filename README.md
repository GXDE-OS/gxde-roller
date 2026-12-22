# GXDE Roller
## Introduction
GXDE roller is the compressed file handler for GXDE OS & FlakeShell, aiming to provide lightweight 
unzipping experience for Linux.

## Tech Stack
GXDE Roller is bulit with:
- Vendored part: 
  - **7-Zip (w/o the unfree `unrar` part)**: https://github.com/ip7z/7zip.git.
  - **LibArchive**: https://github.com/libarchive/libarchive.git.
  - **Abseil**: https://github.com/abseil/abseil-cpp.git.
- External building dependencies:
  - **GXDE Bernese**: https://github.com/GXDE-OS/gxde-bernese.
  - **GXTK7**: https://github.com/GXDE-OS/GXTK7.
- External runtime dependencie(s):
  - **Unrar**: https://packages.debian.org/trixie/unrar. (OPTIONAL, for better RAR file handling).

## License
GXDE Roller is licensed under [GNU GENERAL PUBLIC LICENSE Version 3](./COPYING). You may obtain a 
copy of the license under the `COPYING` section.

For licenses of all vendored third-party libraries, please refer to 
[lib/README.md](./lib/README.md).
