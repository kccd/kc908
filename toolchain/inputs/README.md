# KC908 离线开发依赖

本目录提供交叉编译和离线打包所需的目标文件。主机上的 Linux、PetaLinux、编译器、Qt 和其他工具请按[编译环境](../README.md)准备。所有构建都在本地完成。

| 归档 | 内容 | 核验依据 |
| --- | --- | --- |
| arm-target.tar.xz | stage 和 libs 共 1,206 项 ARM 目标头文件和库 | [ARM 清单](../../user-test/arm-deps.sha256) |
| rootfs-dev.tar.xz | base.cpio、rootfs.prefix、init 和 etc/init.d/update_rootfs.sh | [开发版清单](base.sha256) |
| hardware.tar.xz | 冷启动加密位流和两份 MCU 固件 | [硬件固件使用与再分发条件](HARDWARE-LICENSE.md) |

在工程根目录运行以下命令。无需手动解压依赖、设置账户口令或提供升级密钥。

```sh
make test
make apps
make verify
make package-test VERSION=0.0.1-test
```

- `make test` 验证归档和成员摘要，检查文件系统的账户、服务和敏感文件。Python 需要支持 lzma。
- `make apps` 与 `make verify` 在没有外部输入时自动使用本目录的 ARM 归档。修改程序后用 `make apps`，`make verify` 适用于未修改的参考源码。
- `make package-test` 重新构建内核、设备树、12 个模块和应用。该目标使用 [devkit.py](../../user-test/devkit.py) 中公开的 16 字节演示值，忽略外部升级密钥，独立输出到 `build/offline-test/<版本>/sdr_908.kc.test-only`。如不指定版本号，默认使用 0.0.1-test。

**测试产物不能用于量产仪器升级。请勿改名刷写。** 开发文件系统不含设备升级密钥，不支持量产系统后续更新。原有 `make package-board` 及 `make VERSION=...` 继续要求经授权的外部输入和独立密钥。本目录不会覆盖原有的校验清单。

## 清理范围

两份系统归档都锁定了 root 口令登录，移除了原有口令哈希、预置 DNS 地址、USB 网口静态地址和指向编译机的模块链接。开发版用户系统另移除了原升级密钥、旧的 USB 默认路由、部分库的调试路径和 inetd 自启动入口，禁用默认 Telnet、FTP 配置。保留了设备运行所需的通用系统组件。此配置只经过离线检查，未在仪器上验证启动和网络功能。

## 分发范围

三份硬件固件适用本目录的独立授权。其他第三方组件及库保留各自原许可和声明。归档不包含 FPGA 设计工程、启动加密密钥或量产升级密钥。硬件和系统二进制不属于本项目自有应用的 AGPL 授权范围。转发时请保留适用声明并遵守各组件的分发条件。
