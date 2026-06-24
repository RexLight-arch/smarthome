# 基于 AIoT 的智能居家养老监测系统

面向独居老人居家安全场景设计的端云协同系统。项目以 Orange Pi/Linux 网关为核心，融合环境感知、设备控制、人脸验证、语音交互、MQTT 上云和 Qt 可视化终端，实现居家状态监测与异常告警。

## 项目亮点

- 使用 C 语言多线程与消息队列组织语音、TCP、烟雾检测和设备控制模块。
- 采集温湿度、火焰、燃气等环境数据，并通过 MQTT 上报设备状态。
- 支持灯光、风扇、门锁等设备的本地/远程联动控制。
- 接入阿里云视觉服务完成人脸检索，访问密钥通过环境变量注入。
- 使用 Qt/C++ 开发可视化控制端，包含设备控制、摄像头、天气和多媒体界面。

## 系统架构

```text
传感器/执行器 ── GPIO/UART ── Orange Pi 网关
                                  ├─ 多线程控制与消息队列
                                  ├─ 人脸/语音能力
                                  ├─ OLED 本地显示
                                  └─ MQTT/TCP
                                          │
                                    云端与 Qt 控制端
```

## 技术栈

`C` · `C++` · `Python` · `Linux` · `Qt` · `MQTT` · `Paho MQTT` · `wiringPi` · `POSIX Thread/Message Queue` · `UART/GPIO`

## 目录说明

```text
.
├─ smarthome/       # Orange Pi/Linux 网关程序
│  ├─ src/          # MQTT、设备控制、人脸、Socket、OLED 等实现
│  ├─ inc/          # 头文件
│  └─ ini/          # GPIO 与设备能力配置
└─ testSmartHose/   # Qt 可视化控制端
```

## 运行说明

### 网关端

1. 准备支持 GPIO 的 Linux 开发板，并安装 wiringPi、Paho MQTT C、Python 3。
2. 按实际硬件修改 `smarthome/ini/gdevice.ini` 中的 GPIO 配置。
3. 按部署环境修改 `smarthome/inc/mqtt_client.h` 中的 MQTT 地址与主题。
4. 如启用阿里云人脸检索，设置：

```bash
export ALIBABA_CLOUD_ACCESS_KEY_ID="your-access-key-id"
export ALIBABA_CLOUD_ACCESS_KEY_SECRET="your-access-key-secret"
```

5. 使用目标板交叉编译工具链编译并运行网关程序。

### Qt 控制端

使用 Qt Creator 打开 `testSmartHose/testSmartHose.pro`，配置 Qt Multimedia、Network、SerialPort 等模块后构建运行。

## 说明

该仓库为嵌入式软硬件一体化项目源码，GPIO 编号、串口、服务器地址和外设型号需根据实际部署环境调整。仓库中的账号字段均为示例值，不包含可用密钥。

