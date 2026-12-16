# 板级构建与检验

本工程保留 GitHub 版用户程序和打包 SDK，增加 Linux 4.4.0-xilinx、设备树、独立驱动、根文件系统配置和板级构建入口。Linux 内核沿用已测试的开机显示交接修改，包含 BOOT 帧保留、显示控制器复位处理和时钟交接。上游内核的通用硬件支持按原源码保留。

| 位置 | 内容 |
| --- | --- |
| linux/arch/arm/configs/kc908_defconfig | ARM 配置，默认未指定基础 CPIO |
| device-tree/system-top.dts | 设备树入口，保留显示缓冲区内存 |
| drivers/ | 音频、I²S、采集 DMA、键盘、电源及杂项 I/O 模块 |
| rootfs/config | PetaLinux 包选择配置 |
| user-test/build_board.sh | 编译内核、设备树和模块 |

## 参考环境的验证范围

- 两个 ARM 应用通过基准 SHA-256 校验。
- 设备树和 11 个模块与参考固件逐字节一致。
- 键盘驱动将原先在模块构建后修改的行选择值写回源码。ELF 差异限制在 .modinfo 与 .note.gnu.build-id，代码段和数据段保持一致。
- 交叉编译生成的内核与参考内核大小相同，Module.symvers 一致，镜像摘要不同。可观察到构建路径和时间信息的影响，尚不能据此排除其他差异。
- 本工程重新生成的固件未在仪器上刷写验证。离线构建与打包测试不替代新旧屏冷启动、键盘、频谱、接收机、比较仪及运行时换载实测。

`make package-github` 在主机上对完整包执行解包比对，设备端的升级模块与 `make verify` 的参考版本不同。`make package-test` 保留参考应用和仅供离线测试的输出。当前 SDK 不从脚本提供的演示文件选择密钥。
