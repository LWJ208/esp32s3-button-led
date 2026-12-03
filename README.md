# esp32s3-button-led

ESP32-S3 串口控制小灯与按键计数器。深蓝电控组第二轮考核 · 电控硬件方向，与 G1–G3 使用同一个仓库。

## 项目目标

在真实 ESP32-S3 开发板上，用一颗外接普通 LED 和一个按键实现：

- 串口按行接收 `ON` / `OFF` / `STATUS` / `RESET` 四条命令，逐条返回结果；
- 按键稳定按下一次，计数加一并翻转 LED；按住不放只计一次；
- 全程非阻塞：按住按键期间串口仍能响应命令。

## 目录

```
├─ README.md
├─ .gitignore
├─ docs/                问答、接线表、AI 记录、测试记录
├─ assets/              接线照片
└─ firmware/            固件源码
   └─ ButtonLed/
      └─ ButtonLed.ino  Arduino 草图（文件夹名与 .ino 同名）
```

## 环境与版本

实际填写成自己电脑上的版本，不要照抄。

| 项目 | 值 |
| --- | --- |
| 开发板 | ESP32-S3-DevKitC-1（模组 ESP32-S3-WROOM-1-____） |
| 工具链 | Arduino IDE ____ + Arduino-ESP32 ____ |
| 烧录口 | USB-to-UART（Micro-USB） |
| 串口参数 | 115200，8N1，LF 或 CRLF 换行 |

## 编译与烧录

1. Arduino IDE 打开 `firmware/ButtonLed/ButtonLed.ino`。
2. 开发板选 `ESP32S3 Dev Module`；Flash 大小与 PSRAM 模式按板上模组型号选
   （N8R8 为 8MB QIO + OPI PSRAM；不确定时先按实物丝印核对）。
3. 端口选实际出现的 COM 口。若没出现，按住 **BOOT** 不放再按一下 **RESET**，进入下载模式。
4. 点击上传。上传完成后打开串口监视器，波特率 115200，应看到 `READY`。

不需要外接电源，USB 供电即可。GPIO 按 3.3V 逻辑连接，不要把 5V 引脚接到 GPIO 上。

## 运行

上电后 LED 熄灭、计数为 0，串口输出 `READY`。

| 输入 | 行为 | 输出 |
| --- | --- | --- |
| `ON` | 点亮 LED，不改计数 | `OK LED=1` |
| `OFF` | 熄灭 LED，不改计数 | `OK LED=0` |
| `STATUS` | 读取当前状态 | `LED=0 COUNT=0` |
| `RESET` | 计数清零，不改 LED | `OK COUNT=0` |
| `HELP` | 输出四条命令的用法，不改状态 | `HELP: ON OFF STATUS RESET` |
| 其他内容 | 忽略并报错 | `ERR` |

按键事件额外输出一行：`BUTTON COUNT=n LED=x`。命令区分大小写，空行忽略，
单行超过 32 个字符整行丢弃并只报一次 `ERR`。

## 接线

见 [docs/wiring.md](docs/wiring.md)。LED 串 330Ω 限流电阻，按键用内部上拉、按下接地。

## 文档

- [docs/wiring.md](docs/wiring.md) 接线表
- [docs/test-record.md](docs/test-record.md) 串口与按键测试记录
- [docs/ai-log.md](docs/ai-log.md) AI 协作记录
- [docs/git-basics.md](docs/git-basics.md) Git 与 GitHub 基础说明

## 已知限制

- 当前只做了串口命令与按键计数，尚未接入其他外设。
- 实物照片与演示视频尚未提交，见 assets/。
