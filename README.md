# KC908

本仓库包含 KC908 测量程序、Linux 内核、驱动、设备树、文件系统、FPGA 位流、MCU 固件和升级包 SDK。装好编译工具后，可直接从仓库生成完整的 `sdr_908.kc`，无需另行准备板级包、Vivado 工程或独立密钥文件。

使用 [`3bd201f5`](https://github.com/kccd/kc908/commit/3bd201f53c65cb618481afc6095481e4542c34db) 构建的 `1.0.11-rc1` 完整包已在 KC908 上升级成功。其他硬件批次和连续升级仍需单独验证。

[编译工具与其他构建目标](toolchain/README.md) · [仓库随附依赖](toolchain/inputs/README.md) · [板级验证](toolchain/BOARD.md) · [根文件系统](rootfs/README.md) · [位流许可](fpga/LICENSE.md)

## 编译环境与完整升级包

以下步骤使用 Bash。请在 Linux 区分大小写、支持符号链接和执行权限的文件系统中操作，例如虚拟机内的 ext4。内核中有仅大小写不同的文件名。源码、工具链和临时目录的路径请避开空格。

### 1. 准备 Linux 主机

下表记录了成功构建 `1.0.11-rc1` 的环境，便于复现。

| 项目 | 实测版本 |
|---|---|
| Linux 主机 | Ubuntu 18.04.6 LTS，x86_64 |
| 主机编译工具 | GCC/G++ 7、GNU Make 4.1、Python 3.6.9、Qt 5.9.5 |
| 交叉编译工具 | PetaLinux 2016.2 自带的 `arm-linux-gnueabihf` GCC/G++ 4.9.2 |
| 镜像工具 | PetaLinux 自带的 dtc 1.4.1 和 mkimage 2016.01 |

建议将这套旧版工具链装在独立的编译虚拟机中。以下命令适用于已配置软件源的 Ubuntu 18.04。

```bash
sudo apt-get update
sudo apt-get install -y \
  git ca-certificates build-essential bc flex bison gawk perl \
  python python3 pkg-config qtbase5-dev qtbase5-dev-tools qtchooser \
  zlib1g-dev libncurses5-dev libssl-dev libselinux1 \
  libc6-i386 lib32stdc++6 lib32z1 lib32ncurses5 lib32tinfo5 \
  cpio rsync xz-utils unzip file tofrodos iproute2 diffstat chrpath socat
```

### 2. 安装 PetaLinux 2016.2

已有可用的 PetaLinux 2016.2 时，直接进入第 3 步。首次安装请从 [AMD/Xilinx 下载入口](https://www.amd.com/en/support/downloads/adaptive-socs-and-fpgas/embedded-software.html) 或已有的授权安装介质取得 `petalinux-v2016.2-final-installer.run`。仓库不含安装器。

先用 `readlink -f /bin/sh` 检查默认 Shell。参考编译机使用 `/bin/bash`。如果显示 `dash`，请先按 PetaLinux 的主机要求配置编译环境。详见 [官方安装指南 UG1144 v2016.2，第 10–14 页](https://docs.amd.com/api/khub/documents/k1Xtgp83OJVCcKYWQxL1xQ/content#page=10)。

在安装器所在目录，以普通用户执行以下命令并按提示接受许可。2016.2 版安装器会在指定的父目录下创建 `petalinux-v2016.2-final`。

```bash
mkdir -p "$HOME/opt"
chmod +x ./petalinux-v2016.2-final-installer.run
./petalinux-v2016.2-final-installer.run "$HOME/opt"
```

### 3. 配置工具链并检查版本

在同一个终端里执行后续步骤。每次新开终端需要重新导出环境变量。若工具链已安装在 `/opt/petalinux-v2016.2-final`，将第一行改为 `export KC908_PETALINUX=/opt/petalinux-v2016.2-final`。

```bash
export KC908_PETALINUX="$HOME/opt/petalinux-v2016.2-final"
export PATH="$KC908_PETALINUX/tools/linux-i386/petalinux/bin:$PATH"
export CROSS_COMPILE="$KC908_PETALINUX/tools/linux-i386/gcc-arm-linux-gnueabi/bin/arm-linux-gnueabihf-"
export QT_SELECT=qt5
export JOBS=4

python3 -c 'import ctypes, lzma, sys; print(sys.version)'
"${CROSS_COMPILE}gcc" -dumpmachine
"${CROSS_COMPILE}g++" -dumpversion
"${CROSS_COMPILE}strip" --version | head -n 1
pkg-config --modversion Qt5Widgets
moc -v
dtc -v
"$KC908_PETALINUX/tools/linux-i386/petalinux/bin/unexport/mkimage" -V
```

确认 Python 版本至少为 3.6 且导入模块无报错，目标架构为 `arm-linux-gnueabihf`，Qt Widgets 和 moc 均为 5.x。若某个命令找不到，先检查安装目录。`CROSS_COMPILE` 末尾的连字符需要保留。内存有限时可以调低 `JOBS`。

### 4. 克隆源码并运行测试

进入用于存放源码的目录后执行以下命令。如果已经克隆过项目，可直接在仓库根目录从 `git rev-parse` 这行开始。

```bash
git clone https://github.com/kccd/kc908.git
cd kc908
git rev-parse --short HEAD
make test
make test-sdk
```

`make test` 检查依赖归档、文件摘要和构建逻辑。`make test-sdk` 使用模拟数据验证打包、版本号和解包比对。两项通过后，在仓库根目录继续。直接构建完整包时无需先运行 `make apps`、`make board` 或 `make doctor`。

### 5. 生成并检查完整的 .kc 升级包

```bash
make package-github VERSION=1.0.11-rc1 &&
  sha256sum build/github/1.0.11-rc1/sdr_908.kc
```

**输出文件为 `build/github/1.0.11-rc1/sdr_908.kc`。** 自定义版本时请同步替换命令中的版本号和输出路径。`VERSION` 仅设置升级包版本，内核版本仍为 `4.4.0-xilinx`。

构建会自动校验和解压 [ARM 依赖、文件系统及硬件固件](toolchain/inputs/README.md)，编译内核、设备树、12 个驱动模块和两个 ARM 应用。打包后，主机用设备端适配代码解包并逐项比对七个数据段。成功时日志末尾会出现 `Verified all seven SDK payloads against the build inputs` 和 `Built KC908`，随后上面的命令打印 SHA-256。

同一版本再次构建成功会替换旧包。若构建失败，目录里可能仍有上次的文件，请以本次命令成功退出为准。更换编译环境或构建时间可能改变摘要。

> **升级前请备份。** 完整包会重建用户根文件系统，保留原厂 FSBL 和 U-Boot。构建不会自动写卡或烧录。SDK 的共享值已公开，不能用来确认发布者身份。使用他人提供的文件时，请通过可信渠道核对来源和摘要。
>
> `make package-test` 只生成 `.kc.test-only` 离线测试文件，不能代替完整包，请勿改名刷写。`make VERSION=...` 和 `make package-board` 属于需要额外输入的传统流程。

### 可选：打包自定义 FPGA 和 MCU 固件

把已编译好的 `kc908_test.bit.bin`（Shift+2 明文位流）、`rtthread.bin`（电源管理 MCU）、`HX9580_RBDrive.bin`（射频板 MCU）中的一份或多份放入 [custom-firmware/](custom-firmware/README.md)。在仓库根目录运行以下命令。

```bash
make package-github VERSION=1.0.12-test CUSTOM_FIRMWARE=1 &&
  sha256sum build/github-custom/1.0.12-test/sdr_908.kc
```

仅本次命令显式启用的替换生效。未提供的部件使用随附固件。常规构建忽略该目录。原厂加密冷启动位流、FSBL、U-Boot 和采集故障自动恢复所用的明文位流均保持原有来源。自定义包会在升级说明中标注非官方版本及所选部件。

**MCU 在升级时写入，重启无法撤销。** 构建成功仅说明文件通过打包检查，硬件适配仍需单独验证。请先阅读[输入格式、限制与恢复说明](custom-firmware/README.md)。

### 版本号和升级说明

版本号以数字开头，支持英文字母、数字及分隔符 `.`、`-`、`_`、`+`。分隔符不能相邻或结尾。可带一个 `v` 或 `V` 前缀，打包前会去掉，剩余部分最长 23 个 ASCII 字符。建议直接使用不带前缀的版本号，例如 `1.2.3`。

常规包升级说明默认留空。可按需编辑 `user-test/notice.zh` 与 `user-test/notice.en`，每种语言限 511 个 UTF-8 字节。

## 目录

| 目录 | 内容 |
|---|---|
| [components](components/) | 公开版 kcsdr_system 和 kcsdr_ui，含 Noto Sans CJK SC 生成的 24 个字形页 |
| [linux](linux/) | Linux 4.4.0-xilinx 源码及 KC908 配置 |
| [drivers](drivers/) | 六个 KC908 独立驱动的源码和 Kbuild 文件 |
| [device-tree](device-tree/) | 设备树入口及五个包含文件 |
| [rootfs](rootfs/) | 根文件系统配置与外部输入说明 |
| [toolchain](toolchain/) | 工具链、离线开发依赖和构建说明 |
| [fpga](fpga/) | 两份 FPGA 位流及独立许可 |
| [sdk](sdk/) | Qt 5 打包工具和设备端共用的编解码实现 |
| [user-test](user-test/) | 离线测试、应用和板级构建、运行时换载及打包工具 |

## 其他构建方式

只编译两个 ARM 应用可运行 `make apps`。`make verify` 会重新编译参考应用并比对 SHA-256。完整升级包使用配套的设备端 SDK，系统程序的摘要会与参考版本不同。

`make board` 用于单独检查内核、设备树和驱动的编译。传统板级输入、`make doctor` 和 `make package-board` 的用法见[编译工具说明](toolchain/README.md)。

## 字体

公开版使用 Noto Sans CJK SC Regular 2.004 重新生成的 KC908 位图字形，已包含 24 个字形页，其中接收机中栏使用独立的 20 像素字形页。正常编译无需另装字体。重新生成时需 Python、Pillow 9.1 或更高版本和 fontTools，字体文件可从 [Noto CJK 上游](https://github.com/notofonts/noto-cjk/blob/Sans2.004/Sans/OTF/SimplifiedChinese/NotoSansCJKsc-Regular.otf) 取得。

```sh
python3 user-test/fonts/generate.py /path/to/NotoSansCJKsc-Regular.otf
```

## 授权范围

用户程序、SDK 和 `user-test` 工具中的自有软件，按 [GNU Affero General Public License 第 3 版](LICENSE)（`AGPL-3.0-only`）发布。分发修改版时请保留相应声明并遵守源代码提供义务。修改后的程序如支持远程网络交互，须按照第 13 条向与其远程交互的用户显著提供相应源码获取方式。

### FPGA 和 MCU 固件

两份 [FPGA 位流](fpga/LICENSE.md)及依赖包中的[加密冷启动位流和两份 MCU 固件](toolchain/inputs/HARDWARE-LICENSE.md)分别适用独立的硬件许可。目标设备仍限 KC908。允许逆向工程、反编译、修改、单独发布和镜像，也可随 KC908 固件、源码或设备分发原版和修改版。

原版固件仅允许免费分发，不得直接或变相收费。对固件功能、逻辑或性能作出实质性修改的版本，允许免费或收费分发。修改版应明确标识为非官方版本，不得冒充官方固件。

硬件许可允许仅分发二进制修改版。鼓励自愿开源自行创作的代码和分享补丁。硬件许可不改变应用程序、SDK、构建工具及其他软件的源码义务。原厂 FPGA、MCU 工程和密钥不在上述硬件许可授权范围内。

原版摘要用于识别官方文件。构建工具仍校验仓库随附文件的完整性。替换明文位流和 MCU 固件请使用[自定义输入目录](custom-firmware/README.md)，无需改动原版文件或校验清单。

### 内核与第三方组件

Linux 内核遵循 [linux/COPYING](linux/COPYING) 和源码声明。独立驱动按各文件中的 GPL 声明处理。第三方代码、目标库、字体、设备树和系统组件保留各自许可，见[第三方声明](THIRD_PARTY.md)。
