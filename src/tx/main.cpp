#include <Arduino.h>
#include "Radio.h"
#include "Joystick.h"
#include "protocol.h"
#include "board.h"

Radio radio(PIN_CE, PIN_CSN);
Joystick joystick(PIN_JOY_X, PIN_JOY_Y);

void setup() {
    Serial.begin(115200);

    if (!radio.init(true)) {
        Serial.println("radio failed");
        while (1) delay(1000);
    }
    Serial.println("role: TX");
}

int axisToSpeed(int raw) {
    int offset = raw - 2048;
    if (abs(offset) < 400) return 0;
    return constrain(map(offset, -2048, 2048, -255, 255), -255, 255);
}

void loop() {
    Packet packet;
    packet.z = axisToSpeed(joystick.readY());
    packet.x = axisToSpeed(joystick.readX());
    radio.send(packet);

    Serial.printf("z=%d x=%d\n", packet.z, packet.x);
    delay(50);
}