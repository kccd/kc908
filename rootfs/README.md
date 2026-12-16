# KC908 根文件系统

`config` 是从 KC908 的 PetaLinux 2016.2 工程整理出的包选择配置，保留了测量程序、面板 UI、音频与 DSP 库和六个独立驱动的选择。已移除旧工程中的专有解码组件选择、旧校验程序、自动登录项和内置账户口令设置。创建目标系统时请在私有工程中配置独立的账户策略。该文件本身无法替代 PetaLinux 组件配方、目标库和配套系统数据。

在已有匹配板级工程中，将文件用作 `subsystems/linux/configs/rootfs/config` 的配置参考。在 PetaLinux 的根文件系统配置界面核对可用组件和账户设置，确认自定义应用引用本工程的 `components/apps/`。不要直接复用旧工程的程序目录或不明来源的预编译镜像。

## 两个不同的输入

- `KC908_INITRAMFS` 指向内核构建时嵌入的基础 CPIO 文件，使用绝对路径。`make package-board` 需要单独提供，`make package-github` 会从随附归档准备。
- `rootfs.prefix` 是用户系统 CPIO 中保留的基础记录。打包脚本在这些记录之后加入新编译的 kcsdr_system 和 kcsdr_ui，再添加结束记录。完整的 rootfs.cpio 不能直接当作这个前缀。

## 完整升级包

`make package-github VERSION=1.2.3` 在校验后使用随附的基础 CPIO 和用户系统前缀，加入本次编译的两个应用。设备端升级程序使用仓库 SDK，根文件系统无需另置密钥文件。完整升级会重建用户根文件系统，请先备份。登录和网络配置保留随附归档的限制，详见[输入说明](../toolchain/inputs/README.md)。

## 离线测试

`make package-test` 使用[随附的开发归档](../toolchain/inputs/README.md)。清理后的基础 CPIO 和用户系统前缀使用独立清单。该系统不含量产升级密钥，禁用了预置远程登录，未验证上机启动或继续升级。

## 外部授权输入模式

除 ARM 头文件及库外，源码打包需要以下 6 个固定输入，路径相对于 `KC908_INPUTS`。

| 文件 | 用途 |
| --- | --- |
| `rootfs.prefix` | 用户系统基础记录 |
| `init` | 启动程序 |
| `etc/init.d/update_rootfs.sh` | 安装用户系统的脚本 |
| `fpga.bit.bin` | 冷启动加密位流 |
| `rtthread.bin` | 控制器固件 |
| `HX9580_RBDrive.bin` | 控制器固件 |

量产版的完整根文件系统、升级密钥和生产引导材料不随源码分发。保留 [固定校验清单](../user-test/inputs.sha256) 中的摘要仅供匹配输入。构建脚本不会从网络下载这些材料，也不会修改外部输入。
