# Sound

Engine noise, effects, co-driver voice, music.

| piece | name | what it does |
|---|---|---|
| [FRONTEND 8008D39C](../FRONTEND/func_8008D39C.c) | `snd_start_menu_music` | Starts the menu music from the disc at the volume chosen by the player. |
| [FRONTEND 8008D3F8](../FRONTEND/func_8008D3F8.c) | `snd_reset_menu_sound_base` | Sets the number of the first menu sound effect to zero and reports success. |
| [FRONTEND 8008D408](../FRONTEND/func_8008D408.c) | `snd_set_up_menu_sounds` | Chooses which sound plays for moving, confirming, going back and changing a value in the menus, and sets the effects and music volumes. |
| [FRONTEND 8008D4B8](../FRONTEND/func_8008D4B8.c) | `snd_apply_menu_music_volume` | Applies the player's music volume to the music now playing in the menus. |
| [GAME 8006EC18](../GAME/func_8006EC18.c) | `snd_apply_race_volumes` | Sets the sound levels for the race from the player's options: menu effects at a quarter and music at 60 percent of the chosen level, and picks the five sounds used by the in-race menus. |
| [GAME 8008E2F8](../GAME/func_8008E2F8.c) | `snd_reset_codriver` | Clears everything the co-driver remembers: arrows waiting on screen, sentences waiting to be spoken, countdown and wrong-way marks, for both players. |
| [GAME 8008E41C](../GAME/func_8008E41C.c) | `snd_load_race_speech` | Loads the voice file for this race: the co-driver in the chosen language, the arcade voice when there are rivals, or the fireworks for the championship finale. |
| [GAME 8008E718](../GAME/func_8008E718.c) | `snd_update_codriver_calls` | The co-driver: follows how far the car has got along the stage and reads out the pace notes for the bends coming up, staying quiet if the car is facing the wrong way. |
| [GAME 8008EFA4](../GAME/func_8008EFA4.c) | `snd_play_codriver_queue` | Speaks the co-driver's waiting words one after the other: starts the first, waits until it ends, then moves the list up. Each word is started twice at once. |
| [GAME 8008F0D0](../GAME/func_8008F0D0.c) | `snd_restart_codriver_at_car` | After a car is put back on the road, makes the co-driver carry on from where the car now is and drops the words still waiting. |
| [GAME 8008FD64](../GAME/func_8008FD64.c) | `snd_queue_pace_note_words` | Turns one pace note into the words the co-driver says, in a fixed order, and swaps left and right when the mirror cheat is on. |
| [GAME 80091E80](../GAME/func_80091E80.c) | `snd_set_speech_volume` | Sets how loud the co-driver and other race voices are. |
| [GAME 80091E8C](../GAME/func_80091E8C.c) | `snd_load_race_speech_safely` | Frees the drawing memory, loads the race voices, then takes the drawing memory back. |
| [GAME 80091FC0](../GAME/func_80091FC0.c) | `snd_get_speech_volume` | Tells how loud the co-driver and other race voices are set. |
| [GAME 80091FD0](../GAME/func_80091FD0.c) | `snd_free_race_speech` | Throws away the race voices from memory and forgets the pace notes. |
| [GAME 80092014](../GAME/func_80092014.c) | `snd_queue_speech` | Adds one spoken word to the end of the co-driver's waiting list, which holds twenty. |
| [GAME 800B7C78](../GAME/func_800B7C78.c) | `snd_play_split_result` | Plays the short sound that tells a player whether a timing point went well or badly. Silent in demos and replays. |
| [GAME 800BFE24](../GAME/func_800BFE24.c) | `snd_mute_engines` | Silences the engine sounds of the players' cars and stops those of the rivals, for example when the game is paused. |
| [GAME 800C0080](../GAME/func_800C0080.c) | `snd_reset_engine_sounds` | Sets up the engine sounds for a new stage: full volume, no sound playing yet for any car, and the tables that link revs and speed to pitch and loudness. |
| [GAME 800C0300](../GAME/func_800C0300.c) | `snd_load_engine_sounds` | Loads the engine sounds of the first player's car from the disc and gets them ready; a second car on screen shares the same sounds. |
| [GAME 800C0460](../GAME/func_800C0460.c) | `snd_update_speed_whine` | Controls the engine sound layer that follows the car's speed instead of its revs, probably the gearbox whine: heard only on the throttle, it swells quickly and wavers after a change up in gears 1 to 3. |
| [GAME 800C0920](../GAME/func_800C0920.c) | `snd_mix_engine` | Mixes a player's engine from several recordings: low revs, coasting, and pulling on the throttle, each with its own loudness and pitch curve. Adds the exhaust pops on gear changes and when lifting off at high revs. |
| [GAME 800C1F48](../GAME/func_800C1F48.c) | `snd_update_player_engine` | Each tick sets a car's engine sound from its revs, speed, gear and engine load, with a different mix for some camera views. |
| [GAME 800C2260](../GAME/func_800C2260.c) | `snd_set_engine_volume` | Sets the overall loudness of the players' engine sounds. |
| [GAME 800C226C](../GAME/func_800C226C.c) | `snd_get_car_sample_base` | Tells the number of the first sample in a car's set of engine sounds; the split-time beeps are found counting on from it. |
| [GAME 800C2288](../GAME/func_800C2288.c) | `snd_get_duel_sample_base` | Tells the number of the first beep sample used in two-driver races, for the closing time gap and the lap-lead warnings. |
| [GAME 800C2290](../GAME/func_800C2290.c) | `snd_free_engine_bank` | Throws away the engine sounds loaded for the race and gives their memory back. |
| [GAME 800C22D4](../GAME/func_800C22D4.c) | `snd_apply_volume_settings` | Turns the player's volume choices into the loudness of engines, tyres, crashes and the co-driver, and decides whether this kind of race must use a simpler sound mix. |
| [GAME 800C247C](../GAME/func_800C247C.c) | `snd_get_distance_volume` | Works out how loud a car's sound should be from its distance to the camera: full when very close, silent beyond 100 units. |
| [GAME 800C259C](../GAME/func_800C259C.c) | `snd_apply_doppler` | Bends the pitch of an engine as it comes towards the camera or moves away, like a passing car in real life, but at a quarter of the true strength. |
| [GAME 800C2810](../GAME/func_800C2810.c) | `snd_is_in_curve_range` | Says whether the revs (or speed) fall in the range where a given engine sample is meant to be heard. |
| [GAME 800C2840](../GAME/func_800C2840.c) | `snd_read_volume_curve` | Reads the loudness, in percent, for the current revs from an engine sound curve, blending between its two nearest points. |
| [GAME 800C29C4](../GAME/func_800C29C4.c) | `snd_read_pitch_curve` | Reads the pitch for the current revs from an engine sound curve, blending between its two nearest points. |
| [GAME 800C2B48](../GAME/func_800C2B48.c) | `snd_is_simple_mix` | Says whether this race uses the simpler sound mix with fewer sounds at once: no exhaust pops and one skid sound for the car instead of one for each wheel. |
| [GAME 800C2B58](../GAME/func_800C2B58.c) | `snd_play_crash_effect` | Plays a knock or breakage sound for a car, quieter when far away; only four can sound at once and the oldest is cut off. |
| [GAME 800C2D14](../GAME/func_800C2D14.c) | `snd_init_crash_effects` | Prepares the crash sounds before a stage: says where the hits, scrapes and breakages start in the sound set and marks the four playing places as empty. |
| [GAME 800C2D64](../GAME/func_800C2D64.c) | `snd_update_effect_volumes` | Keeps the volume of one-off sound effects right as their distance from the camera changes, and forgets those that have ended. |
| [GAME 800C2E6C](../GAME/func_800C2E6C.c) | `snd_play_impact` | Plays the sound of a car hitting something, choosing one of ten samples by how hard the hit is; very light hits are silent. |
| [GAME 800C2ED8](../GAME/func_800C2ED8.c) | `snd_play_part_breaking` | Plays the sound of a car part cracking or breaking, with two alternating samples for one kind of part and a single one for the other. |
| [GAME 800C2F60](../GAME/func_800C2F60.c) | `snd_play_body_scrape` | Plays the sound of the car's body striking or scraping the ground when it is not on its wheels, using a special sample for hard scraping and a random one of four otherwise. |
| [GAME 800C2FF8](../GAME/func_800C2FF8.c) | `snd_set_crash_volume` | Sets the overall loudness of the knock, scrape and breakage sounds. |
| [GAME 800C3004](../GAME/func_800C3004.c) | `snd_stop_effects` | Stops the one-off sound effects that are still playing, for example when the game is paused. |
| [GAME 800C308C](../GAME/func_800C308C.c) | `snd_start_tyre_sample` | Starts one tyre or road sound for a car and remembers which sample it is, whether it is the on-car version, and when it should be swapped for another take, half to three quarters of a second later. |
| [GAME 800C3188](../GAME/func_800C3188.c) | `snd_move_tyre_slot` | Hands a playing tyre sound over from one place to another in a car's list and leaves the old place empty. |
| [GAME 800C31E0](../GAME/func_800C31E0.c) | `snd_reset_tyre_sounds` | Clears the tyre and road sounds of all six cars, so that nothing is remembered as playing, at the start of a stage or before the next driver's turn. |
| [GAME 800C32F8](../GAME/func_800C32F8.c) | `snd_load_surface_bank` | Loads from the disc the set of road and tyre sounds that suits the stage about to be driven, and works out where each surface's sounds sit in it. |
| [GAME 800C3464](../GAME/func_800C3464.c) | `snd_start_surface_change` | When the car moves onto a different kind of ground, starts the rolling and skidding sounds of the new surface and cuts those that should end at once. |
| [GAME 800C569C](../GAME/func_800C569C.c) | `snd_finish_surface_change` | Ends the half-second blend between two kinds of ground: stops the old surface's sounds and makes the new ones the current ones. |
| [GAME 800C5974](../GAME/func_800C5974.c) | `snd_vary_tyre_samples` | Keeps road noise from sounding like a loop: every half to three quarters of a second it swaps the road and skid sounds for another recording of the same surface, picked at random. |
| [GAME 800C5E4C](../GAME/func_800C5E4C.c) | `snd_switch_tyre_sounds_for_view` | When the camera changes, swaps the road-surface sounds already playing for the version recorded for the new kind of view, keeping the same loudness. |
| [GAME 800C62A4](../GAME/func_800C62A4.c) | `snd_update_rain` | Plays the noise of the rain, louder the harder it rains. In chase and cockpit views it rises in pitch and gets softer with speed; in other views it gets louder with speed. |
| [GAME 800C6674](../GAME/func_800C6674.c) | `snd_pick_tyre_surface` | Decides which road surface the tyres should sound like: the one under most wheels, or the latest one touched if they disagree, then starts a half-second blend from the old sound. |
| [GAME 800C6A34](../GAME/func_800C6A34.c) | `snd_set_tyre_sound_volumes` | Sets how loud the rolling, sliding and wheelspin sounds of a car are, from its speed, how much each wheel slips, the pedals and the blend between two road surfaces. |
| [GAME 800C75DC](../GAME/func_800C75DC.c) | `snd_switch_throttle_surface_sound` | On one particular road surface, changes the tyre sound when the driver presses or releases the throttle. |
| [GAME 800C775C](../GAME/func_800C775C.c) | `snd_mute_tyre_sounds` | Silences all the tyre and road surface sounds, for example when the game is paused. |
| [GAME 800C7800](../GAME/func_800C7800.c) | `snd_update_tyre_sounds` | Each tick updates the sound of a car's tyres on the road: surface under the wheels, sliding, speed and wet weather, with an inside or outside version depending on the view. |
| [GAME 800C78F0](../GAME/func_800C78F0.c) | `snd_set_tyre_volume` | Sets the general loudness of the tyre and rain sounds. |
| [GAME 800C7914](../GAME/func_800C7914.c) | `snd_free_tyre_sounds` | Throws away the tyre sounds of the stage from memory when the race is left. |
| [GAME 800F1BD4](../GAME/func_800F1BD4.c) | `snd_set_firework_sound_base` | Remembers the number of the first firework sound, so that whistles and bangs can be picked from the sounds loaded for the finale. |
| [GAME 800F6AF8](../GAME/func_800F6AF8.c) | `hud_play_duel_sounds` | Plays the sounds of the special two-driver rules: beeps for the driver falling behind that rise in pitch over the last six seconds, a sound when a lap is led, and a closing sound. |
| [GAME 800FC2D4](../GAME/func_800FC2D4.c) | `snd_update_rival_engines` | Plays the engine sound of the two rival cars nearest to the camera, with volume and pitch following their distance, movement and revs. |
| [SETUP 80074990](../SETUP/func_80074990.c) | `snd_reset_service_sound_base` | Sets the number of the first menu sound to zero, just before the menu sounds of the service area are chosen. |
| [SETUP 800749A0](../SETUP/func_800749A0.c) | `snd_setup_service_menu_sounds` | Gets the sound of the service area ready: effects at a quarter of the player's volume, music at the chosen volume, and which noise each menu action makes. |
| [SLUS 8001CBAC](../SLUS/func_8001CBAC.c) | `snd_set_music_volume` | Saves the music volume chosen by the player, from 0 to 100. |
| [SLUS 8001CBD0](../SLUS/func_8001CBD0.c) | `snd_get_music_volume` | Tells the music volume chosen by the player, from 0 to 100. |
| [SLUS 8001CBE0](../SLUS/func_8001CBE0.c) | `snd_set_effects_volume` | Saves the sound effects volume chosen by the player, from 0 to 100. |
| [SLUS 8001CC08](../SLUS/func_8001CC08.c) | `snd_get_effects_volume` | Tells the sound effects volume chosen by the player, from 0 to 100. |
| [SLUS 8001CC20](../SLUS/func_8001CC20.c) | `snd_set_codriver_volume` | Saves the co-driver's voice volume chosen by the player, from 0 to 100. |
| [SLUS 8001CC4C](../SLUS/func_8001CC4C.c) | `snd_get_codriver_volume` | Tells the co-driver's voice volume chosen by the player, from 0 to 100. |
| [SLUS 8001CC64](../SLUS/func_8001CC64.c) | `snd_set_stereo_option` | Saves the two-way choice at the bottom of the sound page, most likely stereo or mono. |
| [SLUS 8001CC90](../SLUS/func_8001CC90.c) | `snd_get_stereo_option` | Tells the two-way choice at the bottom of the sound page, most likely stereo or mono; only the sound pages themselves ask for it. |
| [SLUS 80027438](../SLUS/func_80027438.c) | `snd_set_effect_volume` | Changes the loudness of one sound already playing, sharing it between left and right when stereo is on. |
| [SLUS 80027578](../SLUS/func_80027578.c) | `snd_play_effect` | Starts a sound effect at a given volume on a free voice and returns a ticket to control it later, or -1 if it cannot play. |
| [SLUS 80027820](../SLUS/func_80027820.c) | `snd_unload_last_bank` | Removes the sound bank loaded last and gives back its sound memory. |
| [SLUS 800278DC](../SLUS/func_800278DC.c) | `snd_install_bank` | Takes a sound bank already read from disc, sends its samples to the sound chip and makes its sounds playable; up to four banks can be in use. |
| [SLUS 80027A84](../SLUS/func_80027A84.c) | `snd_update_voices` | Once per turn of the main loop, starts and stops the sounds that were asked for and frees the voices that have finished. |
| [SLUS 80027BA0](../SLUS/func_80027BA0.c) | `snd_shut_down` | Silences everything, forgets all voices and sound banks and closes the sound chip. |
| [SLUS 80027CA0](../SLUS/func_80027CA0.c) | `snd_start_up` | Starts the sound system from clean: 24 free voices, no sound bank, full overall volume; if it was already running it closes it first. |
| [SLUS 80027E48](../SLUS/func_80027E48.c) | `snd_set_master_volume` | Sets the overall loudness of everything the sound chip plays, from silent to full. |
| [SLUS 80027EA4](../SLUS/func_80027EA4.c) | `snd_set_effect_pitch` | Makes a sound already playing higher or lower, as the engine does when the revs change. |
| [SLUS 80027F84](../SLUS/func_80027F84.c) | `snd_get_effect_volume` | Tells the current loudness of one sound that is playing, or 0 if that sound is gone. |
| [SLUS 80027FE8](../SLUS/func_80027FE8.c) | `snd_is_playing` | Tells whether a sound started earlier is still in use. |
| [SLUS 8002805C](../SLUS/func_8002805C.c) | `snd_stop_effect` | Silences and stops one sound started earlier, freeing its voice. |
| [SLUS 80028120](../SLUS/func_80028120.c) | `snd_silence_all_voices` | Silences all 24 sound channels at once and marks them free. |
| [SLUS 800281A4](../SLUS/func_800281A4.c) | `snd_run_clean_up` | Clean-up job that closes the sound system when the running part of the program ends. |
| [SLUS 800281CC](../SLUS/func_800281CC.c) | `snd_release_effect` | Lets go of a sound just started: it plays to its end, but nobody can control it any more and its voice may be reused. |
| [SLUS 80039A94](../SLUS/func_80039A94.c) | `snd_play_music` | Starts a music track from the disc: stops the one playing, finds the file, picks one of the tracks woven together in it, sets the volume and starts streaming, repeating if asked. |
| [SLUS 80039CBC](../SLUS/func_80039CBC.c) | `snd_stop_music` | Stops the disc music before a file is loaded: silences it, takes the drive out of music mode and cancels any repeat. |
| [SLUS 80039D54](../SLUS/func_80039D54.c) | `snd_stop_music_on_restart` | Stops the disc music when a race is restarted: silences it, takes the drive out of music mode and cancels any repeat. |
| [SLUS 80039DEC](../SLUS/func_80039DEC.c) | `snd_set_disc_volume` | Sets how loud the sound coming straight from the disc is, both the music and the sound of the films, the same on left and right. |
| [SLUS 80039E58](../SLUS/func_80039E58.c) | `snd_repeat_music` | Checked on every turn of the main loop: when a track that must repeat has ended, starts it again from the beginning. |
