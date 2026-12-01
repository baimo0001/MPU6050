# MPU6050 Arduino Library

[简体中文](README.md) | **English**

This repository contains an Arduino driver and two serial examples for the MPU6050. The driver uses I²C to read three-axis acceleration and angular velocity. The sensor’s built-in Digital Motion Processor (DMP) can also produce orientation angles.

## Repository contents

| Path | Purpose |
| --- | --- |
| [MPU6050.h](src/MPU6050.h) and [MPU6050.cpp](src/MPU6050.cpp) | Initialize the sensor, check the connection, set measurement ranges, and read sensor data. |
| [MPU6050_6Axis_MotionApps20.h](src/MPU6050_6Axis_MotionApps20.h) and [MPU6050_6Axis_MotionApps20.cpp](src/MPU6050_6Axis_MotionApps20.cpp) | Provide the six-axis DMP setup and orientation data interface. |
| [helper_3dmath.h](src/helper_3dmath.h) | Provides quaternion and 3D vector types for the DMP. |
| [I2Cdev.h](src/I2Cdev.h) and [I2Cdev.cpp](src/I2Cdev.cpp) | Bundled I²C dependency that uses Arduino’s built-in `Wire` library. |
| [MPU6050_Raw](examples/MPU6050_Raw) | Prints raw six-axis readings at `38400` baud. |
| [MPU6050_DMP6](examples/MPU6050_DMP6) | Prints DMP yaw, pitch, and roll in degrees at `115200` baud. |
| [library.properties](library.properties) | Supplies the library name, version, and supported platform to Arduino IDE. |

## Wiring

The table uses an **Arduino Uno R3**. For a different board, check its I²C pinout.

| MPU6050 module | Arduino Uno R3 |
| --- | --- |
| `VCC` | Connect to the supply specified by your module. |
| `GND` | `GND` |
| `SDA` | `SDA`, also labeled `A4`. |
| `SCL` | `SCL`, also labeled `A5`. |
| `AD0` | The examples default to `0x68` with `AD0` low. If the module pulls `AD0` high, change `MPU6050 sensor;` to `MPU6050 sensor(0x69);` in the sketch. |
| `INT` | Connect to `D2` for `MPU6050_DMP6`. The raw example uses I²C alone. |

Check the module’s supply voltage and I²C logic voltage separately. The SDA and SCL pull-up voltage must also be compatible with the module. Use a suitable bidirectional I²C level shifter when connecting a 3.3 V-only module to a 5 V controller. [Arduino I²C wiring guide](https://docs.arduino.cc/learn/communication/wire/) · [MPU6050 datasheet](https://invensense.tdk.com/wp-www.invensense.com/wp-content/uploads/2015/02/MPU-6000-Datasheet1.pdf)

## Run an example in Arduino IDE

1. Install Arduino IDE and add **Arduino AVR Boards** through Boards Manager.
2. On the repository page, select `Code → Download ZIP`. In Arduino IDE, select `Sketch → Include Library → Add .ZIP Library…`, then choose the downloaded ZIP. [Arduino library installation guide](https://support.arduino.cc/hc/en-us/articles/5145457742236-Install-libraries-in-the-Arduino-IDE)
3. Open `File → Examples → MPU6050` and select `MPU6050_Raw` or `MPU6050_DMP6`.
4. Select **Arduino Uno** and the connected serial port, upload the sketch, then open Serial Monitor. Use `38400` baud for the raw example or `115200` baud for the DMP example.

Raw data lines start with `a/g:`, followed by `ax ay az gx gy gz`. With the default ranges of ±2 g and ±250 °/s, divide acceleration counts by `16384.0` for g and gyro counts by `131.0` for °/s. The DMP example initializes automatically and prints `ypr` followed by `yaw pitch roll`. Six-axis DMP yaw is a relative angle and drifts over time.

If the sketch reports a connection failure, check the shared ground, the SDA/SCL wiring, and the state of `AD0`. For the DMP example, also verify that `INT` is connected to `D2`.

To use the library in your own sketch, include `<Wire.h>` and `<MPU6050.h>` and create `MPU6050 sensor;`. Call `Wire.begin()`, check the module with `sensor.testConnection()`, then call `sensor.initialize()`. Use `sensor.readMotion6(...)` as shown in the raw example and use the readings when it returns `true`. [Raw readings example](examples/MPU6050_Raw/MPU6050_Raw.ino)

## Compile with Arduino CLI

Run these commands from the root of the cloned repository. The verification target is Arduino Uno with Arduino AVR Boards `1.8.6`.

```sh
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.6
arduino-cli compile --fqbn arduino:avr:uno --warnings all --library . examples/MPU6050_Raw
arduino-cli compile --fqbn arduino:avr:uno --warnings all --library . examples/MPU6050_DMP6
```

## Source and license

The driver and examples are based on Jeff Rowberg’s I2Cdevlib for Arduino and retain the original copyright notices. The bundled I2Cdev sources come from upstream commit `a98805775f5c14b618387742d5ac6ac9c14e215e`. [Upstream repository](https://github.com/jrowberg/i2cdevlib) · [MIT license](LICENSE)
