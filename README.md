# Controllable Relay
This is controllable relay that can be controlled via RS485 communication interface. It is based on RP2040 microcontroller and uses Zephyr Real-Time Operating System (RTOS).

## System Overview
The hardware of the board consists of three major blocks:
- Microcontroller block: This block is responsible for the overall operation of the board. It consists of an RP2040 microcontroller and its associated peripherals.
- Relay block: This block is responsible for switching the load. It consists of a relay, switching and protection circuitry.
- Communication block: This block is responsible for the communication interface of the board. It consists of a transceiver and an RS485 interface.

![System Overview](images/system_design.png)
### Schematic Diagram
![Schematic Diagram](images/schematic_diagram.png)

## System Design
The device is a modbus device and recieves commands via modbus over RS485. The cuurent commands supported are reading and writing holding registers.
The current capabilities of the device include:
- Control the state of the relays.
- Toggle the state of the relays.
- Read the current state of the relays.

The current register map of the device:
| Modbus Command | address | Description |
| -------- | -------- | -------- |
|  0x03 | 0x00 | Read the state of the first relay channel. 0 represents the relay is disconnected and 1 represents the relay is connected.|
|  0x03 | 0x10 | Read the state of the second relay channel. 0 represents the relay is disconnected and 1 represents the relay is connected.|
|  0x06 | 0x00 | Write the state of the first relay channel. The only values accepted are 0 and 1, all other values are ignored. 0 represents the relay should be disconnected and 1 represents the relay should be connected.|
|  0x06 | 0x01 | Toggle the state of the first relay channel. The  value to write is ignored.|
|  0x06 | 0x10 | Write the state of the second relay channel. The only values accepted are 0 and 1, all other values are ignored. 0 represents the relay should be disconnected and 1 represents the relay should be connected.|
|  0x06 | 0x11 | Toggle the state of the second relay channel. The  value  to write is ignored.|

## Requirement
- Zephyr-RTOS (Tested with v4.4.0) but should be compatable with and version greater v4.0.
- west (Tested with 1.5.0)
- Zephyr-sdk (Tested with 1.0.1)

## Getting started
west init -m 
 west config build.board rpi_pico/rp2040 