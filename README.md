# arduino-tea5767-fm-digital-receiver

An low-cost digital FM radio using TEA5767 module and Arduino microcontroller.

<p  align="center">
  <img src = "Images/FMfront.jpg" width="760"/>

The device is powered by an single 18650 Lithium-Ion battery, supported by a dedicated charging circuit. The system successfully receives FM stations across the standard 87.5 - 108 MHz band and provides control options like manual frequency tuning, preset station selection and mute functionality. The circuit also includes a speaker connected to the board through an amplifier module, which is then linked to a TRRS module. The TRRS module is connected to the TEA5767 via an AUX connection. External speakers or headphones/earphones can also be connected to the TEA5767 module via 3.5mm jack.

Now I started with building many circuits that I could find online with similar components but I find this circuit to be the most simple and cost effective design. It uses mostly modules which are prebuilt, so this circuit can be made on a breadboard too, and it shouldn't be that hard to work with. I got the initial idea after watching an similar project by GreatScott, my design specifically includes features like mute option, preset frequencies, and an much simpler design but still lacks on the option to control the volume of the audio. The power/battery circuit is good enough for an basic project like this.

<p  align="center">
  <img src = "Images/FMback.jpg" width="760"/>

Guide to Build: 
To build the circuit just follow the schematic circuit, for initial testing on breadboard you can just connect the arduino to an host or an clean 5V supply for power should be enough.

<p  align="center">
  <img src = "Hardware/BOM/BOM.jpg" width="760"/>

<p  align="center">
  <img src = "Hardware/Schematics/FMRC.png"  width="760"/>

<p  align="center">
  <img src = "Hardware/Schematics/BTFMRC.png" width="760" />
  
⚠️ Caution : Do not try to use the Radio while your charging the battery. This practice is not recommended for this circuit because the TP4056 lacks load-sharing (power-path) management, which creates safety risks and prevents the battery from charging properly.
