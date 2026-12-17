# 第三方声明

本项目保留第三方组件原有的版权和许可声明。根目录的软件许可不替换以下许可。

| 组件 | 声明 |
| --- | --- |
| LVGL | 见 [随附 MIT 许可](components/apps/kcsdr_ui/lvgl/LICENCE.txt)。LVGL 演示资源见各文件声明。 |
| LVGL 内置字体 | [DejaVu](components/apps/kcsdr_ui/lvgl/lv_fonts/DejaVu-LICENSE.txt) 与 [Font Awesome](components/apps/kcsdr_ui/lvgl/lv_fonts/FontAwesome-LICENSE.txt) 按原许可发布。 |
| WebRTC 音频处理代码 | 保留源码头部声明及个别文件的单独授权，补充上游 [BSD 许可](components/apps/kcsdr_system/WebRtcMoudle/LICENSE)、[专利声明](components/apps/kcsdr_system/WebRtcMoudle/PATENTS) 与 [作者清单](components/apps/kcsdr_system/WebRtcMoudle/AUTHORS)。补充材料取自 [WebRTC 上游镜像](https://github.com/webrtc-mirror/webrtc)，并非嵌入版本的逐文件作者清单。 |
| mDNS | Mattias Jansson 的 [mdns.h](components/apps/kcsdr_system/eth/mdns.h)，声明为公有领域。 |
| KC908 位图字体 kcfont | 基于 Adobe 的 Noto Sans CJK SC 2.004 生成，适用 [SIL Open Font License 1.1](components/apps/kcsdr_ui/lvgl/lv_fonts/KCFont-OFL.txt)。字符集合及生成程序见 [user-test/fonts](user-test/fonts)。 |
| FPGA 位流 | `fpga/` 中两份位流适用 [KC908 FPGA 位流许可](fpga/LICENSE.md)。 |
| 加密冷启动位流和两份 MCU 固件 | `hardware.tar.xz` 中三份固件适用 [KC908 硬件固件许可](toolchain/inputs/HARDWARE-LICENSE.md)。 |

Qt 和交叉工具链由构建者另行提供。仓库随附的目标系统开发库和板级组件保留各自许可。分发编译产物前，请根据实际使用的版本及链接方式核对这些组件各自的许可要求。

## 板级工程

Linux 内核保留 [COPYING](linux/COPYING) 和源码内声明。drivers 下各模块保留各自的 MODULE_LICENSE。设备树、内核内置资源和 FPGA 位流请单独核对授权范围。
