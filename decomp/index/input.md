# Controller

Reading the pad, wheel and vibration.

| piece | name | what it does |
|---|---|---|
| [GAME 800661B4](../GAME/func_800661B4.c) | `input_check_pause_request` | Tells whether a player wants the game paused: they pressed Start, or their controller has been unplugged for a moment. |
| [GAME 8009A310](../GAME/func_8009A310.c) | `pad_vibrate_on_road_surface` | Shakes the controller to match the ground under the wheels: four kinds of surface with their own strength, stronger as the car goes faster. |
| [GAME 8009A6C8](../GAME/func_8009A6C8.c) | `pad_vibrate_on_impact` | Shakes the player's controller when the car hits something or lands hard, stronger the faster the car is moving. |
| [GAME 8009A7D0](../GAME/func_8009A7D0.c) | `pad_disable_vibration` | Forbids controller vibration; done when the results screen or the demo starts. |
| [GAME 8009A7DC](../GAME/func_8009A7DC.c) | `pad_enable_vibration` | Allows controller vibration again, when a race is about to start and when one is being closed. |
| [GAME 800A05CC](../GAME/func_800A05CC.c) | `pad_load_button_layout` | Loads a player's button layout and stick calibration, or a standard layout if the controller plugged in is not the kind they set up. |
| [SLUS 8001AF30](../SLUS/func_8001AF30.c) | `pad_start_reading` | Starts the reading of the two controllers and says where their data must be put. |
| [SLUS 8001CAAC](../SLUS/func_8001CAAC.c) | `pad_get_settings` | Hands back the saved controller settings of one player: button layout, stick calibration and vibration. |
| [SLUS 8002FE90](../SLUS/func_8002FE90.c) | `pad_init_all` | At start-up, switches on the controller ports and sets all eight possible controllers to vibration ready, motors off and sticks uncalibrated. |
| [SLUS 8002FF74](../SLUS/func_8002FF74.c) | `pad_decode_raw_data` | Translates what a controller sent into buttons and four stick or pedal values, for three kinds: normal pad, pad with sticks, and twist controller or wheel. Pedals pressed by a quarter also count as buttons. |
| [SLUS 8003017C](../SLUS/func_8003017C.c) | `pad_read_controller` | Reads one controller, also behind a multitap: prepares its vibration, works out held, new and repeating buttons, and turns stick movement into a calibrated value with a dead zone. |
| [SLUS 80030654](../SLUS/func_80030654.c) | `pad_detect_type` | Checks whether one controller is plugged in and what kind it is, and clears its buttons and sticks. |
| [SLUS 800307B4](../SLUS/func_800307B4.c) | `pad_can_vibrate` | Tells whether a controller has the strong vibration motor ready. |
| [SLUS 800307DC](../SLUS/func_800307DC.c) | `pad_start_vibration` | Starts a vibration with a given strength and fading speed, but only if it is stronger than the one already running. It can add one short kick of the small motor. |
| [SLUS 80030890](../SLUS/func_80030890.c) | `pad_set_button_repeat` | Chooses which buttons repeat while held down, how long before the first repeat and how quickly they go on. |
| [SLUS 800308F4](../SLUS/func_800308F4.c) | `pad_detect_all` | Forgets every controller, then looks at all eight places again and reports which ones are plugged in. |
| [SLUS 80030998](../SLUS/func_80030998.c) | `pad_update_all` | Reads all the controllers once per tick and winds down their vibration. |
| [SLUS 80030AA0](../SLUS/func_80030AA0.c) | `pad_get_state` | Gives the current state of one of eight possible controllers; a number out of range gets an empty one. |
| [SLUS 80030AD8](../SLUS/func_80030AD8.c) | `pad_get_any_buttons_held` | Collects the buttons held on any connected controller, to know if anyone is pressing something. |
| [SLUS 80030B20](../SLUS/func_80030B20.c) | `pad_get_type` | Tells what kind of controller is plugged in at one place: normal, with sticks, twist type, or none. |
| [SLUS 80030B5C](../SLUS/func_80030B5C.c) | `pad_get_connected_mask` | Checks which of the eight possible controllers are plugged in and returns them as one bit each. |
| [SLUS 80030BA8](../SLUS/func_80030BA8.c) | `pad_set_axis_calibration` | Stores the centre and the two end positions of one stick or pedal of a controller, so its full travel counts as full. |
