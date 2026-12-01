// I2C device class (I2Cdev) demonstration Arduino sketch for MPU6050 class using DMP (MotionApps v2.0)
// 6/21/2012 by Jeff Rowberg <jeff@rowberg.net>
// Updates should (hopefully) always be available at https://github.com/jrowberg/i2cdevlib
//
// Changelog:
//      2013-05-08 - added seamless Fastwire support
//                 - added note about gyro calibration
//      2012-06-21 - added note about Arduino 1.0.1 + Leonardo compatibility error
//      2012-06-20 - improved FIFO overflow handling and simplified read process
//      2012-06-19 - completely rearranged DMP initialization code and simplification
//      2012-06-13 - pull gyro and accel data from FIFO packet instead of reading directly
//      2012-06-09 - fix broken FIFO read sequence and change interrupt detection to RISING
//      2012-06-05 - add gravity-compensated initial reference frame acceleration output
//                 - add 3D math helper file to DMP6 example sketch
//                 - add Euler output and Yaw/Pitch/Roll output formats
//      2012-06-04 - remove accel offset clearing for better results (thanks Sungon Lee)
//      2012-06-01 - fixed gyro sensitivity to be 2000 deg/sec instead of 250
//      2012-05-30 - basic DMP initialization working

/* ============================================
I2Cdev device library code is placed under the MIT license
Copyright (c) 2012 Jeff Rowberg

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
===============================================
*/

#include <Wire.h>
#include <MPU6050_6Axis_MotionApps20.h>

constexpr uint8_t interruptPin = 2;
constexpr uint16_t fifoCapacity = 1024;
constexpr float radiansToDegrees = 180.0f / PI;

MPU6050 sensor;  // Use MPU6050 sensor(0x69) when AD0 is high.
volatile bool packetInterrupt = false;
bool dmpReady = false;
bool fifoNeedsReset = false;
uint16_t fifoCount = 0;
uint8_t fifoPacket[42];

void dmpDataReady() {
    packetInterrupt = true;
}

void setup() {
    Wire.begin();
    Wire.setClock(400000UL);
    Wire.setWireTimeout(25000UL, true);
    Serial.begin(115200);

    if (!sensor.testConnection()) {
        Serial.println(F("MPU6050 connection failed"));
        return;
    }
    sensor.initialize();

    Serial.println(F("Initializing DMP..."));
    const uint8_t status = sensor.dmpInitialize();
    if (status != 0) {
        Serial.print(F("DMP initialization failed (code "));
        Serial.print(status);
        Serial.println(')');
        return;
    }

    if (sensor.dmpGetFIFOPacketSize() != sizeof(fifoPacket)) {
        Serial.println(F("Unexpected DMP packet size"));
        return;
    }

    pinMode(interruptPin, INPUT);
    const int interruptNumber = digitalPinToInterrupt(interruptPin);
    if (interruptNumber == NOT_AN_INTERRUPT) {
        Serial.println(F("DMP interrupt pin is unsupported"));
        return;
    }
    sensor.getIntStatus();
    attachInterrupt(interruptNumber, dmpDataReady, RISING);

    sensor.setDMPEnabled(true);
    dmpReady = true;
    Serial.println(F("DMP ready"));
}

void resynchronizeFIFO() {
    fifoCount = 0;
    packetInterrupt = false;
    fifoNeedsReset = !sensor.tryResetFIFO(true);
}

void loop() {
    if (!dmpReady) return;
    if (fifoNeedsReset) {
        resynchronizeFIFO();
        if (fifoNeedsReset) delay(1);
        return;
    }
    if (!packetInterrupt && fifoCount < sizeof(fifoPacket)) return;

    packetInterrupt = false;
    const uint8_t status = sensor.getIntStatus();
    fifoCount = sensor.getFIFOCount();

    if ((status & (1 << MPU6050_INTERRUPT_FIFO_OFLOW_BIT)) || fifoCount >= fifoCapacity) {
        resynchronizeFIFO();
        Serial.println(F("FIFO overflow"));
        return;
    }
    if (fifoCount < sizeof(fifoPacket)) return;

    if (!sensor.readFIFOBytes(fifoPacket, sizeof(fifoPacket))) {
        resynchronizeFIFO();
        return;
    }
    fifoCount -= sizeof(fifoPacket);

    Quaternion orientation;
    VectorFloat gravity;
    float yawPitchRoll[3];
    sensor.dmpGetQuaternion(&orientation, fifoPacket);
    sensor.dmpGetGravity(&gravity, &orientation);
    sensor.dmpGetYawPitchRoll(yawPitchRoll, &orientation, &gravity);

    Serial.print(F("ypr\t"));
    Serial.print(yawPitchRoll[0] * radiansToDegrees); Serial.print('\t');
    Serial.print(yawPitchRoll[1] * radiansToDegrees); Serial.print('\t');
    Serial.println(yawPitchRoll[2] * radiansToDegrees);
}
