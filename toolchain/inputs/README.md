# KC908 离线开发依赖

本目录提供完整升级包和离线测试共用的 ARM 依赖、文件系统与硬件固件。主机上的 Linux、PetaLinux、编译器、Qt 和其他工具请按[编译环境](../README.md)准备。所有构建都在本地完成。

| 归档 | 内容 | 核验依据 |
| --- | --- | --- |
| arm-target.tar.xz | stage 和 libs 共 1,206 项 ARM 目标头文件和库 | [ARM 清单](../../user-test/arm-deps.sha256) |
| rootfs-dev.tar.xz | base.cpio、rootfs.prefix、init 和 etc/init.d/update_rootfs.sh | [开发版清单](base.sha256) |
| hardware.tar.xz | 冷启动加密位流和两份 MCU 固件 | [硬件固件使用与再分发条件](HARDWARE-LICENSE.md) |

安装并配置工具链后，在工程根目录生成完整升级包。构建脚本会自动校验、解压以上归档。

```bash
make test
make test-sdk
make package-github VERSION=1.0.11-rc1
```

输出为 `build/github/1.0.11-rc1/sdr_908.kc`。完整流程见[项目 README](../../README.md)。`make package-test` 生成的 `.kc.test-only` 仅供离线测试，请勿改名刷写。

## 分发范围

三份硬件固件适用本目录的独立授权。其他第三方组件及库保留各自原许可和声明。归档不包含 FPGA 设计工程、启动加密密钥或量产升级密钥。硬件和系统二进制不属于本项目自有应用的 AGPL 授权范围。转发时请保留适用声明并遵守各组件的分发条件。
