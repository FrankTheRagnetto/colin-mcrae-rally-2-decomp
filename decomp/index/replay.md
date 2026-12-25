# Replays

Recording a run and playing it back.

| piece | name | what it does |
|---|---|---|
| [GAME 8006A970](../GAME/func_8006A970.c) | `replay_prepare_recordings` | Gets a recording ready for each car before the start: an empty one for a player, a ready-made one for a computer opponent in head-to-head, the final scene after the championship, and the ghost in time trials. |
| [GAME 8006ACE8](../GAME/func_8006ACE8.c) | `replay_handle_camera_buttons` | While a replay is showing, lets the player press L1 to switch between trackside and follow views, and R1 to jump to the next car. |
| [GAME 8006C7E0](../GAME/func_8006C7E0.c) | `replay_restart_after_fade` | Starts the replay behind the end-of-stage screen again from its beginning: the player's car, the second car where there is one, the camera and the ghost. |
| [GAME 8006DF70](../GAME/func_8006DF70.c) | `replay_load_demo_run` | Loads from disc the recorded drive used by the self-playing demo and asks for it to be started. |
| [GAME 8006E124](../GAME/func_8006E124.c) | `replay_is_playing` | Tells whether a car is being driven by a recording rather than by a player. |
| [GAME 8006E154](../GAME/func_8006E154.c) | `replay_is_recording` | Tells whether a car's run is being recorded at the moment. |
| [GAME 8006E1F0](../GAME/func_8006E1F0.c) | `replay_get_recording` | Hands back the recording that belongs to a car. |
| [GAME 800B7F6C](../GAME/func_800B7F6C.c) | `replay_pack_controls` | Squeezes the driver's controls of one tick (steering, throttle, brake, gear change, handbrake) into four bytes and counts how many ticks they have been held. |
| [GAME 800B80D8](../GAME/func_800B80D8.c) | `replay_restore_car_record` | Puts a saved copy of the whole car back in place, but keeps the car's current 3D model links and wheel mounting points. |
| [GAME 800B820C](../GAME/func_800B820C.c) | `replay_restore_start_state` | Puts the car back exactly as it was when the recording began: position, movement, damage and place on the route, with the roadside objects standing again. |
| [GAME 800B8474](../GAME/func_800B8474.c) | `replay_controls_unchanged` | Checks whether the driver's controls are the same as in the last recorded entry, so the entry can just be made longer instead of writing a new one. |
| [GAME 800B85C4](../GAME/func_800B85C4.c) | `replay_create_recording` | Sets aside memory for a new, empty recording with room for a chosen number of control changes. At most five can be made. |
| [GAME 800B8748](../GAME/func_800B8748.c) | `replay_start_recording` | Starts recording a car's run: marks the recording as active, empties it and stores the car's full starting state, or a lighter one for the simple kind. |
| [GAME 800B8AC8](../GAME/func_800B8AC8.c) | `replay_record_step` | Once per tick, for each active recording, saves the driver's controls (not the car's path) and notes when the phase of the race changes. |
| [GAME 800B8FC0](../GAME/func_800B8FC0.c) | `replay_start_playback` | Starts playing a recording on a car: puts the car back in its saved starting state, resets weather and roadside objects, and resets the rivals too when there are any. |
| [GAME 800B92A4](../GAME/func_800B92A4.c) | `replay_play_step` | Plays back one tick of a recording: restores the start state the first time, then feeds the saved controls to the car as if a driver were pressing them. |
| [GAME 800B99C8](../GAME/func_800B99C8.c) | `replay_load_recording` | Loads a recording from a file and throws it away if its size does not match what its header promises. |
| [GAME 800B9AC4](../GAME/func_800B9AC4.c) | `replay_unpack_stage_recordings` | Picks the ready-made runs out of the stage's file: one for time trial or the demo, or a pair chosen by difficulty or challenge setting for the super special stage. |
| [GAME 800B9C90](../GAME/func_800B9C90.c) | `replay_reset_recording_slots` | Empties the ten recording places, five for runs made in the race and five for ready-made ones, and links them in one list. |
| [GAME 800B9D10](../GAME/func_800B9D10.c) | `replay_stop_recording` | Stops recording a run and closes its last entry. |
| [GAME 800B9D80](../GAME/func_800B9D80.c) | `replay_play_all` | Every tick, moves all the recordings being played one step forward, except in the self-running demo of an arcade race. |
| [GAME 800B9E08](../GAME/func_800B9E08.c) | `replay_stop_playback` | Stops playing back a recorded run. |
| [GAME 800B9E38](../GAME/func_800B9E38.c) | `replay_get_stage_data_end` | Gives the spot in memory just after the ready-made runs, where the next stage data can be put. |
| [GAME 800B9E48](../GAME/func_800B9E48.c) | `replay_get_stage_recording` | Hands back one of the two ready-made runs that came with the stage. |
| [GAME 800B9E64](../GAME/func_800B9E64.c) | `replay_free_all_recordings` | Frees every recording and empties the list when the race is taken down. |
| [GAME 800B9F0C](../GAME/func_800B9F0C.c) | `replay_link_recording` | Works out where each part of a recording sits in memory (starting states, control entries, lengths) and, for a ready-made one, adds it to the list. |
| [GAME 800B9FC0](../GAME/func_800B9FC0.c) | `replay_open_stage_recording` | Makes a ready-made run from the stage's file ready to be played, if there is one. The ghost car uses it. |
| [GAME 800F88C8](../GAME/func_800F88C8.c) | `replay_free_recordings` | Frees the memory of all the recorded runs, up to ten in two groups of five, and sets both counts back to zero. |
