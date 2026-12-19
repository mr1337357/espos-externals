# Bugs found in `apps/src/ds1302.c`

DS1302 (bit-banged RTC) reader app. Scanned 2026-12-18.

## Real bugs

### 1. `bcd2int()` does not mask the high nibble — flag bits corrupt the value (lines 110-114)

```c
uint8_t out = 10 * (bcd>>4) | (bcd&0x0F);
```

`(bcd>>4)` is used as the "tens" digit without masking to 4 bits. If the
register carries status bits in bits 4-7 the result is wrong. Concrete
example: with the DS1302 in 12-hour mode, the hour register value
`0x41` (01 + PM flag) converts to `10*4 + 1 = 41` instead of `1`.
Callers only mask bit 7 of the *seconds* byte (`read_byte() & 0x7F`);
minutes/hour/day/month are passed in raw. Should be
`10 * ((bcd>>4)&0x0F) | (bcd&0x0F)` (and callers should mask status bits).

### 2. `GetDateTime()` silently ignores the CH (clock-halt) bit (line 132)

```c
uint8_t second = bcd2int(read_byte() & 0x7F);
```

Bit 7 (CH) is discarded with `& 0x7F` and never checked. A DS1302 is
stopped by default after power-up/reset (CH=0), in which case this app
prints `2000.0.0 0:0:0` as if it were a valid time, with no warning that
the clock is not running. The CH bit should be checked and an error
reported instead of printing a bogus date/time.

### 3. `write_byte()` reconfigures the DAT pin *while SCLK is high* (lines 82-88)

```c
gpio_setOutput(clkfd,1);      // SCLK rising edge — data latched here
usleep(1);
if(i==7)
{
   gpio_set_mode(datfd, GPIO_MODE_INPUT);   // SDA direction change
}
gpio_setOutput(clkfd,0);                    // SCLK falling edge
```

The DS1302 requires SDA to be stable while SCLK is high. Switching the
DAT pin from output to input between the rising and falling edge of the
8th clock can leave the line floating/unpredictable during that window
(and an `ioctl`-based mode change takes variable time, so the SCLK
low-time/period on the last bit becomes unpredictable). The direction
should be changed before raising SCLK for the last bit.

### 4. `read_byte()` samples without a settling delay after the previous SCLK falling edge (lines 93-108)

The first sample (iteration `i=0`) happens immediately after the last
SCLK falling edge of the address byte (end of `write_byte`); the only
"delay" is the time spent in the mode-change `ioctl`. DS1302 data is
clocked out on the SCLK falling edge and the output has finite settling
time. There is no explicit `usleep` between a falling edge and the
sample of the next bit, so a bit may be sampled before it settles. At
minimum add a short delay before each sample.

### 5. `open_gpios()` leaks an already-opened GPIO fd on partial failure (lines 43-58)

If `PIN_CLK` opens successfully but `PIN_DAT` or `PIN_RST` fails (bad
env value / missing `/dev/gpioN`), the function returns -1 without
closing `clkfd` (and `datfd`). The caller (`main`) then exits, so the
leak is short-lived, but the cleanup contract is violated and would
matter if `open_gpios()` were ever reused from a long-running process.

### 6. `gpio_from_env()` treats a non-numeric value as pin 0 (lines 27-41)

```c
index = atoi(name);
if(index < 0) return -1;
```

`atoi("abc")` (and `atoi("")`) return 0, so a typo'd or garbage
`PIN_CLK="abc"` silently opens `/dev/gpio0` — a wrong pin — instead of
failing. A valid-pins range check (or rejecting strings that do not
consist entirely of digits) is needed. Note also that `gpio_open()`
itself accepts any `0 < pin < 999` without validating the pin exists on
the device.

### 7. File descriptors are never closed in `main()` (lines 149-158)

After `GetDateTime()`, `clkfd`/`datfd`/`rstfd` are left open and the
DAT pin is left in input mode with RST low. For a one-shot process this
is mostly harmless, but there is no `cleanup`/`exit` path at all — an
early error in a future extension would also skip it.

## Minor / code-quality issues

- **Dead code**: `int2bcd()` (lines 116-125) is never used — the app is
  read-only, so there is no way to set the time. Either expose a
  set-time path or remove it.
- **Suspicious register defines** (lines 13-15):
  - `DS1302_REG_RAMEND 0xFD` — 0xFD is the DS1302 *write burst*
    command, not the last RAM address (RAM is 0xC0-0xCC); the name is
    misleading.
  - `DS1302_REG_RAM_BURST 0xFE` is the RAM *write* burst command; no
    read-burst address (0xC0) define exists.
  - None of the RAM defines are used.
- **No write-protect awareness**: the register map byte (WP bit) is
  read and discarded ("throwing away write protect flag") without being
  reported; combined with bug #2 there is no diagnostic for a
  misbehaving chip.
- **C99 mixed declarations**: `GetDateTime()` declares `uint8_t second`
  etc. after executable statements (line 132) — fine under C99, but
  inconsistent with the rest of the file and would fail under
  `-std=c89`.
- **Exit code**: `main()` always returns 0, even if the clock was
  stopped or the read was suspect — it should reflect success/failure.

## Verified correct

- Burst-read byte order (sec, min, hr, dom, mon, dow, year, regmap)
  matches the DS1302 datasheet; `0xBE | 0x01` read-burst command is
  correct.
- Data is LSB-first in both `write_byte()` and `read_byte()`.
- The read phase samples *before* clocking, which is correct because
  data is clocked out on the SCLK falling edge (bit 0 is already valid
  after the last falling edge of the address byte).
- `start_transaction()`/`end_transaction()` sequence (SCLK low before
  RST high; RST low at end) matches the DS1302 CS requirement.
- `gpio_open()` fd can be 0 and the `fd < 0` error checks correctly
  accept fd 0.
- `getenv`/`atoi` exist in this libc (`libc/src/env.c`,
  `libc/src/stdlib.c`); `usleep` exists (`libc/src/time.c`).
- GPIO API names (`gpio_open`, `gpio_set_mode`, `gpio_setOutput`,
  `gpio_getInput`) match `libc/inc/espos/gpio.h`.

