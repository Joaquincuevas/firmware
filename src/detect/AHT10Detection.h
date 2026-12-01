#pragma once

#include <stdint.h>

// An AHT10/AHT20 answers a bare one-byte read with its status byte. The NCP5623 LED driver at the same address is
// write-only, so that read returns nothing or the undriven bus value 0xFF.
constexpr bool isAhtStatusRead(int bytesRead, uint8_t status)
{
    return bytesRead == 1 && status != 0xFF;
}
