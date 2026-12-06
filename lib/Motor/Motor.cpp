#include "Motor.h"

const int MIN_PWM = 70;

// setting PWM properties
const int freq = 5000;
const int resolution = 8;

Motor::Motor(uint8_t pwmPin, uint8_t in1Pin, uint8_t in2Pin) {
    _pwmPin = pwmPin;
    _in1Pin = in1Pin;
    _in2Pin = in2Pin;
}

void Motor::init() {
    if (!ledcAttach(_pwmPin, freq, resolution)) {
        Serial.println("PWM attach failed");
        while (true) delay(1000);
    }
    pinMode(_in1Pin, OUTPUT);
    pinMode(_in2Pin, OUTPUT);
}

void Motor::setSpeed(int speed) {
    speed = constrain(speed, -255, 255);

    if (speed == 0) {
        digitalWrite(_in1Pin, LOW);
        digitalWrite(_in2Pin, LOW);
        ledcWrite(_pwmPin, 0);
        return;
    }

    int duty = map(abs(speed), 1, 255, MIN_PWM, 255);

    if (speed > 0) {
        digitalWrite(_in1Pin, HIGH);
        digitalWrite(_in2Pin, LOW);
    } else {
        digitalWrite(_in1Pin, LOW);
        digitalWrite(_in2Pin, HIGH);
    }

    ledcWrite(_pwmPin, duty);
}