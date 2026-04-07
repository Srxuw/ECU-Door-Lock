# ECU System: Control and HMI

This project is an embedded system consisting of a dual-ECU architecture designed for secure access control (e.g., a smart door lock). It is split into two independent Microcontroller applications that communicate strictly over UART using a custom protocol. The system allows users to set up a password, open a door (motor actuation), and change their password, complete with anti-tamper security lockouts and a buzzer alarm.

Both projects are configured to be built using **IAR Embedded Workbench for ARM (EWARM)**.

## Project Structure

The workspace is divided into two primary ECUs:

### 1. HMI ECU (Human-Machine Interface)
This ECU is responsible for handling all user interactions.
- **Microcontroller Role:** Interface with the user and transmit requested actions as protocol commands to the Control ECU.
- **Hardware/Peripherals Used:**
  - **LCD (16x2 via I2C):** Displays prompts ("Set Password", "Wrong Pass!", "Lockout", etc.) to the user.
  - **Keypad (4x3 / 4x4):** For numeric password input and command cancellation.
  - **RGB LED (`rgb_states.c`):** Provides visual feedback for various states (Idle, Enter Password, Error, Success, Door Opening, Lockout).
  - **Potentiometer:** (Included in standard board setup, possibly for LCD contrast or parameter adjustment).
  - **UART:** Transmits UART commands to the Control ECU and waits for `ACK`/`NACK` responses.

### 2. CONTROL ECU
This ECU represents the secure hardware backbone.
- **Microcontroller Role:** Execute motor actions, handle alarms, and perform the actual password validation and secure storage. 
- **Hardware/Peripherals Used:**
  - **Motor (`motor.c`):** Actuates the door mechanism (Open, Hold, Close).
  - **Buzzer & LED (`buzzer.c`, `led.c`):** Acts as an alarm system. If an incorrect password is provided 3 times, it triggers a 10-second lockdown alarm.
  - **Non-Volatile Storage (`storage.c`):** Stores the 5-digit password and configuration (like door hold time) securely, surviving power cycles. 
  - **UART:** Custom UART Protocol handler to process commands coming from the HMI and send back states.

## UART Protocol (HMI <-> CONTROL)
Both ECUs rely on a predefined command interface over UART:
- `'1'` (`CMD_CHECK_EXIST`): Checks if a password has been configured in memory.
- `'2'` (`SIGNAL_ACK`): Positive acknowledgment.
- `'3'` (`SIGNAL_NACK`): Negative acknowledgment.
- `'4'` (`CMD_OPEN_DOOR`): Attempt to unlock door (followed by 5-byte password payload).
- `'5'` (`CMD_SET_TIME`): Set door hold time.
- `'7'` (`CMD_CHANGE_PASS`): Request to store a new password.
- `'8'` (`CMD_CHECK_PASS`): Send password to authorize a pending setup/change command.

## Security Features
- **3-Strike Lockout:** Entering an incorrect password 3 consecutive times immediately issues a `NACK`, disabling the HMI input for 60 seconds.
- **Physical Alarm:** The Control ECU rapidly toggles the Buzzer and LED during a lockdown phase to deter unauthorized access.
- **Hardware Separation:** By keeping the password-checking logic inside the Control ECU instead of the HMI ECU, the system becomes resilient against attackers physical tampering with the keypad or display.

## How to Build & Run
1. Open **IAR Embedded Workbench**.
2. Navigate to the `HMI_ECU` directory and open `hmi.eww` (Workspace). Compile and flash the HMI microcontroller.
3. Navigate to the `CONTROL_ECU` directory and open `ControlSide.eww` (Workspace). Compile and flash the Control microcontroller.
4. Connect the designated UART TX/RX pins between the two boards (ensure common Ground).
5. Power on both boards. The Control ECU delays briefly to allow the HMI to boot properly before accepting commands.
