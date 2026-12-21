# LED-Display
# LED Matrix Display with Arduino Uno

## Project Description
This project shows letters, pictures and live data on an 8x8 LED matrix using an Arduino Uno. I simulated it in Wokwi because I don't have the hardware. A MAX7219 chip drives the matrix, and the Arduino sends it data through the LedControl library.

A push button changes the display mode. A potentiometer gives analog data, which is shown as a bar graph on the matrix.

**Wokwi simulation link:** (https://wokwi.com/projects/484015708600846337)

## Aim
To learn LED matrix programming and to display data (text, pictures and sensor values) on the matrix.

## Features
| Mode | What the matrix shows |
|------|-----------------------|
| 0 | The word HELLO, one letter at a time |
| 1 | A heart |
| 2 | A smiley face |
| 3 | A bar graph that follows the potentiometer (data display) |

- At startup, all LEDs turn on for 1 second as a test.
- The Serial Monitor prints the current mode and the potentiometer value.

## Components Used
| Component | Quantity |
|-----------|----------|
| Arduino Uno | 1 |
| MAX7219 8x8 LED matrix | 1 |
| Push button | 1 |
| Potentiometer | 1 |
| Jumper wires | As needed |

Library used: **LedControl**

## Circuit Connections
| Component pin | Arduino pin |
|---------------|-------------|
| Matrix VCC | 5V |
| Matrix GND | GND |
| Matrix DIN | D12 |
| Matrix CS | D10 |
| Matrix CLK | D11 |
| Button (one side) | D2 |
| Button (other side) | GND |
| Potentiometer SIG (middle pin) | A0 |
| Potentiometer VCC | 5V |
| Potentiometer GND | GND |

![Circuit diagram](docs/circuit.png)

## How the Code Works
- The LedControl library talks to the MAX7219 chip.
- Each picture is stored as 8 numbers, one for each row. A `1` means the LED is on.
- The `draw()` function sends the 8 rows to the matrix. It flips each row so the picture is not mirrored.
- The button uses `INPUT_PULLUP`, so pressing it reads LOW. Each press adds 1 to the mode.
- In mode 3, `analogRead()` gives a value from 0 to 1023. `map()` turns it into 0 to 8 columns of lit LEDs.

## How to Run
1. Open https://wokwi.com and create a new Arduino Uno project.
2. Copy `sketch.ino` and `diagram.json` into the project.
3. Add the **LedControl** library from the Library Manager.
4. Click the green **Start** button.
5. Press the button to change modes and turn the potentiometer to change the bar graph.

## Testing
| Test | Action | Expected result | Result |
|------|--------|-----------------|--------|
| Startup | Start the simulation | All LEDs on for 1 second | Pass |
| Mode 0 | Wait | H, E, L, L, O show in order | Pass |
| Button | Press 4 times | Modes go 1, 2, 3, then back to 0 | Pass |
| Mode 1 and 2 | Press the button | Heart, then smiley face | Pass |
| Pot at minimum | Turn the pot all the way down | 0 columns lit | Pass |
| Pot at middle | Turn the pot to the middle | About 4 columns lit | Pass |
| Pot at maximum | Turn the pot all the way up | 8 columns lit | Pass |

## Results
The matrix shows each mode correctly, and the bar graph follows the potentiometer. Screenshots and a demo video are in the `docs` folder.

## Problems Faced
The letters first appeared mirrored in the simulator. I fixed this by adding a `flipRow()` function that reverses each row before it is drawn.

## Files in this Repository
- `sketch.ino`: Arduino code
- `diagram.json`: Wokwi circuit
- `docs/`: screenshots, circuit picture and demo video
- `README.md`: this file

## Conclusion
This project shows how to program an LED matrix with an Arduino and display text, pictures and live data on it.
