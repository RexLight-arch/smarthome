# 基于 Orange Pi 的 AIoT 智能居家养老监测系统

一个面向独居老人居家安全场景的 AIoT 监测系统。项目以 Orange Pi Zero 2 作为本地智能网关，连接传感器、家电控制模块、语音模块、人脸识别能力、MQTT 云端和 Qt 可视化控制端，实现环境监测、异常告警、远程控制和本地联动。

> 该仓库主要展示 Linux 嵌入式应用开发、物联网通信、多线程任务调度、传感器接入和云端数据上报能力。

## 功能特性

- 环境监测：采集温湿度、燃气、火焰等居家环境数据。
- 家居控制：控制灯光、风扇、门锁和蜂鸣器等设备。
- 语音交互：通过串口语音模块接收离线语音命令并播报状态。
- 人脸开锁：C 程序内嵌 CPython，调用视觉识别接口完成人脸比对。
- 异常告警：燃气、火焰、环境异常触发 OLED、语音、蜂鸣器和 MQTT 上报。
- 云端通信：使用 Paho MQTT C 将设备状态和告警数据封装为 JSON 上报。
- 远程控制：通过 TCP 长连接接收控制指令，并使用 keepalive 保持连接可靠性。
- 可视化控制：Qt 桌面端用于状态查看和设备控制。

## 技术栈

- 开发语言：C、C++、Python
- 嵌入式平台：Orange Pi Zero 2、Linux
- 设备控制：GPIO、UART、I2C、wiringPi
- 并发通信：pthread、POSIX Message Queue、TCP
- 云端协议：MQTT、Paho MQTT C、JSON
- AI 能力：CPython API、视觉识别接口
- 桌面端：Qt

## 系统架构

```text
传感器 / 家电 / 门锁
        │
 GPIO / UART / I2C
        │
 Orange Pi Zero 2
 ├── control 设备抽象链表
 ├── pthread 多线程任务
 ├── POSIX 消息队列
 ├── OLED / 语音 / 蜂鸣器告警
 ├── MQTT ───── 云平台 / 移动端
 └── TCP  ───── Qt 控制端
```

## 项目结构

```text
.
├── smarthome/
│   ├── src/       # MQTT、设备控制、人脸、Socket、OLED 等实现
│   ├── inc/       # 头文件
│   └── ini/       # GPIO 与设备能力配置
└── testSmartHose/ # Qt 可视化控制端
```

## 快速开始

### 1. 网关端环境

准备支持 GPIO 的 Linux 开发板，并安装：

- wiringPi
- Paho MQTT C
- Python 3 开发环境
- OLED、语音模块、传感器对应驱动或库

### 2. 修改配置

根据实际硬件接线和云端配置修改：

- `smarthome/ini/gdevice.ini`：设备 GPIO、按键、引脚和工作模式。
- `smarthome/inc/mqtt_client.h`：MQTT Broker、账号、Topic 等配置。
- 人脸识别相关脚本或环境变量：访问密钥建议放到环境变量或独立配置文件中。

示例：

```bash
export ALIBABA_CLOUD_ACCESS_KEY_ID="your-access-key-id"
export ALIBABA_CLOUD_ACCESS_KEY_SECRET="your-access-key-secret"
```

### 3. 编译运行

使用目标板工具链编译网关程序，并将配置文件部署到目标板对应目录。运行后可通过串口日志、OLED 显示和 MQTT 平台查看设备状态。

### 4. Qt 控制端

使用 Qt Creator 打开 `testSmartHose/testSmartHose.pro`，配置 Qt Multimedia、Network、SerialPort 等模块后构建运行。

## 设计亮点

- 将语音、烟雾、TCP、设备控制等接口抽象为统一 `control` 结构体，并通过链表动态注册，便于扩展新设备。
- 使用 POSIX 消息队列串行化语音、烟雾和网络控制指令，减少多线程资源竞争。
- 传感器事件通过消息队列驱动 OLED、语音、蜂鸣器和 MQTT 上报，形成“采集—判断—本地提示—云端通知”的闭环。
- 使用 INI 配置抽离设备参数，方便迁移到不同 GPIO 接线和硬件环境。

## 截图与演示

后续可在此处补充实物接线图、Qt 控制端截图、OLED 显示效果和告警演示视频链接。

## 安全说明

仓库中的账号字段均应使用示例值或占位值。正式部署时建议使用环境变量或独立配置文件管理密钥，并为 MQTT、TCP 控制链路增加 TLS、鉴权和权限校验。
