# MPU6050 Arduino 驱动

**简体中文** | [English](README.en.md)

这个仓库提供 MPU6050 的 Arduino 驱动和两个串口示例。开发板通过 I²C 读取三轴加速度和三轴角速度，也可以用芯片内置的数字运动处理器（DMP）输出姿态角。

## 仓库内容

| 路径 | 用途 |
| --- | --- |
| [MPU6050.h](src/MPU6050.h) 和 [MPU6050.cpp](src/MPU6050.cpp) | 初始化传感器、检查连接、设置量程和读取数据。 |
| [MPU6050_6Axis_MotionApps20.h](src/MPU6050_6Axis_MotionApps20.h) 和 [MPU6050_6Axis_MotionApps20.cpp](src/MPU6050_6Axis_MotionApps20.cpp) | 提供六轴 DMP 初始化和姿态数据接口。 |
| [helper_3dmath.h](src/helper_3dmath.h) | 为 DMP 提供四元数和三维向量类型。 |
| [I2Cdev.h](src/I2Cdev.h) 和 [I2Cdev.cpp](src/I2Cdev.cpp) | 随库安装的 I²C 读写依赖，底层使用 Arduino 自带的 `Wire`。 |
| [MPU6050_Raw](examples/MPU6050_Raw) | 读取和打印六轴原始数据，串口速率为 `38400`。 |
| [MPU6050_DMP6](examples/MPU6050_DMP6) | 通过 DMP 输出 yaw、pitch、roll，单位为度，串口速率为 `115200`。 |
| [library.properties](library.properties) | Arduino IDE 识别库名、版本和支持的平台所用的元数据。 |

## 接线

下面以 **Arduino Uno R3** 为例。其他开发板请查自己的 I²C 引脚定义。

| MPU6050 模块 | Arduino Uno R3 |
| --- | --- |
| `VCC` | 按模块说明接合适的电源。 |
| `GND` | `GND` |
| `SDA` | `SDA`，也就是 `A4`。 |
| `SCL` | `SCL`，也就是 `A5`。 |
| `AD0` | 示例默认使用 `0x68`，对应低电平。若模块把 `AD0` 拉高，请把草图中的 `MPU6050 sensor;` 改成 `MPU6050 sensor(0x69);`。 |
| `INT` | 使用 `MPU6050_DMP6` 时接 `D2`。原始读数示例只用 I²C。 |

模块电源与 I²C 逻辑电平请分别按模块规格确认。SDA 和 SCL 的上拉电压也应与模块兼容。使用仅支持 3.3 V 逻辑的模块连接 5 V 主控时，请使用合适的双向 I²C 电平转换器。 [Arduino I²C 接线说明](https://docs.arduino.cc/learn/communication/wire/) · [MPU6050 数据手册](https://invensense.tdk.com/wp-www.invensense.com/wp-content/uploads/2015/02/MPU-6000-Datasheet1.pdf)

## 用 Arduino IDE 运行

1. 安装 Arduino IDE，并在开发板管理器中安装 **Arduino AVR Boards**。
2. 在仓库首页选择 `Code → Download ZIP`。打开 Arduino IDE，选择 `Sketch → Include Library → Add .ZIP Library…`，并选中下载的 ZIP。 [Arduino 库安装说明](https://support.arduino.cc/hc/en-us/articles/5145457742236-Install-libraries-in-the-Arduino-IDE)
3. 打开 `File → Examples → MPU6050`，选择 `MPU6050_Raw` 或 `MPU6050_DMP6`。
4. 选择 **Arduino Uno** 和实际连接的串口，上传草图，然后打开串口监视器。原始读数示例使用 `38400` 波特，DMP 示例使用 `115200` 波特。

原始读数行以 `a/g:` 开头，依次为 `ax ay az gx gy gz`。默认量程为 ±2 g 和 ±250 °/s，原始加速度除以 `16384.0` 可换算成 g，原始角速度除以 `131.0` 可换算成 °/s。DMP 示例会自动初始化，数据行以 `ypr` 开头，依次为 `yaw pitch roll`。六轴 DMP 的 yaw 是相对角度，会随时间漂移。

如果串口报告连接失败，请检查共地、SDA/SCL 和 `AD0` 的状态。DMP 示例还需要确认 `INT` 已接到 `D2`。

在自己的草图中使用时，引入 `<Wire.h>` 和 `<MPU6050.h>`，创建 `MPU6050 sensor;`。调用 `Wire.begin()`，通过 `sensor.testConnection()` 检查模块连接，再调用 `sensor.initialize()`。参考原始读数示例，用 `sensor.readMotion6(...)` 读取六轴数据，返回 `true` 时再使用本次读数。 [原始读数示例](examples/MPU6050_Raw/MPU6050_Raw.ino)

## 用 Arduino CLI 编译

在克隆后的仓库根目录执行以下命令。示例以 Arduino Uno 和 Arduino AVR Boards `1.8.6` 为验证目标。

```sh
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.6
arduino-cli compile --fqbn arduino:avr:uno --warnings all --library . examples/MPU6050_Raw
arduino-cli compile --fqbn arduino:avr:uno --warnings all --library . examples/MPU6050_DMP6
```

## 来源与许可

驱动和示例整理自 Jeff Rowberg 的 I2Cdevlib Arduino 版本，保留了原版权声明。随附 I2Cdev 来自上游提交 `a98805775f5c14b618387742d5ac6ac9c14e215e`。 [上游仓库](https://github.com/jrowberg/i2cdevlib) · [MIT 许可](LICENSE)
