# KC908

KC908 用户程序、打包 SDK 和构建工具。项目包含频谱、接收机、比较仪等测量功能，以及频谱模式下 Shift+2 触发的 FPGA 重载和显示恢复逻辑。

**源码可用范围**　克隆后可直接运行离线测试。编译两个 ARM 程序需要匹配的交叉工具链、目标头文件和库。完整打包另需板级文件、运行时位流和设备匹配的升级密钥。仓库不提供量产密钥、板级依赖包或可直接刷写的升级包。

## 目录

| 目录 | 内容 |
| --- | --- |
| [components/apps/kcsdr_system](components/apps/kcsdr_system) | 测量后端、设备通信、射频控制和校准 |
| [components/apps/kcsdr_ui](components/apps/kcsdr_ui) | 面板 UI、LVGL 和开放字体点阵 |
| [sdk](sdk) | Qt 5 打包工具及其源码 |
| [user-test](user-test) | 构建、输入校验、升级说明、运行时程序和测试 |
| [fpga](fpga) | 位流用途、校验值及独立许可 |

## 开始使用

```sh
git clone https://github.com/kccd/kc908.git
cd kc908
make test
```

离线测试使用 Python 3.6+ 和 GNU Make，无需仪器或 FPGA 位流。

### 编译 ARM 应用

参考主机环境为 Ubuntu 18.04.6 x86_64、PetaLinux 2016.2、ARM GCC 4.9.2（arm-linux-gnueabihf）和 GNU Make。工具链默认在 `/opt/petalinux-v2016.2-final`，如有不同可设置 `KC908_PETALINUX` 或指定 `CROSS_COMPILE` 前缀。

准备匹配 [ARM 输入清单](user-test/arm-deps.sha256) 的目标头文件及库。下列路径为示例，请改为本地实际路径。脚本会校验文件内容，只会读取本地输入。

```sh
export KC908_STAGE="$HOME/kc908/stage"
export KC908_LIBS="$HOME/kc908/libs"
make apps
make verify
```

- `make apps` 在 `build/apps/` 生成 `kcsdr_system`、`kcsdr_ui` 和编译日志。
- `make verify` 独立重建到 `build/verify/`，比对公开版本两个程序的 SHA-256。工具链或源码变动可能造成差异。修改源码后应使用 `make apps`。
- 这两个命令均不需要升级密钥或 FPGA 位流。

### 完整打包

仅在具备合法、匹配的板级材料时使用。还需安装主机 G++、Qt 5 Widgets 开发包、moc、pkg-config，以及 PetaLinux 的 mkimage 和 dtc。升级说明默认留空，按需编辑 `user-test/notice.zh` 与 `user-test/notice.en`，每种语言限 511 个 UTF-8 字节。

1. 对照 [固定输入清单](user-test/inputs.sha256) 准备内核、设备树、驱动、根文件系统基础数据、加密冷启动位流和控制器固件。设置 `KC908_INPUTS` 指向这些文件的根目录。已持有匹配板级归档的开发者也可单独设置 `KC908_BOARD_ARCHIVE`，脚本将按固定摘要校验后临时解包。
2. 从 [KC908 v1.0.0 发布页](https://github.com/kccd/kc908/releases/tag/v1.0.0) 下载并解压独立 FPGA 附件 `kc908-fpga.zip`，阅读 [位流许可](fpga/LICENSE.md)，将 `kc908_test.bit.bin` 放在 `fpga/`。这是运行时位流，不能代替冷启动文件。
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

本项目自有软件，包括用户程序、SDK 和 `user-test` 工具，按 [GNU Affero General Public License 第 3 版](LICENSE)（`AGPL-3.0-only`）发布。分发修改版时请保留相应声明并遵守源代码提供义务。修改后的程序如支持远程网络交互，须按照第 13 条向与其远程交互的用户显著提供相应源码获取方式。

第三方代码、字体及资源保留其各自许可，见 [第三方声明](THIRD_PARTY.md)。独立发布的 FPGA 二进制仅允许在 KC908 上使用和随 KC908 固件原样再分发，详见 [FPGA 许可](fpga/LICENSE.md)。FPGA 设计源码及 Vivado 工程未公开。
