# arduino-tea5767-fm-digital-receiver

A compact, breadboard-friendly FM radio built around an **Arduino Nano** and a **TEA5767** FM receiver module covering **87.5–108 MHz**, powered by a rechargeable **18650 Li-ion** battery. It supports manual tuning, preset station selection, mute control, frequency readout on a **16x2 I²C LCD**, and audio output to both a built-in speaker and external headphones/speakers via a **3.5mm jack**.<br><br>

## About & Design Notes
Inspired by a similar GreatScott project, this design focuses on simplicity, low cost, and prebuilt modules so it is easy to assemble and test on a breadboard.

- **Key Features:** Manual frequency tuning, station presets, mute toggle, live frequency display on a 16x2 LCD, standalone speaker output, and a 3.5mm jack for earphones/external speakers.
- **Design Trade-offs:** Keeps wiring simple and modular, though it currently lacks hardware/software volume control, and the 3.7V-to-5V boost power stage is basic rather than ultra-high efficiency.

## Build Guide

### Power & Audio Architecture
- **Power Stage:** A single **18650 Li-ion** cell pairs with a **TP4056** USB charging module, an **MT3608** boost converter stepping 3.7V up to a regulated **5V** rail, and a **master power switch** to turn the system on or off.
- **Control & Display:** The **Arduino Nano** communicates with both the **TEA5767** module and the **16x2 LCD** over **I²C**.
- **Audio Path:** The TEA5767's line-level output is too weak to drive a speaker directly. An **AUX/TRRS breakout module** routes the audio signal into an **amplifier module** (verify whether yours is an **LM386** audio amp or **LM385** reference/regulator) to drive the standalone speaker, while the TEA5767's onboard **3.5mm jack** remains available for headphones or external speakers.

### Assembly Steps
1. **Bench / Breadboard Test First:** Follow the schematic and power the **Arduino Nano** via USB or a clean **5V** supply first to verify I²C communication (LCD + TEA5767), tuning buttons, and audio before wiring the full battery/boost stage.
2. **Wire Power & I²C Buses:** Connect the 18650 cell through the **TP4056**, **MT3608** (set to **5V**), and **master power switch**, then wire `5V`, `GND`, `SDA`, and `SCL` across the Arduino Nano, 16x2 LCD, and TEA5767.
3. **Connect Audio Stage:** Wire the TEA5767 audio output through the **TRRS module** into the **amplifier module** and **speaker**, keeping ground references common to reduce hum/noise.
4. **Flash & Test:** Upload your sketch from `firmware/main.ino`, switch on power, and test manual tuning, presets, mute, LCD display, and both speaker and 3.5mm jack outputs.

<p align="center">
  <img src="Images/FMfront.jpg" width="400" height="300"alt="Image 1"/>
   &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;
  <img src="Images/FMback.jpg" width="400" height="300" alt="Image 2"/>
</p>

The device is powered by an single 18650 Lithium-Ion battery, supported by a dedicated charging circuit. The system successfully receives FM stations across the standard 87.5 - 108 MHz band and provides control options like manual frequency tuning, preset station selection and mute functionality. The respective frequency is displayed on the 16x2 LCD present in the circuit. The circuit also includes a speaker connected to the board through an amplifier module, which is then linked to a TRRS module. The TRRS module is connected to the TEA5767 via an AUX connection. External speakers or headphones/earphones can also be connected to the TEA5767 module via 3.5mm jack.

Now I started with building many circuits that I could find online with similar components but I find this circuit to be the most simple and cost effective design. It uses mostly modules which are prebuilt, so this circuit can be made on a breadboard too, and it shouldn't be that hard to work with. I got the initial idea after watching an similar project by GreatScott, my design specifically includes features like mute option, preset frequencies, and an much simpler design but still lacks on the option to control the volume of the audio. The power/battery circuit is good enough for an basic project, but not super efficient.

# Guide to Build: 
To build the circuit just follow the given schematic circuit, for initial testing on breadboard you can just connect the arduino to an host or an clean 5V supply for power should be enough.

<p  align="center">
  <img src = "Hardware/Schematics/FMRC.png"  width="760"/>

The 16x2 LCD and the TEA5767 module use I²C Communication with Arduino Nano. For audio output, the TEA5767 offers an female jack connection where an external speaker or earphone can be connected. For betterment I decided to add an standlone speaker to the circuit, for this I have used an TRRS module which basically converts the aux connection between the TEA5767 (audio output) into pin connection which is then connected to an LM385 Amplifier Module for boosting the audio output because the TEA5767's line-level output is too weak to drive a speaker directly. The amplified output is then delivered to a standalone speaker.

The circuit is powered by a rechargeable 18650 lithium-ion battery, making the entire system portable and sustainable.

<p  align="center">
  <img src = "Hardware/Schematics/BTFMRC.png" width="760" />

The power management system consists of three key components: a TP4056 charging module that enables USB recharging of the battery, an MT3608 boost converter that efficiently converts the battery's 3.7V to a stable 5V for all components, and a master power switch that controls system operation (on/off).
  
#### ⚠️ Caution : Do not try to use the Radio while your charging the battery. This practice is not recommended for this circuit because the TP4056 lacks load-sharing (power-path) management, which creates safety risks and prevents the battery from charging properly.

# Bill Of Materials (BOM)  : 
<p  align="center">
  <img src = "Hardware/BOM/BOM.jpg" width="760"/>

- Editable spreadsheet: [`Hardware/BOM/BOM.xlsx`](hardware/bom.xlsx)
- Printable copy: [`Hardware/BOM/BOM.pdf`](docs/bom.pdf)

# Firmware :

### Initial Steps
1. Open `Firmware/FMR.ino` in Arduino IDE.
2. Select your **Board** and **Port**, then click **Upload**.

### Libraries Used
- **`Wire.h`** — Built-in with Arduino IDE
- **`<LiquidCrystal_I2C.h>`** — Install via **Library Manager**
- **`<TEA5767>`** — Download ZIP from `<https://github.com/mroger/TEA5767>`
