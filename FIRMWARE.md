# Smart Green Building · Arduino Uno

[Open the sketch](SmartGreenBuilding.ino) · [Project overview](../README.md)

This reconstruction implements the documented prototype behavior. The original demonstration sketch was unavailable. The pin assignments, servo sweep, log timing and error handling are implementation choices. Check them against the actual hardware. The existing readings.csv is a historical sample, not output from this revision.

## Setup

1. Keep SmartGreenBuilding.ino in a folder named SmartGreenBuilding. Open the sketch in Arduino IDE.
2. Install OneWire by Paul Stoffregen, DallasTemperature by Miles Burton and Servo by Arduino. Select Arduino Uno and the correct port.
3. Check the pin map and driver polarity with the fan disconnected. Test servo travel with the linkage detached. Adjust ANGLES to suit your mechanism.
4. Upload the sketch. Open Serial Monitor at 9600 baud. The first row contains the CSV column names.

| Uno pin | Assumed connection |
| --- | --- |
| D2 | Reference room DS18B20 data |
| D4 | Insulated room DS18B20 data |
| D7 | Fan driver logic input, active HIGH by default |
| D8 | Servo signal for the four linked slats |

Use one externally powered DS18B20 per bus with a separate 4.7 kΩ pull-up from each data line to 5 V. A shared sensor bus requires a different addressing scheme. Use a suitable external fan driver and a supply rated for each load. Keep a common ground for non-isolated control signals. Never power the fan or servo from a GPIO pin. Set FAN_ACTIVE_HIGH to false for an active-low module.

## Functional checks

| Test | Expected behavior |
| --- | --- |
| Insulated room warms through 29, 30, 31 °C from a cold start | OFF, ON, ON |
| Insulated room cools through 29, 28, 27 °C | ON, OFF, OFF |
| Reference reading fails | Reference and difference show NA. Fan control continues. |
| Insulated reading fails | Insulated and difference show NA. Fan output turns off for this demonstration. |
| Timer reaches 0, 15, 30, 45, 60 seconds | Servo commands 10°, 40°, 70°, 40°, 10° independently of fan state. |

The two sensors convert concurrently. The sketch requests a pair every second and reads it after 800 ms. Elapsed time is whole seconds since startup. The difference is reference minus insulated temperature. Servo angles are commands, not measured positions.

Exactly 85 °C is treated as a possible sensor startup reading in this room-temperature experiment. The fan-off fault policy is intended for a tabletop demonstration only. Do not rely on this sketch for equipment protection.

## Validation

The control logic was tested on a computer using simulated sensor values, time and outputs. Arduino board compilation and physical hardware testing remain pending.
