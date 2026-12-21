# Knobbit

**Two keys. One knob. Your music.**

Knobbit is a 3D-printed USB media controller for Spotify and other compatible players. Press the knob to play or pause, then tap either key to skip forward or go back. Your operating system decides which player receives the media commands. The Pro Micro sends standard USB HID Consumer Control commands through its ATmega32U4. With the included sketch, the pad uses the operating system's built-in HID support. No custom driver, background app, or serial connection is needed during use.

| Control | Action | HID-Project key |
| --- | --- | --- |
| Press the KY-040 shaft | Play or pause | `MEDIA_PLAY_PAUSE` |
| Switch 1 | Next track | `MEDIA_NEXT` |
| Switch 2 | Previous track | `MEDIA_PREVIOUS` |
| Reset button | Restart the board or enter the bootloader | Hardware only |

The included sketch reads only the knob’s push switch. To use rotation for volume, see [Optional volume control with deej](#optional-volume-control-with-deej).

Your media player determines how it handles each command. For example, Previous may restart the current track.

## Features

- Each button has its own 20 ms debounce timer. All three inputs stay responsive while a contact settles.
- A press sends one command, even when held. A button held at power-up must be released before its first command.
- The dedicated Reset button works even if the sketch stops responding.

## 3D-printed case

The 3D-printed case holds two keys at the front and a large knob at the back. [Download the Knobbit case files on Printables](https://www.printables.com/model/1969797-knobbit-usb-media-controller-for-spotify-more).

## Bill of materials

| Qty | Part | Notes |
| ---: | --- | --- |
| 1 | Pro Micro with ATmega32U4 | Check whether yours runs at 5 V / 16 MHz or 3.3 V / 8 MHz. |
| 1 | KY-040 rotary encoder module | Only the push switch and ground are used. |
| 2 | Mechanical keyboard switches | Two-pin, normally open, unpolarized. |
| 1 | Momentary push button | Normally open, dedicated to Reset. |
| 1 | 3D-printed case | [Download the case files](https://www.printables.com/model/1969797-knobbit-usb-media-controller-for-spotify-more) |
| 1 | USB data cable | Match the connector on your Pro Micro. |
| As needed | Hookup wire | Four signal connections and one shared ground bridge. |

## Wiring for the standard build

Disconnect USB before wiring. Use the pin labels printed on the Pro Micro. Each switch closes its own signal line to the same ground.

| Component | Signal connection | Ground connection |
| --- | --- | --- |
| KY-040 | `SW` to `4` (D4) | `GND` to the ground bridge |
| Switch 1 | Either terminal to `5` (D5) | Other terminal to the bridge |
| Switch 2 | Either terminal to `6` (D6) | Other terminal to the bridge |
| Reset button | One terminal to `RST` | Other terminal to the bridge |
| Ground bridge | — | Connect to one Pro Micro `GND` pin |

**Leave the KY-040 pins `CLK`, `DT`, and `VCC` (sometimes marked `+`) disconnected.** The shaft switch closes `SW` to `GND` mechanically. It needs no module power for this use.

### ASCII schematic

```text
Pro Micro          Normally open contacts             Shared GND
                                                       |
  4 (D4) -------- SW [ KY-040 push ] GND --------------+
  5 (D5) ----------- [ Switch 1    ] ------------------+
  6 (D6) ----------- [ Switch 2    ] ------------------+
  RST -------------- [ Reset       ] ------------------+
  GND -------------------------------------------------+

KY-040 unused pins:  CLK (open)    DT (open)    VCC/+ (open)
```

The sketch enables `INPUT_PULLUP` on D4, D5, and D6. An open switch reads `HIGH` and a pressed switch reads `LOW`. Keep the three signal wires separate. Only their ground sides share a connection. The Reset button pulls the board's dedicated `RST` line low directly, so it needs no code or GPIO assignment.

## Setup and upload

1. Install the [Arduino IDE](https://www.arduino.cc/en/software/). Open **Boards Manager** and install **Arduino AVR Boards**.
2. Open **Library Manager**, search for **HID-Project** by **NicoHood**, and install it.
3. Open [Knobbit/Knobbit.ino](Knobbit/Knobbit.ino). Keep the sketch inside the matching `Knobbit` folder.
4. Connect the Pro Micro with a USB data cable. Under **Tools → Board**, choose a profile that matches the board's clock and bootloader.

   | Hardware | Board selection |
   | --- | --- |
   | 5 V / 16 MHz clone with a Leonardo or Micro bootloader | **Arduino AVR Boards → Arduino Leonardo** or **Arduino Micro**, as specified by the board vendor |
   | SparkFun Pro Micro or compatible board | **SparkFun AVR Boards → SparkFun Pro Micro**, then select the matching voltage and clock under **Tools → Processor** |

   For the SparkFun profile, add the following URL under **Preferences → Additional Boards Manager URLs**, then install **SparkFun AVR Boards** in Boards Manager.

   ```text
   https://raw.githubusercontent.com/sparkfun/Arduino_Boards/main/IDE_Board_Manager/package_sparkfun_index.json
   ```

   **For a 3.3 V / 8 MHz Pro Micro, select the 8 MHz profile.** The standard Leonardo and Micro profiles use 16 MHz. A clock mismatch can prevent USB recognition.

5. Under **Tools → Port**, select the port that appeared when you connected the board. Click **Verify**, then **Upload**. Wait for the board to reconnect before testing.

## Quick test for the standard build

Start a playlist with several tracks. Press the shaft twice, releasing it between presses. Playback should pause and resume. Hold Switch 1 for two seconds and confirm that the player skips only once. Release it and press Switch 2 to check Previous. Rotate the shaft to confirm that playback stays unchanged.

## Optional volume control with deej

With [deej](https://github.com/omriharel/deej), you can choose whether the knob controls your PC's master volume or the volume of a specific app. This option requires the deej desktop app and firmware that sends volume levels over USB serial. The included sketch handles the three media buttons only.

- **Rotary potentiometer.** For a 10 kΩ linear potentiometer, connect the outer terminals to the Pro Micro's `VCC` and `GND`, and the center terminal (wiper) to `A0`. Adapt the [deej Arduino example](https://github.com/omriharel/deej/blob/master/arduino/deej-5-sliders-vanilla/deej-5-sliders-vanilla.ino) to send one channel from `A0` alongside the existing button code. If the potentiometer replaces the KY-040, keep a separate push button between D4 and GND for Play/Pause or use a potentiometer with a built-in switch.
- **Existing KY-040 encoder.** Keep `SW` on D4 for Play/Pause. To detect rotation, also connect `VCC` to the board's `VCC` and `CLK` and `DT` to two free digital inputs. Update the firmware to count encoder steps in both directions and send the resulting level (0–1023) over serial.

### Choose an app on Windows

In deej's `config.yaml`, set `com_port` to the Pro Micro's serial port. Under `slider_mapping`, enter **only the app's executable filename, including `.exe`**, for the first channel (`0`). No folder path is needed.

This example assigns the knob to the Spotify desktop app.

```yaml
slider_mapping:
  0: spotify.exe
```

To control another app, replace `spotify.exe` with its executable filename, such as `discord.exe`. You can find the filename in **Task Manager → Details** while the app is running. To control the overall system volume, use `master` instead.

## Recover a missing or stuck COM port

1. Close Serial Monitor and any other program using the port. Confirm the board profile and click **Verify** first so compilation is already cached.
2. Quickly press and release the physical **Reset** button twice. On a SparkFun-style Pro Micro bootloader, this opens an upload window of about eight seconds. A stock Leonardo bootloader normally needs only one press.
3. Select the temporary bootloader port under **Tools → Port**. Its COM number can differ from the normal one. Click **Upload** immediately.
4. If the window closes, keep the bootloader port selected, start **Upload**, and repeat the reset as the IDE finishes compiling. After the upload, reselect the normal port if needed.

If no port appears, try a known USB data cable and another USB port. If only one control fails, check that its signal terminal connects to ground only while pressed.

## Firmware notes

The `buttons` array maps each pin to a media command. To swap Next and Previous, exchange `MEDIA_NEXT` and `MEDIA_PREVIOUS` in that array. Adjust `DEBOUNCE_MS` if a worn switch produces duplicate commands.

The sketch uses `millis()` to debounce press and release independently for each button. On a stable press, `Consumer.write()` sends both the HID press and release. A stable physical release arms the next press.

## References

- [NicoHood HID-Project Consumer API](https://github.com/NicoHood/HID/wiki/Consumer-API)
- [SparkFun Pro Micro hookup guide and bootloader recovery](https://learn.sparkfun.com/tutorials/pro-micro--fio-v3-hookup-guide)
- [Arduino library installation guide](https://support.arduino.cc/hc/en-us/articles/5145457742236-Install-libraries-in-the-Arduino-IDE)
