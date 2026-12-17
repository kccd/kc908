# KC908 离线开发依赖

本目录提供完整升级包和离线测试共用的 ARM 依赖、文件系统与硬件固件。主机上的 Linux、PetaLinux、编译器、Qt 和其他工具请按[编译环境](../README.md)准备。所有构建都在本地完成。

| 归档 | 内容 | 核验依据 |
| --- | --- | --- |
| arm-target.tar.xz | stage 和 libs 共 1,206 项 ARM 目标头文件和库 | [ARM 清单](../../user-test/arm-deps.sha256) |
| rootfs-dev.tar.xz | base.cpio、rootfs.prefix、init 和 etc/init.d/update_rootfs.sh | [开发版清单](base.sha256) |
| hardware.tar.xz | 冷启动加密位流和两份 MCU 固件 | [KC908 硬件固件许可](HARDWARE-LICENSE.md) |

安装并配置工具链后，在工程根目录生成完整升级包。构建脚本会自动校验、解压以上归档。

```bash
make test
make test-sdk
make package-github VERSION=1.0.11-rc1
```

输出为 `build/github/1.0.11-rc1/sdr_908.kc`。完整流程见[项目 README](../../README.md)。`make package-test` 生成的 `.kc.test-only` 仅供离线测试，请勿改名刷写。

## 分发范围

`hardware.tar.xz` 中的加密冷启动位流和两份 MCU 固件适用 [KC908 硬件固件许可](HARDWARE-LICENSE.md)。目标设备仅限 KC908。允许反编译、修改、单独分发或随其他文件分发原版和修改版。

原版固件仅允许免费分发，不得直接或变相收费。对固件功能、逻辑或性能作出实质性修改的版本，允许免费或收费分发。修改版应明确标识为非官方版本，不得冒充官方固件。可只分发二进制文件，鼓励自愿开源。

许可文件中的摘要用于识别原版。现有构建流程仍校验归档及文件摘要。`arm-target.tar.xz`、`rootfs-dev.tar.xz` 和第三方组件按各自许可处理，不适用上述硬件许可。另两份 FPGA 位流见 [FPGA 位流许可](../../fpga/LICENSE.md)。
