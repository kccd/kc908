# KC908 FPGA

以下两份位流适用 [KC908 FPGA 位流许可](LICENSE.md)，仅限用于 KC908。允许反编译、修改，以及单独或随其他文件分发原版和修改版。

原版固件仅允许免费分发，不得直接或变相收费。对固件功能、逻辑或性能作出实质性修改的版本，允许免费或收费分发。修改版应明确标识为非官方版本，不得冒充官方固件。可只发布二进制文件，鼓励自愿开源。

| 文件 | 用途 |
| --- | --- |
| `HX9508_wrapper.bit` | 设计位流存档。构建 KC908 固件时不会读取此文件。 |
| `kc908_test.bit.bin` | 频谱模式下 Shift+2 重载使用的运行时位流。 |

构建完整固件时，`user-test/runtime/bundle.sh` 会核验仓库内的运行时位流，并将它复制到启动归档中的 `hx9508.bit.bin`。名称变化不改变其许可。冷启动加密位流位于 `toolchain/inputs/hardware.tar.xz`，适用[硬件固件许可](../toolchain/inputs/HARDWARE-LICENSE.md)。

手动换载自定义位流时，将已生成的明文文件放到 `custom-firmware/kc908_test.bit.bin`，按[自定义固件说明](../custom-firmware/README.md)启用打包。此时 `hx9508.bit.bin` 仍用于自动恢复，Shift+2 单独校验并加载 `custom.bit.bin`。

许可中的摘要只识别原版。构建脚本仍按原版摘要校验输入。许可方未随这些位流提供原始设计源码、Vivado 工程或密钥。
