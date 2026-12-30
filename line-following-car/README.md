# Line-Following Car

Code for a LEGO-built line-following robot car controlled by an **Arduino Nano**.

## Project layout

```
firmware/
  line_follower/
    line_follower.ino   # Main sketch loaded onto the Nano
    sketch.yaml         # arduino-cli build profile (Nano board settings)
  line_follower_reverse_turn/
    line_follower_reverse_turn.ino   # Alternative version: reverses a wheel when turning
    sketch.yaml
  motor_test/
    motor_test.ino      # Optional check: runs each motor forward and backward
    sketch.yaml
docs/
  parts.md              # Parts list (electronics)
  wiring.md             # Sensor and motor pin assignments
```

## How it works

Two downward-facing line sensors sit on either side of a black line:

- **Both on white (or both on black)** → drive straight.
- **Left sensor on black** → turn left (left wheel stops, right wheel moves forward).
- **Right sensor on black** → turn right.

Extra behaviors to keep the LEGO drivetrain reliable:

- **Stable sensor reads** — each sensor is sampled 5 times and majority-voted to filter noise.
- **Kickstart** — when a motor starts from a stop it's briefly driven at a higher speed to overcome friction.
- **Startup flash** — the built-in LED flashes three times each time the Nano starts, which makes unexpected restarts easy to spot.

All speeds and timings are constants at the top of the sketch for easy tuning.

### Alternative version: reverse when turning

`firmware/line_follower_reverse_turn` is identical to `line_follower` except for turning: the inside wheel runs backward (at `REVERSE_SPEED`, which starts equal to `RUN_SPEED`) instead of stopping, so the robot turns more sharply. It uses the same wiring, pins, speeds and startup flash, so you can switch between the two by uploading the other sketch, with no hardware changes.

### Motor test

`firmware/motor_test` is an optional check before the sensors and wheels go on. It runs the left motor, then the right, then both, each forward for 2 seconds and then backward for 2 seconds, and repeats. The built-in LED flashes once before the left motor's test, twice before the right's and three times before both. Upload `line_follower` again afterwards.

## Uploading to the Nano

### Arduino IDE

1. Open `firmware/line_follower/line_follower.ino`.
2. **Tools → Board → Arduino AVR Boards → Arduino Nano**.
3. **Tools → Processor** → `ATmega328P` (try `ATmega328P (Old Bootloader)` if the upload fails — common on clones).
4. Select the port under **Tools → Port** and click **Upload**.

### arduino-cli

```sh
arduino-cli core install arduino:avr
cd line-following-car/firmware/line_follower
arduino-cli compile --profile nano
arduino-cli upload  --profile nano -p /dev/cu.usbserial-XXXX
```

Use `--profile nano-old-bootloader` for Nano clones with the older bootloader. Run `arduino-cli board list` to find the port.

## Parts and wiring

- Parts list: [docs/parts.md](docs/parts.md)
- Pin assignments: [docs/wiring.md](docs/wiring.md)
