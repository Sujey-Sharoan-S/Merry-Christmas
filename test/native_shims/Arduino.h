// Minimal Arduino.h shim for native (desktop) unit tests.
// Provides only the types and macros used by project headers.
#pragma once

#include <stdint.h>
#include <stddef.h>

#ifndef PROGMEM
#define PROGMEM
#endif

#ifndef pgm_read_byte
#define pgm_read_byte(addr) (*(const uint8_t *)(addr))
#endif
