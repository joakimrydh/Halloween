# Halloween

Distributed Halloween nodes with misc use cases

## What is this

On Halloween it is nice to be able to scatter LEDs, sensors and misc things around the
front lawn, and ESP8266 modules are small and cheap. They each need 5V; sensors work
with a powerbank but anything with a light will need more permanent power from any old
phone charger. LEDs would not run on batteries anyway.

The nodes connect to the normal home WiFi network and communicate using MQTT. (You need
to supply an MQTT server yourself) This enables control from e.g. Home Assistant as well
in case you want to monitor or trigger effects manually.

All nodes depend on the [Halloween_base](./nodes/Halloween_base) library which handles
the WiFi and MQTT server connection as well as the commands.

## Control

The point of having small nodes spread out is to be able to send commands from some node
to the rest to trigger some action, for example a trigger node can send a signal when it
detects someone walking past it causing other nodes to react.

### Commands

Each commands is **one** character, a-z, A-Z or 0-9. Not all nodes react to all commands,
but there are a few base commands that affect all.

| Command | Name | Action |
|---------|------|--------|
| `o` | On | Turn on node and indicator LED |
| `k` | Kill | Turn off node and indicator LED |
| `s` | Stealth | Turn off indicator LED, even when the node is on |
| `S` | NOT stealth | Turn off stealth, indicator LED matches node state |
| `1-9` | Trigger 1-9 | Cause the node to perform action 1-9 |
| `r` | Random trigger | Trigger one of the actions |

### Communication

All nodes both publish to and subscribe to the topic `home/halloween/cmd` to send and
receive commands. Each node also publishes to a node specific topic
`home/halloween/<node_name>` so that their status can be monitored.

The node name is set in the node `setup` function and it should be unique to each node
(at least if you want to monitor them):

```cpp
void setup () {
    halloween_setup("node_name");
```

Commands can also be sent over serial (`115200`, `8N1`) and each node logs connection
status and some debug messages to simplify development.

## Nodes

### Trigger

The node that started it all, a sensor node that reacts and sends a signal when someone approaches. This is used to make all other nodes react when something happens.

Motion is detected with a simple HC-SR501 PIR sensor module connected to GPIO `D2`
(configured as input with pullup), but anything that toggles a pin can be used as a
trigger; a button, a different motion sensor, a pressure sensor that you walk on, pick
what is needed.

| Command received | Node Action |
|------------------|-------------|
| `o` | Enable trigger inputs on GPIO `D2` immediately |
| `s` | Stealth | Turn off indicator LED, even when the node is on |
| `S` | NOT stealth | Turn off stealth, indicator LED matches node state |

By default, the following commands are sent:

| Command sent | Condition |
|--------------|-------------|
| `r` (Default) | GPIO `D2` is pulled low |

If multiple trigger modules are used, each one can send different trigger signals to get different distinct behaviours depending on what has happened.

There is a delay of 60 s when starting up before any trigger commands are sent to let
the PIR sensor stabilize. Sending `o` disables this initial delay letting the node react
immediately.

The indicator LED is on then the trigger is ready to receive an input and it turns off when input is detected.

### Bats

The [Bats](./nodes/Bats) node is meant to simulate a pair of eyes in a bush. Pick any
LEDs you like and solder them to pin `D3` with a suitable resistor.

When on, the bats "eyes" will blink at random intervals and sometime they will double
blink.

When any of the triggers 1-9 are received the bat will become active. The eyes gets
brighter and the time between blinks is halved to simulate the bat looking around
searching for you.

The bat is active for 20 s before returning to normal.

| Command received | Node Action |
|------------------|-------------|
| `o` | Eyes are on |
| `k` | Eyes are off |
| `1-9` & `r` | Eyes are bright and fast |

A bat is always in stealth so the indicator led is never on.

### NeoBats

The [NeoBats](./nodes/NeoBats) node is a long line of bats. Instead of a pair of LEDs it
uses a neopixel LED strip to show the eyes.

The behaviour is similar to the normal bat except that some bats are sleeping and some
are looking around. Which bats are awake changes, some go to sleep and some are woken
up. When triggered more and more bats become active just like the normal bat.

The bats are active for 30 s before returning to normal.

| Command received | Node Action |
|------------------|-------------|
| `o` | Some small random number of eyes are on |
| `k` | All eyes are off |
| `1-9` & `r` | Eyes are bright red and fast, all bats are awake |

A bat is always in stealth so the indicator led is never on.

The eyes move some positions left and right along the strip. Each bat needs about 7
LEDs. The current checked in code uses a strip with 150 LEDs and 21 bats.

### Pumpkin

The [Candle](./nodes/Candle) node simpulates a candle using 4 WS2801 LEDs. It can be
placed in a pumpkin or in any other location that hides the LEDs. 2 LEDs are used for
the candle and all 4 are used when triggered to give a more intense effect.

When enabled the node imitates a normal yellow slow flickering candle. When triggered,
the candle gets brighter and flickers in a range of non candle like colors, depending on
the trigger.

| Command received | Node Action |
|------------------|-------------|
| `o` | Simulate a normal yellow flickering candle |
| `k` | Candle is out/turned off |
| `1` | Fast red flickering |
| `2` | Fast green flickering |
| `3` | Fast blue flickering |
| `4` | Fast purple flickering |
| `5` | Fast white flickering |
| `6-9` | Normal yellow flickering candle |
| `s` | Stealth | Turn off indicator LED, even when the node is on |
| `S` | NOT stealth | Turn off stealth, indicator LED matches node state |

The candle is active for 15 s before returning to normal.

### Sound

The [Sound](./nodes/Sound) node plays an audio track when triggered. It uses a
[DFRobot mini mp3 player](https://github.com/DFRobot/DFRobotDFPlayerMini) to play mp3
files from an SD card. The player has stereo line level out and needs an amplifier
(mono or stereo) and speaker(s). It uses an insluded  custom library (because the
official one sucked when this way implemented) to control song selection, play/pause and
volume.

The DFPlayer is controlled over softserial connected to GPIOs `D5 -> TX` & `D6 -> RX`.

The mp3 files on the SD card needs to be placed in the card root and have names
`001.mp3` to `009.mp3`. (It must not contain 9 files, choose as few as you want)

| Command received | Node Action |
|------------------|-------------|
| `o` | On, ready to play music |
| `k` | Music is paused |
| `1-9` | Play track `001.mp3` - `009.mp3` |
| `r` | Play a random track |
| `p` | Play (resume playing last track) |
| `P` | Pause playback |
| `>` | Play next track |
| `<` | Play previous track |
| `+` | Increase volume, max is 30 |
| `-` | Decrease volume |
| `a-g` | Set volume to 1, 6, 11, 16, 21, 26, 30 resp. |
| `v` | Read current volume and print to serial |
| `s` | Stealth | Turn off indicator LED, even when the node is on |
| `S` | NOT stealth | Turn off stealth, indicator LED matches node state |

Short music tracks of 10-15 s is recommended, longer tracks should work but continous background music is not really the intention.

## Manual control

Since all communication happens over MQTT it is easy to listen in on what happens and to
manually trigger events.

The two files in the [HomeAssistant](./HomeAssistant) folder partly shows what to add to
build the following simple dashboard:

![Control panel](./docs/control_panel.png)

Much more can be done to refine this control panel.

## Updates

All nodes support flashing via the ArduinoOTA protocol, in case you invent new features
or want to change things after placing the nodes.
