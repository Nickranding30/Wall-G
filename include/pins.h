#pragma once
# include <stdint.h>

const int LED_PIN = 2;
const int CE_PIN  = 4;
const int CSN_PIN = 5;

const uint8_t ADDRESS[6] = "NODE1";

const uint8_t CMD_ON  = 1;
const uint8_t CMD_OFF = 0;
const uint8_t CMD_FLASH = 2;