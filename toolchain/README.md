# KC908 编译环境

在 Linux 的区分大小写文件系统解压源码。保留符号链接和执行权限。避免路径中的空格。参考环境为 Ubuntu 18.04.6 x86_64、PetaLinux 2016.2、arm-linux-gnueabihf GCC 4.9.2 和 Python 3.6 以上。

首次搭建环境请按[项目 README](../README.md) 安装主机依赖和 PetaLinux，再设置工具链路径。仅使用仓库随附文件时，完整升级包的构建目标为 `package-github`。

## 选择构建目标

| 命令 | 输入 | 产物 |
| --- | --- | --- |
| `make test` | Python 3、GNU Make | 离线检查 |
| `make test-sdk` | 主机 G++、Qt5 Widgets、moc、pkg-config | 模拟数据打包与解包比对 |
| `make apps`、`make verify` | ARM 工具链、随附或外部的 stage 和 libs | 两个 ARM 应用，verify 另校验参考摘要 |
| `make package-github VERSION=1.2.3` | ARM GCC/G++、主机工具和[随附依赖](inputs/README.md) | 完整升级包 `build/github/1.2.3/sdr_908.kc` |
| `make package-test` | 交叉工具链、打包工具和[随附依赖](inputs/README.md) | 编译内核、设备树、模块和应用，输出不可刷写的测试包 |
| `make board` | ARM 工具链、内核构建依赖、dtc | 内核、设备树、6 个内核内模块和 6 个独立模块 |
| `make VERSION=1.2.3` | 用户工程原有外部板级输入、升级密钥、打包环境 | 使用固定版本板级文件打包 |
| `make package-board VERSION=1.2.3` | 配套基础 initramfs、剩余外部输入、升级密钥、打包环境 | 新编板级文件和两个 ARM 应用一起打包 |

## 准备环境

主机需安装 GNU Make、GCC、G++、binutils、bc、Perl、常用 POSIX 工具和 Python 3。打包还需 Qt 5、pkg-config、moc、dtc 和匹配的 mkimage。使用匹配版本的 PetaLinux。示例中的路径按实际位置调整。

```sh
export KC908_PETALINUX=/opt/petalinux-v2016.2-final
export PATH="$KC908_PETALINUX/tools/linux-i386/petalinux/bin:$PATH"
export CROSS_COMPILE="$KC908_PETALINUX/tools/linux-i386/gcc-arm-linux-gnueabi/bin/arm-linux-gnueabihf-"
export JOBS=4
make test
make board
```

未设置 `KC908_INITRAMFS` 时，板级编译用于检查源码，生成的内核没有嵌入配套基础文件系统。切勿将它直接刷入设备。可通过 `DTC` 指定 dtc 可执行文件，默认先查找 PetaLinux 版本，再使用内核构建目录中的 dtc。

## 从仓库构建升级包

```sh
make test-sdk
make package-github VERSION=1.2.3
```

构建使用配套的 ARM GCC 和 G++，主机 Python 需要 ctypes 和 lzma。该目标直接校验并解压仓库内的三份依赖，自动选择基础 initramfs。它不使用外部板级输入、外部应用库或外部密钥文件。设备端使用 SDK 解包，主机在生成最终文件之前比对全部数据段。保留原厂引导，更新内核、应用、用户根文件系统及包内硬件固件。请先在有恢复条件的设备上核对兼容性。

## 离线测试打包

```sh
make package-test VERSION=0.0.1-test
```

这一目标仅用于流程测试。当前 SDK 不读取脚本指定的演示密钥文件，不能根据文件后缀认定包已隔离。请勿将 `.kc.test-only` 测试包刷入设备。

## 使用外部授权输入打包

以下是历史兼容入口，仍检查外部密钥路径。当前仓库 SDK 不从该路径读取密钥，不能用此变量更改打包配置。

```sh
export KC908_INPUTS="$HOME/kc908-deps/inputs"
export KC908_INITRAMFS="$HOME/kc908-deps/base.cpio"
export KC908_PACK_KEY_FILE="$HOME/kc908-private/upgrade.key"
make verify
make package-board VERSION=1.2.3
```

`KC908_INPUTS` 包含 `stage/` 和 `libs/`，也可单独设置 `KC908_STAGE`、`KC908_LIBS`。其余输入按 [输入清单](../user-test/inputs.sha256) 准备。源码打包在全新临时目录生成 kernel.bin、system.dtb 和 test-modules 下的 12 个模块，直接使用本次结果。这 14 项不再要求提供预制文件，其余固定摘要仍须匹配。运行时位流从工程 fpga 目录读取。

两种打包模式均输出 `build/<版本号>/sdr_908.kc`。请为不同测试使用不同版本号。相同版本会替换已有结果。`make doctor` 仅检查原有固定输入模式，不适用于缺少这 14 项的源码构建目录。

如已持有配套板级归档，传统流程也可设置 `KC908_BOARD_ARCHIVE`。单独构建 ARM 应用时，可同时指定 `KC908_STAGE` 与 `KC908_LIBS`，输入仍须通过 [ARM 清单](../user-test/arm-deps.sha256) 校验。

如需单独调用已编译的 SDK，在准备好输入文件的新目录运行 `pack_user_test --version 1.2.3 /path/to/image.ub`。默认生成完整包。加上 `--partial` 只打包系统镜像和两个应用。直接调用 SDK 不会执行完整构建脚本中的双语说明写入和逐段比对。

[根文件系统说明](../rootfs/README.md) 列出配套基础文件和构建边界。编译成功不能证明升级密钥匹配或仪器可启动。请在具备恢复条件的测试机上验证。
