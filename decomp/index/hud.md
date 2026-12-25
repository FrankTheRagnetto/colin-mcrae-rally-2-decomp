# Race screen

What is drawn over the race: speed, gear, timer, co-driver arrows, map.

| piece | name | what it does |
|---|---|---|
| [GAME 8008EDB8](../GAME/func_8008EDB8.c) | `hud_queue_pace_note` | Puts a new pace note in the co-driver's list of up to five, splitting a bend that has a warning into two pictures, the bend and the warning. |
| [GAME 8008F17C](../GAME/func_8008F17C.c) | `hud_draw_codriver_arrows` | Draws the co-driver's arrow at the top of the screen, turning it in and out like a card, plus the start lights and the wrong-way message. |
| [GAME 8008FA80](../GAME/func_8008FA80.c) | `hud_draw_message` | Writes a race message in the middle of a player's view, with an optional shadow; only the first message of each picture is shown. |
| [GAME 80091BB8](../GAME/func_80091BB8.c) | `hud_pick_pace_note_picture` | Chooses the picture for a pace note: which of the seven bend arrows, flipped for the other side, or the warning sign in yellow or red. |
| [GAME 80091F0C](../GAME/func_80091F0C.c) | `hud_load_pace_note_pictures` | Loads the eight pictures of the co-driver's arrows and warning sign. |
| [GAME 80091FB4](../GAME/func_80091FB4.c) | `hud_allow_message` | Allows one new message to be drawn, at the start of each view's race screen. |
| [GAME 800B35B0](../GAME/func_800B35B0.c) | `hud_reset_split_times` | Wipes the split times, positions and best times shown on the race screen for both players, and works out the progress bar again. |
| [GAME 800B371C](../GAME/func_800B371C.c) | `hud_reset_race_info` | Prepares the race screen information for a new run: clears times and messages and sets the stand-in best time, 8 minutes in rallies or 4 in arcade and super special stages. A restart keeps the best lap so far. |
| [GAME 800B389C](../GAME/func_800B389C.c) | `hud_measure_checkpoint_distances` | Adds up the length of the road from start to end and notes how far along each checkpoint lies, so the progress bar can be drawn to scale. |
| [GAME 800B3B50](../GAME/func_800B3B50.c) | `hud_layout_progress_bar` | Places the pieces of the stage progress bar at the top of the screen, one for each stretch between checkpoints, and colours each driven piece by whether the player was faster or slower there. |
| [GAME 800B412C](../GAME/func_800B412C.c) | `hud_update_race_info` | Refreshes the race screen figures for one player every tick: running time, times to beat, position rows and the bar that shows how much of the stage is done. |
| [GAME 800B4824](../GAME/func_800B4824.c) | `hud_draw_race_info` | Draws one player's race information: messages such as a new best lap, then the parts switched on in the options: times to beat or positions, the clock panel and the time gap at checkpoints. |
| [GAME 800B4EA8](../GAME/func_800B4EA8.c) | `hud_record_checkpoint_split` | When a car passes a checkpoint, stores its split time, compares it with the time to beat, colours that piece of the progress bar, plays the faster or slower sound and shows the gap for 75 ticks. |
| [GAME 800B532C](../GAME/func_800B532C.c) | `hud_draw_split_gap` | Draws how much faster or slower the player was at the last checkpoint, in one colour with one sign when ahead and another when behind. On the pause page for the race screen it shows a made-up example. |
| [GAME 800B5A84](../GAME/func_800B5A84.c) | `hud_draw_progress_bar` | Draws the stage progress bar: one coloured block per stretch between checkpoints, with the current stretch split into the part done and the part still to go, and thin marks between them. |
| [GAME 800B5E4C](../GAME/func_800B5E4C.c) | `hud_draw_clock_panel` | Draws the clock panel in the top right corner: the progress bar, a backing box, the running time, and a small picture when the screen is not split side by side. |
| [GAME 800B62C4](../GAME/func_800B62C4.c) | `hud_pick_nearby_places` | Chooses which three places of the stage ranking to show at the last checkpoint: the player's own with the one ahead and the one behind, or the nearest three at either end of the table. |
| [GAME 800B6404](../GAME/func_800B6404.c) | `hud_draw_best_times_panel` | Draws the panel of times to beat in time trial and arcade: the record with its holder's name, the player's own best, the best of this session and the latest lap. A time just beaten flashes brighter. |
| [GAME 800B6C3C](../GAME/func_800B6C3C.c) | `hud_draw_nearby_rankings` | In a rally, draws three lines of the ranking at the last timing point: place, driver and time, with the player's own line in another colour. |
| [GAME 800B77AC](../GAME/func_800B77AC.c) | `hud_update_best_time_flash` | Counts down the flash on freshly beaten times and keeps the best time of this session with its driver's name, by lap in arcade or at the finish of a stage. |
| [GAME 800B7900](../GAME/func_800B7900.c) | `hud_draw_time` | Draws a time as minutes, seconds and hundredths, or dashes when there is none, with an optional mark in front and an optional box behind it. |
| [GAME 800B7DE0](../GAME/func_800B7DE0.c) | `hud_draw_time_gap` | Draws a time gap with one of two marks in front, depending on whether the driver is ahead or behind. |
| [GAME 800B7E5C](../GAME/func_800B7E5C.c) | `hud_update_time_gap` | Refreshes the time gap on the race screen: against the opponents in races with other cars and head-to-heads, against the times to beat on other stages. |
| [GAME 800BAB34](../GAME/func_800BAB34.c) | `hud_draw_moving_knockout_entry` | Draws a winner's box, with name and time, sliding from its place in the knockout table to its place in the next round. |
| [GAME 800BADD4](../GAME/func_800BADD4.c) | `hud_draw_knockout_entry` | Draws one driver's box in the knockout table, with name and time. While the table is appearing the box grows from nothing and the words are left out. |
| [GAME 800C7958](../GAME/func_800C7958.c) | `hud_load_speedo_images` | Gets the four pictures of the speedometer and rev counter ready and notes their sizes. |
| [GAME 800C7A60](../GAME/func_800C7A60.c) | `hud_choose_speedo_style` | Chooses for each player the bar or the needle rev counter: always the bar on a split screen, otherwise the player's setting, or the style that belongs to the car. |
| [GAME 800C7B6C](../GAME/func_800C7B6C.c) | `hud_update_speed_and_revs` | Prepares the speedometer, rev counter and gear indicator for one player: smooths the numbers, trembles the needle at idle and slides the gear mark. |
| [GAME 800C7F68](../GAME/func_800C7F68.c) | `hud_draw_bar_speedo` | Draws the bar version of the instruments: a rev bar that fills up, the gear letter and the speed in miles or kilometres per hour. On a split screen the bar is a plain two-colour strip. |
| [GAME 800C8848](../GAME/func_800C8848.c) | `hud_draw_needle_speedo` | Draws the dial version of the instruments: a rev counter with a needle, the speed in figures, and the column of gears R N 1 to 6 with a sliding mark that flashes white on a gear change. |
| [GAME 800C8EF0](../GAME/func_800C8EF0.c) | `hud_draw_rev_needle` | Draws the needle of the rev counter as a thin pointed shape turned to a given angle, sized to fit the screen. |
| [GAME 800C92A8](../GAME/func_800C92A8.c) | `hud_reset_speedo` | Puts the speedometer and rev counter of both players back to zero for a new run and chooses again which style to show. |
| [GAME 800C935C](../GAME/func_800C935C.c) | `hud_draw_speedo` | Draws the speedometer and rev counter of a player in the style chosen, if that player has them switched on. |
| [GAME 800C93FC](../GAME/func_800C93FC.c) | `hud_draw_rev_dial` | Draws the picture of the rev counter dial centred on a given spot of the screen. |
| GAME 800EEC28 | `hud_countdown_pictures_tail` | Not code: the last few bytes of the dot pictures used by the start countdown board. |
| [GAME 800EEC30](../GAME/func_800EEC30.c) | `hud_draw_countdown_board` | Draws the start signal of arcade races as a dark board of small dots, 18 across and 20 down, showing one of seven pictures as the countdown runs. |
| GAME 800F6AD8 | `hud_map_car_colours` | Not code: the six colours of the dots that mark the cars on the small stage map (blue, red, green, purple, magenta, orange). |
| [GAME 800F6D74](../GAME/func_800F6D74.c) | `hud_draw_versus_names` | Writes the two opponents' names, one against the other, on the screen of a two-car race or a knockout match. |
| [GAME 800F70C4](../GAME/func_800F70C4.c) | `hud_draw_arcade_panel` | Draws the arcade race panel at the top of the screen: running time, lap number (or laps led out of those needed) and position. |
| [GAME 800F7AAC](../GAME/func_800F7AAC.c) | `hud_update_rival_gap` | At each checkpoint of a race between cars, works out the time gap to the leader, or, for the leader, to the next car once it arrives, and plays the matching sound. |
| [GAME 800F7DB4](../GAME/func_800F7DB4.c) | `hud_update_position_rows` | Updates which three positions the race screen would list and the player's current position in races with other cars; in this version it always picks the first three. |
| [GAME 800F7FE4](../GAME/func_800F7FE4.c) | `hud_check_lap_records` | When a lap is completed, checks whether it is a new record, the player's personal best or the best of the session, and switches on the matching messages for about four seconds. |
| [GAME 800F81E8](../GAME/func_800F81E8.c) | `hud_setup_stage_map` | Measures how wide and long the stage's route is, to find the centre and the scale of the small map drawn on the race screen. |
| [GAME 800F834C](../GAME/func_800F834C.c) | `hud_draw_stage_map` | Draws the small stage map on the race screen with a coloured dot for each car and the player's number next to each human's dot. |
| [GAME 800F88B8](../GAME/func_800F88B8.c) | `hud_unused_race_update` | Does nothing: an empty leftover, still called every tick in arcade, knockout and super special races. |
| [GAME 800F88C0](../GAME/func_800F88C0.c) | `hud_unused_head_to_head_panel` | Does nothing: an empty leftover in the spot where the race screen would draw a times panel for two-car stages. |
| [SLUS 8001CCA8](../SLUS/func_8001CCA8.c) | `hud_set_default_times_shown` | Copies into the general settings whether the times are shown during the race; nothing seems to read this copy. |
| [SLUS 8001CCD4](../SLUS/func_8001CCD4.c) | `hud_set_default_clock_shown` | Copies into the general settings whether the clock panel is shown during the race; nothing seems to read this copy. |
| [SLUS 8001CD00](../SLUS/func_8001CD00.c) | `hud_set_default_progress_shown` | Copies into the general settings whether the stage progress readout is shown during the race; nothing seems to read this copy. |
| [SLUS 8001CD2C](../SLUS/func_8001CD2C.c) | `hud_set_default_codriver_signs` | Copies into the general settings how the co-driver's signs are shown during the race; nothing seems to read this copy. |
| [SLUS 8001CD88](../SLUS/func_8001CD88.c) | `hud_is_speed_in_mph` | Tells whether speeds and distances are shown in miles instead of kilometres. |
