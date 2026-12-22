# Arduino Night Light

A 3D-printed house that lights up when the room gets dark. Flip a switch to keep the white LED on while the room is still bright. Lift the house off its magnetic base to reach the electronics.

| Bright room · automatic | Dark room · automatic | Bright room · manual override |
|:---:|:---:|:---:|
| ![Unlit house in a bright room](bright.png) | ![House glowing as the room darkens](dark.png) | ![House lit with the room lights on](override.png) |
| LED off · 00:20 | LED on · 00:22.8 | LED on · 00:08.5 |

The LED is **white**. The camera gave it a blue tint. [Watch the full test](light-test.mp4) · [See inside the base](switch-and-interior.mp4)

[Download the complete build kit](NightLight-Kit.zip) · Includes all three sketches in Arduino-ready folders, CAD files, diagrams and videos.

## Before you start

I built this for students who enjoy making things and have a little experience with Arduino and basic circuits. You can send the STL files straight to a print service. If you know some SOLIDWORKS, try modelling your own mushroom, favourite character or another shape. Keep the base accessible and leave the sensor a clear view of the room.

[Materials](#materials) · [Printing](#1-print-the-enclosure) · [Wiring](#2-wire-the-breadboard) · [Check wiring](#check-your-wiring) · [Assembly](#3-fit-the-parts) · [Hysteresis](#4-why-my-first-build-flashed) · [Calibration](#5-calibrate-your-sensor) · [Code](#6-upload-the-night-light-code) · [Results](#7-test-the-finished-lamp) · [Ask a question](#questions-and-contact)

## Materials

| Part | Quantity | What to look for |
|---|---:|---|
| Classic Arduino Nano | 1 | 5 V board with headers fitted |
| USB data cable | 1 | Match the connector on your Nano |
| Breadboard | 1 | 400 tie points, with power rails |
| Light sensor module | 1 | 5 V compatible with an LDR (light-dependent resistor) and VCC, GND, DO and AO pins |
| White LED | 1 | Two leads, suitable for a breadboard |
| Resistor | 1 | 220 Ω in series with the LED |
| Three-terminal toggle switch | 1 | SPDT, maintained ON–ON, e.g. MTS-102 |
| Dupont jumper wires | 1 small set | About 10 assorted wires plus suitable leads for the switch terminals |
| Black electrical tape | 2 small pieces | Cover the board indicators |
| House and base | 1 each | Translucent house, opaque base |
| Window inserts | 8 | Transparent, two per wall in the supplied model |
| Disc magnets | 8 | 3 mm diameter × 1 mm thick, four pairs |
| Hot glue gun and glue sticks | 1 set | Fix the windows and magnets |
| Computer with Arduino IDE | 1 | Arduino AVR Boards support, no extra sketch libraries |

### Optional tools for a permanent build

The breadboard version works without soldering or drilling. I would use these for the next version.

| Item | Quantity | Purpose |
|---|---:|---|
| Soldering iron with stand, electronics solder and fume extraction | 1 set | Solder the switch leads and permanent connections after testing |
| Perfboard, insulated hookup wire, wire cutters and strippers | 1 set | Replace loose jumpers with shorter wires below the windows |
| Heat-shrink tubing | Assorted sizes | Insulate exposed joints on the switch |
| Mini rotary tool or small drill, suitable bit, clamp and eye protection | 1 set | Mount the switch in a printed base without a hole |
| Callipers | 1 pair | Measure the switch bushing before drilling or editing the CAD |

**Power for a first build.** Use USB throughout this guide. My prototype also had a covered two-cell holder and two 18650 cells labelled 3.7 V, 9250 mWh each. These are shown for reference. Leave the battery leads disconnected and insulated. For portable use, choose a protected USB supply compatible with your board. [Battery safety background](https://publications.aap.org/aapnews/news/10440/Health-Alerts-ATVs-trumpets-furniture-and-more)

## 1. Print the enclosure

| [House](house.stl) | [Base](base.stl) | [Window insert](window.stl) |
|:---:|:---:|:---:|
| ![House and roof](house.png) | ![Open base](base.png) | ![Window insert](window.png) |
| 105 × 105 × 96.17 mm | 105 × 105 × 33 mm | 10 × 18 × 1.5 mm |

These views come from the STL meshes. Each view is scaled independently. Dimensions are overall extents rounded to 0.01 mm where needed, assuming millimetres. Check the scale before printing.

I designed these parts in SOLIDWORKS and had them printed by a service. I specified the optical effect and do not know the exact polymers. Ask for a shell that diffuses light, a base that blocks it and windows you can see through. A small test print lets you check light transmission before ordering the full house.

1. Download the three STL files above. Open them in a slicer or send them to a print service. Check that the base is 105 mm across.
2. Test one window before making all eight. It should sit against the inner rim without falling through the opening.
3. For a custom design, check clearance for the board, wires, USB cable and switch before printing. Recalibrate after changing wall thickness, colour or shape.

Download [SolidWorks.zip](SolidWorks.zip) for the editable parts and assembly. Extract all four files into the same folder and open 装配体.SLDASM. The original filenames preserve the assembly references.

## 2. Wire the breadboard

Disconnect USB and the battery before changing any wires. Place the Nano across the centre channel with **USB on the left**. In these drawings, column **1 is on the right**. The two rows of Nano pins occupy **d16 to d2** and **h16 to h2**. If your board is numbered differently, use the Nano pin labels.

**How to read the drawings.** A hole such as `a13` is row a, column 13. In each column, a–e form one group and f–j form another. Green strips show the groups used in that step. A ring marks a connection. Crossing wires do not connect. Keep earlier wires in place as you add each new group. The switch and sensor are drawn enlarged beside the Nano. Only their jumper wires go into the marked holes.

### A. LED and ground

![D9 through 220 ohms to the long leg. Short leg and Nano ground share the upper blue rail.](led.svg)

1. Run a jumper from **a5 (GND)** to the upper blue minus rail. Use one continuous section of the rail for both ground wires.
2. Insert the **220 Ω** resistor between **a13 (D9)** and **a16**. Run a jumper from **b16** to **f22**.
3. Insert the LED’s long leg (+) at **j22** and its short leg (−) at **j21**. The flat edge also marks the negative side. Connect **f21** to the same blue rail.

### B. Toggle switch

![Middle terminal to D3 at a7. One outer terminal to GND at c5. Other terminal unused.](switch.svg)

Connect the **centre terminal** to **a7 (D3)**. Connect **one outer terminal** to **c5 (GND)**. Leave the third terminal free. Swapping which outer terminal you use reverses the lever direction. This selects automatic or always on. It does not disconnect power.

### C. Light sensor

![Sensor viewed from behind with pins pointing down. AO to j12, GND to j3, VCC to j5. DO is unused.](sensor.svg)

| Module pin | Nano pin | Hole |
|---|---|---|
| AO (analogue output) | A1 | j12 |
| GND | GND | j3 |
| VCC on my 5 V-compatible board | 5V | j5 |
| DO (digital output) | Leave disconnected | — |

My module reads **VCC · GND · DO · AO** from the back with the pins pointing **up**. In the drawing the pins point **down**, so the order is reversed. Always match the printed labels on your own board.

[Full breadboard overview with battery holder](wiring.svg) · [Large PNG](wiring.png)

The prototype holder’s red lead goes to VIN at j2 and its black lead goes to the common blue rail. **Leave both disconnected for the USB tests.**

> The [classic Nano pinout](https://content.arduino.cc/assets/Pinout-NANO_latest.pdf) specifies 7–12 V at VIN. Two cells alone do not establish the holder voltage or protection. Never feed a two-cell series pack into 5V. If leads heat up, stop using the circuit until the fault is resolved.

### Check your wiring

Before fitting the house, download [WiringCheck.ino](WiringCheck.ino). Keep a copy of your current program. Uploading a test replaces the sketch on the board.

1. Check for bare wires touching and confirm the resistor is in series with the LED. Connect USB only.
2. Open the sketch in Arduino IDE. Allow the IDE to create a matching folder if prompted. Choose **Arduino Nano**, the matching processor and port, then **Upload**.
3. Open **Serial Monitor** at **9600 baud**. Send one uppercase letter at a time. The LED starts blinking automatically.

| Send | Test | Expected result | If it fails |
|---|---|---|---|
| `L` | External LED on D9 | One second on, one second off. Serial alternates between D9 HIGH and LOW. | If the text changes but the lamp stays dark, unplug USB and check polarity, the resistor, b16–f22 and both ground wires. |
| `S` | Flip the switch twice | The LED stays off. D3 changes between HIGH (open, automatic) and LOW (grounded, always on). | Always HIGH suggests a missing ground or wrong terminal. Always LOW suggests D3 is permanently grounded. Check the centre lug. |
| `A` | Cover the sensor, then uncover it | The LED stays off. A1 changes repeatedly between two different ranges. Write down which direction means darker. | Check AO versus DO, VCC, GND and A1. Move the sensor away from board indicators. |

**Why test separately?** The switch test reads D3 directly, even if the LED is backwards. The sensor test keeps the lamp off so it sees the room alone. After all three pass, fit the enclosure, run the calibration sketch in step 5 and restore the main sketch in step 6.

## 3. Fit the parts

<a href="interior.jpg"><img src="interior.jpg" width="390" alt="House lifted off the base, with the two-cell holder on the left and the breadboard on the right"></a>

The battery holder sits on the left and the breadboard on the right. The green and yellow wires run out to the toggle switch. The photo shows the prototype during testing, with a loose exposed wire at the front. Disconnect power and insulate and secure all loose ends before powering the circuit.

1. Dry-fit the windows from inside. Put a small bead of hot glue around each edge, keeping the clear centre clean.
2. Pair up the eight magnets. Mark the backs while each pair is attached, then separate them. Glue one magnet into each corner of the base and the matching one into the house with the attracting faces exposed. Check polarity before gluing. Let the glue cool before closing the case. Keep loose magnets away from children and pets.
3. Cover the Nano’s red indicator and the sensor module’s green indicator with black electrical tape. Leave the round sensing surface and the white LED uncovered.
4. Route wires below the windows. Face the sensor towards ambient light and away from the LED. Check that the lid closes without pinching any leads. Keep USB access for the next steps.

## 4. Why my first build flashed

I noticed the problem when I tested the lamp with the house fitted. Light from the LED bounced off the inside walls and reached the sensor. The lamp was changing its own reading even though the room stayed dark.

On my module, **a higher A1 reading means less light**. Your sensor board may behave the other way round. The light-dependent resistor and a fixed resistor form a voltage divider. Swapping their positions reverses how the output voltage changes with light. Use the cover test above to find your direction, then follow step 5 if you need to reverse the reading.

Imagine a single switching point of 500. In a dark room the sensor reads 600, so the LED turns on. Reflections bring the reading down to 480, so it turns off. The reading returns to 600 and the cycle repeats.

I fixed this by using **hysteresis**. The lamp needs a different reading to switch off than it needed to switch on. I chose **560 and 400** by testing my own module under the lights at home. The sequence below illustrates the idea with example readings.

| What changes | A1 | What the program does |
|---|---:|---|
| Room gets dark | 600 | Above 560, turn on |
| LED light reflects inside | 480 | Keep the LED on |
| Room lights come on | 350 | Below 400, turn off |
| Room dims a little | 480 | Keep the LED off |

The same reading of **480** can give either result. Between 400 and 560, including both ends, the program remembers its last automatic decision. It starts off. If reflected light pushes the reading below 400 each time the LED turns on, the lamp can still flash. Move or shield the sensor first.

## 5. Calibrate your sensor

Open [Calibrate.ino](Calibrate.ino) in Arduino IDE. This temporary sketch lets you change the lamp without changing the room lighting. Uploading it replaces the current sketch on the Nano. Keep a copy of your main sketch.

1. Connect USB. Select **Arduino Nano** under Arduino AVR Boards, select the correct port and processor, then click **Upload**.
2. Open **Serial Monitor** at **9600 baud**. Send `0` to turn the LED off. Cover and uncover the sensor. Check that A1 rises in darkness. If it falls, use `1023 - analogRead(lightSensorPin)` in the main sketch and `1023 - analogRead(sensorPin)` in the calibration sketch, then upload the calibration sketch again.
3. Fit the house as it will be used. In a bright room, send `0`, wait a second and record the range for five seconds. Send `1` and repeat. The calibration sketch ignores the toggle switch.
4. Repeat in a dark room. Compare the two readings in each row to see how much the LED affects the sensor.

| Room | LED off, send 0 | LED on, send 1 |
|---|---:|---:|
| Bright, example | 320–350 | 270–310 |
| Dark, example | 590–630 | 460–490 |
| Your bright room | ___ | ___ |
| Your dark room | ___ | ___ |

These are illustrative ranges. Pick the **turn-on** threshold between the bright and dark ranges in the LED-off column (350 < 560 < 590). Pick the **turn-off** threshold in the LED-on column (310 < 400 < 460). Keep the turn-off threshold lower than the turn-on threshold. Leave room for noise and repeat near dusk. If the ranges overlap, change the sensor position or add a small opaque divider and repeat the test.

## 6. Upload the night-light code

Open [NightLight.ino](NightLight.ino). Replace these two values with your results, then upload it to replace the calibration sketch.

```cpp
const int DARK_THRESHOLD = 560;   // Turn on above this value
const int LIGHT_THRESHOLD = 400;  // Turn off below this value
```

- **Setup** configures D9 as an output, enables the D3 pull-up and starts serial output at 9600 baud.
- **Manual override** checks D3 first. Grounding it forces the light on and pauses sensor readings. The last automatic decision stays in memory.
- **Automatic mode** reads A1 and updates `static bool ledState` only when a threshold is crossed. Each loop includes a 200 ms delay.

## 7. Test the finished lamp

Start with D3 open. Dim the room and check the light stays on after the first reflection. Brighten the room and check it switches off. Flip the switch in bright light, then return to automatic. Test again with the house fully closed.

The **white LED** looks blue on camera. With the lamp on, some of the jumper wires cast shadows through the walls, especially near the front windows.

- [Full light test · 26 s](light-test.mp4) — Watch the toggle switch first, then compare the room lighting at 00:20 and 00:22.8.
- [Switch test and internal layout · 13 s](switch-and-interior.mp4) — At about 00:10, I lift the house off the base to show the wiring.

Both clips are silent. The three frames above come from the first clip.

### If something goes wrong

| Symptom | First check |
|---|---|
| LED never lights | Try manual mode. Check LED polarity, the series resistor and common ground. |
| A1 barely changes | Check AO goes to A1, remove tape from the sensing surface and check the module supply. |
| Serial output stops | Return D3 to the open position in the main sketch. |
| Flashes only with the cover on | Compare LED-on and LED-off readings with the cover fitted. Block the direct light path and retest. |

## What I would change next

1. **Keep wire shadows out of the windows.** I can see the jumper wires through the walls when the lamp is on. I would test the layout on the breadboard, then transfer it to perfboard with short soldered wires along the base. I would insulate the joints and repeat the three wiring checks before closing it.
2. **Give the switch a permanent home.** The prototype switch hangs from two leads. I would measure the threaded bushing and add a hole in SOLIDWORKS, allowing space for the nut, terminals and wires. For an existing print, remove all electronics and batteries, clamp the empty base, wear eye protection and use a small drill or rotary tool with a suitable bit. Clear away chips before refitting the switch and tightening its nut.
3. **Separate the lamp from the sensor.** I would try a small opaque divider that blocks light from the LED while leaving the sensor open to the room. I would compare A1 with the LED off and on under identical lighting before and after adding it. A smaller difference means less feedback.
4. **Make the base easier to service.** I would add a removable board mount, a USB opening and a channel for the switch wires. That would let me recalibrate the assembled lamp without trapping wires under the magnetic lid.
5. **Check different rooms.** I chose 560 and 400 at home. I would repeat the four calibration readings at dusk, under a desk lamp and beside a window, then check for repeated switching with the house closed.

## Questions and contact

Building your own version? [Ask me a question on GitHub](https://github.com/H6an8y/Arduino-Night-Light/issues/new) or [browse existing questions](https://github.com/H6an8y/Arduino-Night-Light/issues). I can reply in English or Chinese.

Please include the step you reached, your board and sensor model, what you expected and what happened. For wiring questions, add a clear photo and the results of `L`, `S` and `A`. For flickering, include the four readings from step 5. Issues are public, so leave out personal information.
