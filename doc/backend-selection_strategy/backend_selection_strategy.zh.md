# 后端选择策略
## 背景知识
严格意义上说，`unrar`并不能算是自由软件（有UnRAR限制），于是我们在集成的7-Zip库中移除了其源码。

如果要解压`.rar`文件，还可以用`libarchive`，但是经过测试其性能不如`unrar`。

## 后端选择策略
- **非RAR文件**: `gxde::roller::core::SevenZipBackend` （集成的7-Zip）。
- **RAR文件，且系统上安装了`unrar`**: `gxde::roller::core::UnrarBackend` （系统`unrar`）。
- **RAR文件，但是系统上没有安装`unrar`**: `gxde::roller::core::LibArchiveBackend` (集成的`libarchive`)。
