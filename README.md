# Stop & Go!

**Stop & Go! is a Red Light, Green Light game for kids and a solderless first project for Arduino beginners.** Build it together, then let kids take turns running the light while the others walk on green, get ready to stop on yellow, and freeze on red. Switch to automatic mode so everyone can play. Use the breadboard as-is or fit it into the optional 3D-printed case.

## What you need

| Part | Quantity | What to look for |
| --- | ---: | --- |
| Arduino Uno R3 | 1 | A 5 V Uno-compatible board with female headers and a barrel jack also works |
| Solderless breadboard | 1 | Full-size, **164 × 54.4 × 10 mm** (length × width × thickness) for this case. Measure the actual board, including its backing, before printing |
| Through-hole LEDs | 3 | One each in red, yellow, and green, about 5 mm in diameter |
| 330 Ω resistors | 4 | One in series with each LED and one for the buzzer. Standard ¼ W through-hole resistors work |
| Passive piezo buzzer | 1 | Two terminals, rated for 5 V drive |
| Momentary pushbutton | 1 | Normally open, breadboard compatible. The case was laid out for a roughly 13.5 mm square switch body with a roughly 14 mm cap |
| Male-to-male jumper wires | As needed | Six flexible leads between the Uno and breadboard, plus short jumpers on the breadboard |
| USB data cable | 1 | To upload the sketch and test the circuit |
| 9 V battery and snap lead | 1 each, optional | The snap lead should end in a **5.5 × 2.1 mm center-positive** barrel plug for portable play |
| Printed case and insulating tape | Optional | The breadboard’s peel-off adhesive mounts the Uno to its back. Use insulated jumpers and keep the Uno’s underside clear of exposed metal |

## 1. Wire the breadboard

Unplug USB and the battery while wiring. Lay out **red → yellow → green → button** down the front, with the buzzer beside the green LED. If you are printing the case, dry-fit the breadboard and position the parts under the openings before folding the wires back.

![Wiring sketch showing each Uno pin, the components, and their shared ground](docs/wiring.svg)

| Uno pin | Connect to | Return to ground |
| --- | --- | --- |
| **D10** | 330 Ω resistor → red LED long leg | Red LED short leg → blue rail |
| **D11** | 330 Ω resistor → yellow LED long leg | Yellow LED short leg → blue rail |
| **D13** | 330 Ω resistor → green LED long leg | Green LED short leg → blue rail |
| **D7** | 330 Ω resistor → piezo `+` | Piezo `−` → blue rail |
| **D4** | One contact of the pushbutton | Other switch contact → blue rail |
| **GND** | Blue `−` rail | Shared ground for the whole circuit |

1. Connect the Uno’s **GND** to the blue rail. If the rail has a break near the middle, bridge the two blue sections with a jumper. Put every ground connection on the resulting common rail.
2. Put each LED’s legs in separate numbered rows. The long leg is the anode. The short leg, usually beside the flat side of the LED body, is the cathode. Within either half of the breadboard, the five holes at one row number are connected. Use a separate row between the Arduino wire and the resistor so the resistor is in series with the LED.
3. Use the same wiring arrangement for the passive piezo. Keep its two legs in separate rows.
4. Seat a four-legged button across the center groove. Use diagonally opposite legs, with each wire sharing a row and half of the board with its chosen leg. For a two-terminal switch, use one wire per terminal. The sketch enables the Uno’s internal pull-up on D4.

## 2. Upload and play

1. Open [TrafficLightGame.ino](TrafficLightGame/TrafficLightGame.ino) in Arduino IDE. Connect the Uno by USB, select **Arduino Uno** and its serial port, then click **Upload**. The sketch uses the standard Arduino AVR core with no extra libraries.
2. Red should light and play repeating double beeps. Tap once for the yellow light, which flashes with each tick and tock, and again for green, which plays a short rising chime.
3. Hold the button for **1.5 seconds** until the confirmation chirp, then release. Each new hold advances a mode.

| Mode | What happens |
| --- | --- |
| **Manual with sound** | The game starts on red. Tap to cycle red → yellow → green → red |
| **Automatic play** | First hold. Red and green each last a random 2–4 seconds. Green means go, yellow flashes for 2 seconds to warn you to stop, and red means freeze. The cycle repeats |
| **Silent manual play** | Second hold. Tap to change colors. Yellow still flashes, and play is quiet after the confirmation chirp |
| **Off** | Third hold. The lamps go dark and the buzzer gives one last chirp. Tap to restart on red. The Uno stays powered in this mode |

If a lamp stays dark, check its polarity and the resistor’s two rows. If red works but the button or a lamp at the other end fails, check the bridge across the ground rail first.

## 3. Fold the wires and mount the Uno

![Side and rear sketches showing the jumper wires folded around the breadboard and the Uno on its adhesive backing](docs/rear-mount.svg)

1. With the circuit tested, disconnect USB and the battery. Keep the LEDs, piezo, and button on the front. Bend the **insulated jumper wires** back around the long edges of the breadboard in gentle U-turns. Keep each bend close to the side and leave enough slack for the Uno headers. Aim for **57 mm or less** across the board and its folded wires.
2. Dry-fit the Uno high on the back of the breadboard, near the red end. Face its headers outward and point the USB and power sockets toward the button end. Check that the loose 9 V battery and its plug fit below it.
3. Peel the release paper off the breadboard’s rear adhesive. Leave the insulating foam in place. Press the Uno’s solder side against the foam in the position you just checked. Keep solder points insulated from any exposed metal. Insulate any unused exposed adhesive with tape or its release paper so the rear cover’s pads can release cleanly.
4. Plug the folded wires into the Uno, staying clear of its ports and the cover’s pressure pads. Reconnect USB and test the game again before closing the case.

## 4. Print the optional enclosure

[3D files on MakerWorld — model link coming soon](https://makerworld.com/)

The **60 × 171.7 mm** housing fits the breadboard measured above. Print one housing, one matching rear cover, three clear PETG diffusers, and up to three matching snap-in shields. Use the supplied print orientations at 100% scale when the model is published. A 0.4 mm nozzle and 0.2 mm layers are a good starting point.

Install the diffusers from the front with their smooth faces facing out. On the clip-in version, point the small triangle on each rim toward the button to clear the buzzer. Add the shields after the diffusers. Load the breadboard through the open back with red at the top. Seat it on the ledges, keep the folds clear of the guides, and check that the button moves freely before snapping the rear cover shut.

For battery operation, unplug USB and plug the **center-positive 9 V connector** into the Uno’s barrel jack. Keep the battery and lead clear of the lid’s pads. Disconnect the battery between play sessions to avoid standby drain.
