# Car Black Box System

## Overview
The Car Black Box System is an embedded project developed using the **PIC16F877A microcontroller**. Its primary purpose is to monitor and record critical vehicle events such as speed, gear status, and time, similar to a flight data recorder (black box) for an automobile.

The system utilizes an **RTC (DS1307)** for real-time clock management, an **external EEPROM** for permanent, non-volatile event storage, and a **16x2 Character LCD** for dashboard display and menu navigation. It provides features like event logging, viewing, deleting, downloading logs via UART, and password-protected menu access. This makes it highly useful for vehicle monitoring, driver behavior tracking, and accident analysis.

## Features
- **Dashboard Display**: Real-time display of time, vehicle speed (using ADC), and gear status.
- **Event Logging**: Automatically logs vehicle events into the external EEPROM with timestamp data from the RTC.
- **Password Protection**: Secure login system to access administrative menus.
- **View/Clear/Delete Logs**: Read stored logs on the LCD, clear all logs, or delete specific logs.
- **Download Logs**: Transmit stored logs via UART to a PC (e.g., using Tera Term) for external review.
- **Set Time**: Update the real-time clock.
- **Change Password**: Update the system access password securely.

## What I Worked With
- **I2C**: DS1307 RTC and external EEPROM on the same bus
- **ADC**: potentiometer input scaled to a speed of 0 to 99
- **UART**: log download to a PC at 9600 baud
- **Timer0 interrupt**: 20 second inactivity timeout
- **State machine**: dashboard, login, menu and log screens
- **Circular buffer**: keeps the last 10 events

## Hardware Components
- PIC16F877A Microcontroller
- 16x2 Character LCD (CLCD)
- Digital Keypad (for menu navigation and user input)
- DS1307 Real-Time Clock (RTC) via I2C
- External EEPROM (e.g., 24C04/24C08) via I2C
- Potentiometer/Analog Input (for ADC speed simulation)
- UART Interface (for downloading logs to a PC)

## Pin Connections
| PIC16F877A pin | Connected to |
|---|---|
| RD0 to RD7 | LCD D0 to D7 |
| RE2 | LCD RS |
| RE1 | LCD EN |
| RB0 to RB5 | SW1 to SW6 (active low, with pull-up resistors) |
| RA0 (AN0) | Potentiometer (speed) |
| RC3 | SCL of DS1307 and EEPROM (pull-up resistor needed) |
| RC4 | SDA of DS1307 and EEPROM (pull-up resistor needed) |
| RC6 | UART TX |
| RC7 | UART RX |

The project uses a 20 MHz crystal. LCD RW is not driven by the code, so connect it to GND.

## Key Functions
| Screen | SW1 | SW2 | SW3 | SW4 | SW5 | SW6 |
|---|---|---|---|---|---|---|
| Dashboard | Collision | Gear up | Gear down | Login | | |
| Login | | | | Enter 1 | Enter 0 | |
| Menu | Exit | | | Up | Down | Select |
| View Log | Back | | | Next | Previous | |
| Delete Log | Back | | Delete | Next | Previous | |
| Set Time | Cancel | Save | Decrease | Increase | Change field | |
| Change Password | Cancel | | | Enter 1 | Enter 0 | |

Default password: `1001` (SW4, SW5, SW5, SW4). Three wrong attempts block the login for 60 seconds. Any screen except the dashboard closes after 20 seconds without a key press.

## Project Structure
The project is organized as an **MPLAB X IDE** project.
- `main.c` / `main.h`: Core application logic and state machine (Dashboard, Login, Menu modes).
- `dashboard.c`: Code for dashboard display and logic.
- `menu.c`, `login.c`, `change_password.c`: User interface and authentication logic.
- `view_and_clear_log.c`, `delete_log.c`, `download_log.c`: Log management operations.
- `set_time.c`: RTC time configuration.
- `clcd.c` / `clcd.h`: Character LCD driver.
- `digital_keypad.c` / `digital_keypad.h`: Keypad interface.
- `adc.c` / `adc.h`: Analog-to-Digital Converter configuration for speed sensing.
- `i2c.c` / `i2c.h`: I2C communication protocol drivers.
- `ds1307.c`: RTC driver.
- `eeprom.c`: External EEPROM driver.
- `uart.c` / `uart.h`: UART communication driver.
- `Timer0.c`: Timer configuration for system delays or specific periodic tasks.

## How It Works
The system operates based on a state machine defined in `main.c`. 
1. **Dashboard Mode (Default)**: Constantly updates the LCD with current speed, time, and gear. Pressing a specific key (e.g., SW4) prompts the user to log in.
2. **Login Mode**: Requires the user to enter a predefined password using the digital keypad.
3. **Menu Mode**: Once authenticated, the user can navigate through various options:
    - View Log
    - Delete Log
    - Clear Log
    - Download Log
    - Set Time
    - Change Password
4. **Log Storage**: Every significant event (a gear change, or a collision simulated with SW1) is formatted into a string with the current time from the RTC and written into the I2C EEPROM. The last 10 events are kept, and the oldest is overwritten first. The log counters and password are also saved, so they survive a power cut.
5. **UART Download**: When "Download Log" is selected, the microcontroller reads all stored events from the EEPROM and sends them sequentially over the TX pin at 9600 baud.

## How to Run the Project

### Prerequisites
1. **MPLAB X IDE**: Download and install the latest version of MPLAB X IDE from Microchip.
2. **XC8 Compiler**: Ensure you have the XC8 C Compiler installed and integrated with MPLAB X.
3. **Hardware Setup**:
    - Connect the PIC16F877A to the target hardware (CLCD, Keypad, RTC, EEPROM) as per the pin configurations defined in the respective header files.
    - Connect a serial-to-USB TTL converter to the UART pins to view logs on your PC.
    - Alternatively, use a simulator like **Proteus Design Suite** to simulate the hardware environment.

### Steps to Compile and Flash
1. **Get the Project**: Clone it into a folder named `car_black_box_project.X`:
    ```
    git clone https://github.com/Divyashree-gm/car-black-box-pic16f877a.git car_black_box_project.X
    ```
   Then launch MPLAB X IDE, go to `File` > `Open Project...` and select that folder.
2. **Build the Project**: 
    - Click on the "Hammer" icon (Build Project) in the toolbar. 
    - Ensure the build completes successfully with no errors. The compiler will generate a `.hex` file in the `dist/default/production/` folder.
3. **Program the Microcontroller**:
    - Connect your programmer/debugger (e.g., PICkit 3, PICkit 4) to the microcontroller.
    - Click on the "Make and Program Device Main Project" icon.
    - The IDE will flash the compiled `.hex` file onto the PIC16F877A.

### Viewing Downloaded Logs on PC
1. Connect the UART TX/RX pins from the microcontroller to your PC via a USB-TTL serial adapter.
2. Download and open a terminal emulator program like **Tera Term** or **PuTTY**.
3. Configure the serial port:
    - **Baud Rate**: 9600
    - **Data Bits**: 8
    - **Parity**: None
    - **Stop Bits**: 1
    - **Flow Control**: None
4. On the Car Black Box system menu, navigate to and select **Download Log**.
5. The logged events will be printed out in the terminal window.

## Future Improvements
- Add an accelerometer for automatic collision detection
- Add the date to each log entry
- Store more than 10 events
