# Smart Green Building

**New Mansoura University · Faculty of Engineering · Team project · December 2026**

How quickly do two rooms warm up under the same light when one has external insulation, adjustable shading and an exhaust fan?

![Two model rooms on the workbench, with adjustable window slats on the insulated room at left](prototype.jpg)

*Left — insulated room with four linked window slats. Right — plain plywood reference room.*
## Prototype Demonstration

A short demonstration of the Arduino-based prototype, servo-driven window shading, and automatic ventilation system.


https://github.com/user-attachments/assets/268cfb5c-06b6-4918-a57a-36df37dff62f


## My contribution

I handled the electronics and Arduino programming, including temperature monitoring, servo timing and fan control. I also helped design and assemble the two rooms.

## How we built the comparison

We used a plain plywood room as the reference. On the second room, we placed spray foam between the original walls and a white-painted plywood shell. Adding the insulation on the outside kept the interior dimensions equal.

The Arduino Uno runs two independent controls. The window slats move on a timer, while the exhaust fan responds to the temperature inside the insulated room.

| Component | Function |
| --- | --- |
| Two DS18B20 temperature sensors | Measure the temperature in each room so we can compare readings at the same time. |
| One servo motor | Tilt all four linked window slats every 15 seconds. |
| Exhaust fan | Start at 30 °C and stop when the insulated room cools to 28 °C. |

### Why use two fan thresholds?

At 29 °C, the fan can be on or off. If the room is warming up from 28 °C, the fan stays off. If the room is cooling down from 30 °C, it keeps running. This 2 °C gap, called hysteresis, prevents rapid switching near a single threshold.

## Sample readings

[View the five recorded readings in CSV format](readings.csv)

| Elapsed time | Reference | Insulated | Reference − insulated |
| ---: | ---: | ---: | ---: |
| 15 s | 19.06 °C | 19.06 °C | 0.00 °C |
| 16 s | 19.12 °C | 19.06 °C | +0.06 °C |
| 17 s | 19.12 °C | 19.06 °C | +0.06 °C |
| 18 s | 19.12 °C | 19.06 °C | +0.06 °C |
| 19 s | 19.06 °C | 19.12 °C | −0.06 °C |

The fan stayed off and the slats remained at 10° throughout this excerpt. The temperature difference changed sign, and neither room reached the fan threshold. These five readings illustrate the logging process. They are too brief to establish a cooling benefit.

## Next experiment

Run repeated heating trials under the same light, starting both rooms at the same temperature. Compare the warming rate and peak temperature, then repeat with shading and ventilation enabled separately to isolate their effects.
