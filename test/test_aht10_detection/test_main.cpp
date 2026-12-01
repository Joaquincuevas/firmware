// Pins isAhtStatusRead() in src/detect/AHT10Detection.h, which ScanI2CTwoWire uses on boards built with HAS_NCP5623
// (RAK4631) to tell an AHT10/AHT20 sensor from the NCP5623 RGB LED driver, both at I2C address 0x38.
// Required: a one-byte read that returns a real status byte means an AHT; no data, or the undriven bus value 0xFF,
// means the write-only NCP5623. Regression guarded (#12217): the AHT10 case was compiled out under HAS_NCP5623, so
// every device at 0x38 on a RAK4631 was taken for an NCP5623 and AHT sensors never produced telemetry.
#include "detect/AHT10Detection.h"
#include <Arduino.h>
#include <unity.h>

void setUp(void) {}
void tearDown(void) {}

// Typical AHT status bytes: calibrated idle (0x18/0x19/0x1C), uncalibrated after power-on (0x08), busy (0x98).
void test_aht_status_bytes_identify_aht()
{
    const uint8_t statuses[] = {0x18, 0x19, 0x1C, 0x08, 0x98, 0x00};
    for (uint8_t status : statuses)
        TEST_ASSERT_TRUE(isAhtStatusRead(1, status));
}

// A write-only NCP5623 does not drive SDA, so a read that completes still returns 0xFF.
void test_undriven_bus_value_means_ncp5623()
{
    TEST_ASSERT_FALSE(isAhtStatusRead(1, 0xFF));
}

// A read that returns no bytes (NACKed read address) also means the NCP5623.
void test_empty_read_means_ncp5623()
{
    TEST_ASSERT_FALSE(isAhtStatusRead(0, 0x18));
    TEST_ASSERT_FALSE(isAhtStatusRead(-1, 0x18));
}

void setup()
{
    UNITY_BEGIN();
    RUN_TEST(test_aht_status_bytes_identify_aht);
    RUN_TEST(test_undriven_bus_value_means_ncp5623);
    RUN_TEST(test_empty_read_means_ncp5623);
    exit(UNITY_END());
}

void loop() {}
