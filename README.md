# 基于 Orange Pi 的 AIoT 智能居家养老监测系统

面向独居老人居家安全监护场景，以 Orange Pi Zero 2 为本地智能监护终端，联动云端与 Qt 可视化控制端，实现温湿度、燃气、火焰等环境监测，灯光、风扇和门锁控制，语音交互、人脸识别开锁、异常告警联动、OLED 状态显示及 MQTT 数据上报。

## 核心功能

- 温湿度、燃气、火焰等环境数据采集
- 灯光、风扇、门锁与蜂鸣器控制
- MQTT 设备状态和告警数据上报
- TCP 长连接远程控制指令下发
- 阿里云视觉 API 人脸比对开锁
- 串口语音命令接收与离线语音播报
- OLED 本地状态和告警显示
- Qt 桌面端监控与家居控制

## 技术亮点

1. **模块化设备抽象**：将语音、烟雾、TCP 和消息接收接口抽象为统一 `control` 结构体，通过链表动态注册，降低模块耦合并便于扩展新设备。
2. **生产者—消费者并发模型**：各接口由独立 `pthread` 线程运行，使用 POSIX 消息队列汇聚语音、烟雾和网络控制指令，串行化设备操作并减少多线程资源竞争。
3. **多传感器监测**：基于 wiringPi 驱动 DHT11、燃气和火焰传感器，通过边沿与状态变化判断产生告警事件。
4. **家电与门锁控制**：使用 GPIO 驱动灯光、风扇、门锁和蜂鸣器，通过 INI 配置文件映射设备键值、引脚、模式与初始状态。
5. **结构化数据上报**：基于 Paho MQTT C 连接 Broker，将温湿度、告警和家电状态封装为 JSON 上报。
6. **可靠远程控制**：通过 TCP 长连接接收远程控制命令，并使用 `SO_KEEPALIVE`、探测间隔和重试次数配置维持连接。
7. **C/Python 混合调用**：C 程序内嵌 CPython，调用阿里云视觉服务完成人脸检索，匹配分数达到阈值后才执行开锁。
8. **语音交互**：通过串口连接离线语音模块，接收家电控制命令，并播报燃气、火灾、温湿度等状态信息。
9. **告警全链路联动**：传感器事件经消息队列驱动 OLED、语音、蜂鸣器和 MQTT 上报，实现“采集—判定—本地提示—云端通知”的闭环。
10. **配置化部署**：使用 INI 解析抽离设备参数，便于在不同 GPIO 接线和硬件环境下迁移。

## 系统架构

```text
环境传感器 / 家电 / 门锁
          │ GPIO / UART / I²C
          ▼
Orange Pi Zero 2
├─ control 接口链表
├─ pthread 多线程
├─ POSIX 消息队列
├─ 人脸与语音能力
├─ OLED / 蜂鸣器
├─ Paho MQTT ── 云端/移动端
└─ TCP ───────── Qt 控制端
```

## 技术栈

`C` · `C++` · `Python` · `Linux` · `Orange Pi Zero 2` · `Qt` · `MQTT` · `Paho MQTT` · `wiringPi` · `POSIX Thread` · `POSIX Message Queue` · `TCP` · `UART/GPIO/I²C` · `CPython API`

## 目录结构

```text
.
├─ smarthome/
│  ├─ src/          # MQTT、设备控制、人脸、Socket、OLED 等实现
│  ├─ inc/          # 头文件
│  └─ ini/          # GPIO 与设备能力配置
└─ testSmartHose/   # Qt 可视化控制端
```

## 运行说明

### 网关端

1. 准备支持 GPIO 的 Linux 开发板，安装 wiringPi、Paho MQTT C 和 Python 3 开发环境。
2. 根据实际接线修改 `smarthome/ini/gdevice.ini`。
3. 修改 `smarthome/inc/mqtt_client.h` 中的 MQTT 地址、账号和主题。
4. 如启用阿里云人脸检索，配置环境变量：

```bash
export ALIBABA_CLOUD_ACCESS_KEY_ID="your-access-key-id"
export ALIBABA_CLOUD_ACCESS_KEY_SECRET="your-access-key-secret"
```

5. 使用目标板工具链编译并部署程序。

### Qt 控制端

使用 Qt Creator 打开 `testSmartHose/testSmartHose.pro`，配置 Qt Multimedia、Network、SerialPort 等模块后构建运行。

## 安全说明

仓库中的账号字段均为示例值。生产部署应使用环境变量或独立配置文件管理密钥，并对 MQTT、TCP 控制链路增加 TLS、鉴权和权限校验。

