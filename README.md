# PCB Metronome

A functional metronome designed by Jakub Rudnicki with a  with a custom PCB and Arduino Nano board. 

## Folder structure
- `Arduino metronome library.pretty/` - .mod files for some of the components used in the project
- `digitalMetronomeGerbers/`          - Manufacturing files for the PCB
- `footprints/`                       - footprints, 3d models and symbols for components used in project
- `ArduinoMetronome.ino/`             - Firmware code
- `digitalMetronomeGerbers.zip/`      - Zipped folder with manufacturing files.   

## Features
- **Controls:** Tactile buttons for tempo adjustment and stop function, potentiometers for volume and contrast control
- **Output:**   Piezo buzzer for auditory beat indicatotion
- **Power:**    3,6V 18650 battery, conversion to 5V by a boost converter

## Hardware Overview
- **Microcontroller:**      ATmega328P / Arduino Nano board 
- **PCB Design Software:**  KiCad
- **Layers:**               2-layer PCB

## Getting Started

### 1. Manufacturing the PCB
Upload the `.zip` file (or the files inside the `gerbers/` folder) directly to your preferred PCB manufacturer (such as JLCPCB or PCBWay).

### 2. Uploading the Firmware
1. Open the `.ino` file inside the Arduino project folder using the **Arduino IDE**.
2. Select your board and COM port under **Tools**.
3. Click **Upload**.

> [!NOTE]
> **Power Supply Alternative:**  If you run into trouble with the power section, you can skip those components and wire in an off-the-shelf 5V boost converter module instead.