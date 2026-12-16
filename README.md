# KC908

本工程包括基于开放字体的 KC908 用户程序、Linux 内核、板级驱动与设备树、根文件系统配置、使用外部密钥的打包 SDK 和构建工具。

**请在 Linux 的区分大小写文件系统中克隆或解压。** 内核包含大小写不同的同名文件及符号链接。克隆或解压后进入 `kc908/` 目录，运行 `make test`。准备交叉工具链后可运行 `make board`。仓库包含 [ARM 依赖、清理版文件系统和硬件固件](toolchain/inputs/README.md)，可离线验证从编译到打包的流程。**仅供测试，不能直接刷写。**

[编译环境与打包步骤](toolchain/README.md) · [板级验证说明](toolchain/BOARD.md) · [根文件系统](rootfs/README.md) · [位流许可](fpga/LICENSE.md)

## 目录

| 目录 | 内容 |
|---|---|
| [components](components/) | 公开版 kcsdr_system 和 kcsdr_ui，含 Noto Sans CJK SC 生成的 24 个字形页 |
| [linux](linux/) | Linux 4.4.0-xilinx 源码及 KC908 配置 |
| [drivers](drivers/) | 六个 KC908 独立驱动的源码和 Kbuild 文件 |
| [device-tree](device-tree/) | 设备树入口及五个包含文件 |
| [rootfs](rootfs/) | 根文件系统配置与外部输入说明 |
| [toolchain](toolchain/) | 工具链、离线开发依赖和构建说明 |
| [fpga](fpga/) | 两份原样位流及独立许可 |
| [sdk](sdk/) | Qt 5 打包工具源码，升级密钥从工程外读取 |
| [user-test](user-test/) | 离线测试、应用和板级构建、运行时换载及打包工具 |

## 开始使用

```sh
git clone https://github.com/kccd/kc908.git
cd kc908
make test
```

离线测试使用 Python 3.6+（含 lzma）和 GNU Make。安装好交叉工具链和打包工具后，执行 `make package-test`，无需外部密钥。该目标只使用公开演示值，输出 `build/offline-test/<版本>/sdr_908.kc.test-only`。测试文件无法通过量产仪器升级，请勿刷写。

板级设备树和独立驱动编译入口为 `make board`，使用授权外部输入和升级密钥时，完整源码打包示例为 `make package-board VERSION=1.2.3`。以下保留用户工程的固定输入构建方法。

### 编译 ARM 应用

参考主机环境为 Ubuntu 18.04.6 x86_64、PetaLinux 2016.2、ARM GCC 4.9.2（arm-linux-gnueabihf）和 GNU Make。工具链默认在 `/opt/petalinux-v2016.2-final`，如有不同可设置 `KC908_PETALINUX` 或指定 `CROSS_COMPILE` 前缀。

默认使用随仓库提供的 [ARM 依赖](toolchain/inputs/README.md)。如需使用自备的匹配库，可同时设置 `KC908_STAGE` 和 `KC908_LIBS`。目录内容按 [ARM 输入清单](user-test/arm-deps.sha256) 校验。

```sh
make apps
make verify
```

- `make apps` 在 `build/apps/` 生成 `kcsdr_system`、`kcsdr_ui` 和编译日志。
- `make verify` 独立重建到 `build/verify/`，比对公开版本两个程序的 SHA-256。工具链或源码变动可能造成差异。修改源码后应使用 `make apps`。
- 这两个命令均不需要升级密钥或 FPGA 位流。

### 使用外部授权输入打包

仅在具备合法、匹配的板级材料时使用。还需安装主机 G++、Qt 5 Widgets 开发包、moc、pkg-config，以及 PetaLinux 的 mkimage 和 dtc。升级说明默认留空，按需编辑 `user-test/notice.zh` 与 `user-test/notice.en`，每种语言限 511 个 UTF-8 字节。

1. 对照 [固定输入清单](user-test/inputs.sha256) 准备内核、设备树、驱动、根文件系统基础数据、加密冷启动位流和控制器固件。设置 `KC908_INPUTS` 指向这些文件的根目录。已持有匹配板级归档的开发者也可单独设置 `KC908_BOARD_ARCHIVE`，脚本将按固定摘要校验后临时解包。
2. 阅读 [位流许可](fpga/LICENSE.md)，确认 `fpga/kc908_test.bit.bin` 校验正确。这是运行时位流，不能代替冷启动文件。
3. 将 `KC908_PACK_KEY_FILE` 设为仓库外、仅授权人员可读的 16 字节二进制密钥文件路径。不要提交密钥或把密钥内容写进命令行。打包工具只检查格式，不能确认密钥与设备匹配。
4. 运行 `make doctor`，检查通过后按下文指定版本号打包。

## 指定固件版本

每次完整打包都要指定版本号。可以这样运行。

```sh
make VERSION=1.2.3
make VERSION=1.2.3-rc1
```

输出分别为 `build/1.2.3/sdr_908.kc` 和 `build/1.2.3-rc1/sdr_908.kc`。相同版本再次打包成功后会替换该版本的旧文件。失败时请检查命令退出状态，避免误用以前的文件。

版本号首字符为数字，后续可使用英文字母、数字以及分隔符 `.`、`-`、`_`、`+`。分隔符不能相邻或结尾。可带一个 `v` 或 `V` 前缀，写入包头前会去掉该前缀，剩余部分最长 23 个 ASCII 字符。升级界面会自行添加 `V`。此参数设置升级包头的版本，不改变 Git 标签、设备树或其他组件的版本。

也可执行 `python3 -B user-test/build.py --version 1.2.3`。直接调用已编译的 SDK 时，在准备好输入文件的新目录下运行 `pack_user_test --version 1.2.3 /path/to/image.ub`。默认打完整包，末尾加 `--partial` 可仅打包系统镜像及两个应用。SDK 直接输出 `sdr_908.kc`，双语升级说明由完整构建脚本写入。

`make test-sdk` 使用临时文件和随机密钥检查 SDK 包头及版本校验，需要主机 G++、Qt 5 Widgets、moc 和 pkg-config，无需板级包。仅编译应用或执行检查时无需指定版本号。

构建流程不会自动烧录设备。公开版 UI 字形与原版不同，未完成实机显示验证。用测试密钥生成的文件仅用于验证构建流程，请勿刷写。

## 字体

公开版使用 Noto Sans CJK SC Regular 2.004 重新生成的 KC908 位图字形，已包含 24 个字形页，其中接收机中栏使用独立的 20 像素字形页。正常编译无需另装字体。重新生成时需 Python、Pillow 9.1 或更高版本和 fontTools，字体文件可从 [Noto CJK 上游](https://github.com/notofonts/noto-cjk/blob/Sans2.004/Sans/OTF/SimplifiedChinese/NotoSansCJKsc-Regular.otf) 取得。

```sh
python3 user-test/fonts/generate.py /path/to/NotoSansCJKsc-Regular.otf
```

## 授权范围

用户程序、SDK 和 `user-test` 工具中的自有软件，按 [GNU Affero General Public License 第 3 版](LICENSE)（`AGPL-3.0-only`）发布。分发修改版时请保留相应声明并遵守源代码提供义务。修改后的程序如支持远程网络交互，须按照第 13 条向与其远程交互的用户显著提供相应源码获取方式。

第三方代码、字体及资源保留其各自许可，见 [第三方声明](THIRD_PARTY.md)。独立发布的 FPGA 二进制仅允许在 KC908 上使用和随 KC908 固件原样再分发，详见 [FPGA 许可](fpga/LICENSE.md)。FPGA 设计源码及 Vivado 工程未公开。

Linux 内核遵循 [linux/COPYING](linux/COPYING) 和相关文件声明。独立驱动按各文件中的 GPL 声明处理。第三方代码、设备树、资源与位流请先核验各自的分发条件。

三份硬件固件仅用于 KC908，随固件原样再分发的条件见 [硬件固件许可](toolchain/inputs/HARDWARE-LICENSE.md)。第三方目标库和系统组件保留各自的原许可。
