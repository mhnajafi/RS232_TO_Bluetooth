# RS232 To Bluetooth Adapter

This project is a hardware converter that bridges RS232 serial communication with Bluetooth wireless connectivity. It allows legacy devices with RS232 ports to communicate wirelessly with modern computers or smartphones.

## Project Structure

- **MCU Code/**: Contains the firmware for the microcontroller (ATmega8).
    - `c.c`: Main application code written in C (likely for CodeVisionAVR).
    - `HC05.c/h`: Driver library for the HC-05 Bluetooth module.
- **PCB/**:
    - `PCB_Project.PrjPcb`: Altium Designer project file.
    - `PCB4.PcbDoc`: Custom PCB layout integrating the MCU, MAX232 (for level shifting), and HC-05 module.
- **Corel/**:
    - `.cdr` files: Mechanical designs for the enclosure or faceplate, created in CorelDRAW.
- **Picture/**: Photos of the assembled device.

## Features

- **Protocol Conversion**: Bidirectional data transfer between wired RS232 and wireless Bluetooth SPP (Serial Port Profile).
- **Embedded Control**: Uses an ATmega8 microcontroller to manage the data flow and configure the Bluetooth module.
- **Status Indication**: Includes LEDs (controlled by PORTD.3/4) to indicate connection status or data activity.
- **Command Mode**: Can configure the HC-05 module via AT commands (implied by `HC05.h`).

## Usage

1. **Hardware**:
   - Fabricate the PCB using the files in `PCB/`.
   - Assemble the components: ATmega8, HC-05, MAX232 (or similar), and connectors.
   - Solder the enclosure parts defined in `Corel/`.
2. **Firmware**:
   - Open the project in CodeVisionAVR.
   - Compile `c.c` and upload the hex file to the ATmega8.
   - Fuse bits should be set for the appropriate clock frequency (e.g., 8MHz internal or external crystal).
3. **Operation**:
   - Connect the DB9 connector to an RS232 device.
   - Power the adapter on.
   - Pair your Bluetooth device (PC/Phone) with the HC-05 (default PIN typically `1234`).
   - Open a serial terminal on the host to send/receive data.

## Gallery

![Device View 1](Picture/IMG_8045.JPG)
![Device View 2](Picture/IMG_8046.JPG)
![Device View 3](Picture/IMG_8047.JPG)
![Device View 4](Picture/IMG_8048.JPG)
![Device View 5](Picture/IMG_8050.JPG)
![Device View 6](Picture/IMG_8051.JPG)
