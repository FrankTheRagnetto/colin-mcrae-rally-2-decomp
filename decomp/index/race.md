# Race and timer

The race loop that runs 30 times a second, the stopwatch, split times, penalties, start and finish.

| piece | name | what it does |
|---|---|---|
| [FRONTEND 80060FC8](../FRONTEND/func_80060FC8.c) | `race_set_player_count` | Stores how many players are taking part. |
| [FRONTEND 80060FF4](../FRONTEND/func_80060FF4.c) | `race_set_game_mode` | Stores which kind of game was chosen: rally, time trial, knock-out challenge or one of the arcade modes. |
| [FRONTEND 8006101C](../FRONTEND/func_8006101C.c) | `race_set_difficulty` | Stores the chosen difficulty: novice, intermediate or expert. |
| [FRONTEND 80061044](../FRONTEND/func_80061044.c) | `race_set_taking_turns` | Stores whether the players drive one after the other instead of together on a split screen. |
| [FRONTEND 80061070](../FRONTEND/func_80061070.c) | `race_set_challenge_cpu_level` | Stores how good the computer drivers are in the knock-out challenge; zero means there are none, only human players. |
| [FRONTEND 800611EC](../FRONTEND/func_800611EC.c) | `race_get_saved_laps` | Tells the number of laps last chosen in the arcade race options, so the menu can show it again. |
| [FRONTEND 80061204](../FRONTEND/func_80061204.c) | `race_set_saved_laps` | Remembers the number of laps chosen in the arcade race options for the next time. |
| [FRONTEND 8006122C](../FRONTEND/func_8006122C.c) | `race_get_saved_rival_count` | Tells how many rival cars were last chosen for a single-player arcade race, so the menu can show it again. |
| [FRONTEND 80061244](../FRONTEND/func_80061244.c) | `race_set_saved_rival_count` | Remembers how many rival cars, from one to five, were chosen for a single-player arcade race. |
| [FRONTEND 800612B0](../FRONTEND/func_800612B0.c) | `race_set_ghost_enabled` | Switches the ghost car on or off in the settings when the options page is confirmed. |
| [FRONTEND 800612DC](../FRONTEND/func_800612DC.c) | `race_set_cheat_switch` | Turns one of the eight bonus cheats on or off in the settings, as chosen on the cheats page. |
| [FRONTEND 80061324](../FRONTEND/func_80061324.c) | `race_backup_cheat_switches` | Remembers which bonus cheats are on when the cheats page opens, so the player can back out without changing them. |
| [FRONTEND 80061338](../FRONTEND/func_80061338.c) | `race_restore_cheat_switches` | Puts the bonus cheats back as they were when the cheats page opened, if the player leaves without confirming. |
| [FRONTEND 8006134C](../FRONTEND/func_8006134C.c) | `race_apply_allowed_cheats` | Before a race, works out which of the switched-on bonus cheats may work: only one in the demo, the first rally mode and the knockout; three in arcade races with rivals; all in the other modes. |
| [FRONTEND 80061460](../FRONTEND/func_80061460.c) | `race_set_catch_up_help` | Switches on or off the help that gives the car behind more power in two-player arcade races. |
| [FRONTEND 80061488](../FRONTEND/func_80061488.c) | `race_save_duel_time_gap` | Stores in the settings the time gap needed to win a two-player race played under the time-gap rule. |
| [FRONTEND 800614B0](../FRONTEND/func_800614B0.c) | `race_save_duel_laps_led` | Stores in the settings how many laps a player must lead to win a two-player race played under the laps-in-front rule. |
| [FRONTEND 800614DC](../FRONTEND/func_800614DC.c) | `race_get_saved_duel_time_gap` | Tells the winning time gap last chosen for two-player races, so the option page shows it again. |
| [FRONTEND 800614F4](../FRONTEND/func_800614F4.c) | `race_get_saved_duel_laps_led` | Tells the number of laps to lead last chosen for two-player races, so the option page shows it again. |
| [FRONTEND 800616B0](../FRONTEND/func_800616B0.c) | `race_reset_knockout_players` | Wipes the eight player entries of the knockout challenge and gives each the default gearbox and camera choices. |
| [FRONTEND 800618A0](../FRONTEND/func_800618A0.c) | `race_enter_human_player` | Marks a starting place as taken by a person. As a guest, whose profile is never saved, the player also starts with the first car, no points, no time and the default camera. |
| [FRONTEND 800619C8](../FRONTEND/func_800619C8.c) | `race_restore_standings` | When a saved championship is loaded, rebuilds the points and rally-time tables from what was stored for each driver and sorts them. Human players go in the last places. |
| [FRONTEND 800649C8](../FRONTEND/func_800649C8.c) | `race_reset_setup` | At first start, puts the race choices back to standard: first rally, first stage, three laps, and a fresh knockout table. |
| [FRONTEND 800655B4](../FRONTEND/func_800655B4.c) | `race_pick_special_rival_car` | Picks at random a car for the arcade rivals from the same small group as the player's (three cars in one group, four in the other), never one of the two cars it is told to avoid. |
| [FRONTEND 80065798](../FRONTEND/func_80065798.c) | `race_set_arcade_level` | Stores which of the three arcade groups of races was chosen in the menu. |
| [FRONTEND 800657C0](../FRONTEND/func_800657C0.c) | `race_set_lap_count` | Stores the number of laps chosen in the menu. |
| [FRONTEND 800657E8](../FRONTEND/func_800657E8.c) | `race_set_rival_count` | Stores how many computer-driven cars take part in an arcade race; two-player races set it to none. |
| [FRONTEND 80065814](../FRONTEND/func_80065814.c) | `race_set_knockout_rounds` | Stores how many rounds the knockout tournament has, from one (just a final) to four (starting with eight duels). |
| [FRONTEND 80065838](../FRONTEND/func_80065838.c) | `race_set_knockout_unused_number` | Stores a small number (0 to 7) in the knockout tournament settings; the tournament menu always sets it to 1. What it is for was not found. |
| [FRONTEND 80065860](../FRONTEND/func_80065860.c) | `race_set_knockout_rally` | Stores in which rally's arena the knockout tournament is run. |
| [FRONTEND 800658E0](../FRONTEND/func_800658E0.c) | `race_set_fixed_weather` | Switches on or off one fixed weather for the whole rally, instead of a drawn one, and stores which weather it is. |
| [FRONTEND 800658F4](../FRONTEND/func_800658F4.c) | `race_set_duel_rules_on` | Switches the special two-driver winning rules on or off. |
| [FRONTEND 80065934](../FRONTEND/func_80065934.c) | `race_set_duel_rule` | Stores the winning rule for a two-driver race: a number of laps, opening a time gap, or leading for a number of laps. |
| [FRONTEND 80065958](../FRONTEND/func_80065958.c) | `race_set_duel_time_gap` | Stores the lead, in seconds, a driver must open to win a two-driver race. |
| [FRONTEND 80065980](../FRONTEND/func_80065980.c) | `race_set_duel_laps_to_lead` | Stores how many laps a driver must lead to win a two-driver race. |
| [FRONTEND 800659A8](../FRONTEND/func_800659A8.c) | `race_pick_rival_car` | Picks at random one of the twelve ordinary cars for the arcade rivals, never the same model as the two cars it is told to avoid. |
| [FRONTEND 8008C814](../FRONTEND/func_8008C814.c) | `race_set_up_attract_demo` | Prepares the self-playing demo shown when nobody touches the menus, alternating between an arcade race and a rally stage. |
| [GAME 80060FF8](../GAME/func_80060FF8.c) | `race_update_ready_state` | First moment of a stage: resets everything for a fresh start, puts each player's chosen camera in place, runs one turn of the race and then hands over to the countdown (or to the demo or special scene). |
| [GAME 800666DC](../GAME/func_800666DC.c) | `race_pause` | Freezes the race and opens the pause menu, turning the music down to silence. |
| [GAME 80066734](../GAME/func_80066734.c) | `race_is_paused` | Tells whether the race is paused right now. |
| [GAME 80066790](../GAME/func_80066790.c) | `race_draw_paused_views` | Draws the picture for every view on screen while the race is paused. |
| [GAME 80066C98](../GAME/func_80066C98.c) | `race_restart` | Starts the run again after the player confirmed it in the pause menu: asks every player's game state to end, marks a restart and closes the pause. |
| [GAME 80066D10](../GAME/func_80066D10.c) | `race_restart_with_fade` | The restart line of the pause menu: fades the picture to black and back, and starts the run again while the screen is black. |
| [GAME 80066D84](../GAME/func_80066D84.c) | `race_restart_from_setup` | The second kind of restart, offered in two game modes, time trial included: ends the run and leaves the race program, instead of starting again on the spot. |
| [GAME 80066E04](../GAME/func_80066E04.c) | `race_quit` | The quit line of the pause menu: ends the run for every player, marks that the race must be left, and closes the pause. In challenge mode it also leaves a mark on the knockout board. |
| [GAME 8006948C](../GAME/func_8006948C.c) | `race_draw_ready_state` | Draws the race in the short moment after loading, just before the countdown; draws nothing in the knock-out tournament, which has its own introduction screen. |
| [GAME 800694F4](../GAME/func_800694F4.c) | `race_draw_countdown_state` | Draws the race during the countdown; when two drivers race head to head it also shows who is against whom. |
| [GAME 80069554](../GAME/func_80069554.c) | `race_draw_driving_state` | Draws the race while the players are driving, with all the race information on screen. |
| [GAME 80069614](../GAME/func_80069614.c) | `race_draw_finished_state` | Draws the race after a player crosses the line; with two views the race information disappears after a little over three seconds. |
| [GAME 80069694](../GAME/func_80069694.c) | `race_draw_results_state` | Draws the end-of-stage screen: the replay without race information, with the results menu on top. |
| [GAME 80069704](../GAME/func_80069704.c) | `race_draw_nothing` | Does nothing: fills the drawing place of a race phase that has nothing to show. |
| [GAME 8006970C](../GAME/func_8006970C.c) | `race_draw_demo_state` | Draws the self-playing demo: the race without speed or timer, and one line of text at the top left. |
| [GAME 8006A764](../GAME/func_8006A764.c) | `race_set_up_new_race` | First step of every race: clears the old sounds and, at the start of a championship, rally or arcade series, the standings; then builds the scene, the pause menu and the empty recordings. |
| [GAME 8006AFA0](../GAME/func_8006AFA0.c) | `race_run_tick` | Runs one thirtieth of a second of the race: works out who controls each car, moves the cars, updates clock, cameras and sounds, then prepares the wheels, dust and fades for drawing. |
| [GAME 8006BB44](../GAME/func_8006BB44.c) | `race_update_countdown_state` | Runs the five-second countdown before the start; at zero it releases the cars, starts recording the run and starts the ghost, the recorded rival and the music. |
| [GAME 8006C09C](../GAME/func_8006C09C.c) | `race_update_driving_state` | Runs the race while a player is driving: refreshes the stopwatch, checks whether they have crossed the finish, and if so ends their run and switches to a trackside view. |
| [GAME 8006C298](../GAME/func_8006C298.c) | `race_update_finished_state` | After the finish line: lets the car roll on for a few seconds, stops the recording, then once every player is done works out the results and records and opens the end-of-stage menu. |
| [GAME 8006C990](../GAME/func_8006C990.c) | `race_update_results_state` | Runs the end-of-stage screen: keeps the replay of the run playing behind the menu, fading out and starting it again each time it ends. After a special final scene it sets off fireworks instead. |
| [GAME 8006CB64](../GAME/func_8006CB64.c) | `race_update_demo_state` | Runs the self-playing demo: starts a recorded drive with no vibration and leaves when the recording ends or the lap is done. |
| [GAME 8006CCC4](../GAME/func_8006CCC4.c) | `race_restart_in_place` | Gets the same stage ready to be driven again without reloading it: puts back cars, roadside objects and cameras, stops the recordings and clears the restart request. |
| [GAME 8006CFCC](../GAME/func_8006CFCC.c) | `race_choose_what_comes_next` | When everyone is done with the end screen, decides what follows: next player's go, a restart, the next stage, the service area, or back to the menus. |
| [GAME 8006DE0C](../GAME/func_8006DE0C.c) | `race_leave_results_screen` | Leaves the end-of-stage screen: keeps each player's results, stops the replays and the ghost, and moves everyone on; in the knock-out it either leaves the race or gets ready for another match. |
| [GAME 8006DF4C](../GAME/func_8006DF4C.c) | `race_get_countdown_time` | Tells how far the five-second countdown has got, in hundredths of a second, never more than 4.99 seconds. |
| [GAME 8006DFC8](../GAME/func_8006DFC8.c) | `race_reset_cleanup_mark` | Notes that, when the race closes, every waiting clean-up job must be run, none kept back. |
| [GAME 8006DFD4](../GAME/func_8006DFD4.c) | `race_get_paused_blend` | Gives the in-between-steps value used to place the camera and work out screen fades while the game is paused; no piece was found that ever sets it. |
| [GAME 8006DFE4](../GAME/func_8006DFE4.c) | `race_close_down` | Closes the race before another part of the game takes over: silences all sounds and runs the waiting clean-up jobs, once only. |
| [GAME 8006E03C](../GAME/func_8006E03C.c) | `race_get_elapsed_time` | Turns the number of race steps so far into time, in hundredths of a second. |
| [GAME 8006E074](../GAME/func_8006E074.c) | `race_request_restart` | Marks that the race must be started again. |
| [GAME 8006E084](../GAME/func_8006E084.c) | `race_request_restart_via_setup` | Adds to a restart request that the game must first go back to the set-up part instead of starting again at once; only used in single-rally and time-trial modes. |
| [GAME 8006E094](../GAME/func_8006E094.c) | `race_request_exit` | Marks that the race must be left for good, so the game goes back out instead of moving to the next go. |
| [GAME 8006E0A4](../GAME/func_8006E0A4.c) | `race_get_time_since_finish` | Tells how long the after-finish phase has lasted, as a counter that stops at 100; the race screen uses it to wait before showing the result message. |
| [GAME 8006E0B4](../GAME/func_8006E0B4.c) | `race_get_unlocked_extra` | Tells which extra, numbered 1 to 8, a player has just unlocked, so the end screen can name it. |
| [GAME 8006E0D0](../GAME/func_8006E0D0.c) | `race_get_won_car` | Tells which car a player has just won, so the end screen can name it. |
| [GAME 8006E0EC](../GAME/func_8006E0EC.c) | `race_get_reward_flags` | Gives the list of rewards a player has just earned, such as a won car or an unlocked extra. |
| [GAME 8006E108](../GAME/func_8006E108.c) | `race_rearm_finale_replay` | Lets the closing scene of a championship start its replay again the next time the end screen is shown. |
| [GAME 8006E114](../GAME/func_8006E114.c) | `race_request_clock_reset` | Asks for the race clock to be set back to zero when the next countdown begins. |
| [GAME 8006E184](../GAME/func_8006E184.c) | `race_get_collision_loser` | In a two-car special stage, tells which player lost because the two cars touched, or minus one if nobody did. |
| [GAME 8006E194](../GAME/func_8006E194.c) | `race_is_shared_results_stage` | Says whether two or more players are on screen and the race has reached its closing full-screen stage, after the finish, so only one shared view is drawn. |
| [GAME 8006E324](../GAME/func_8006E324.c) | `race_run_state_machine` | The race's main entry, called over and over: the first time it works out how the players share the race and sets up its phases, then it runs the current phase or the pause menu. |
| [GAME 8006E770](../GAME/func_8006E770.c) | `race_mark_not_set_up` | Marks the race as not set up, so its phases are built from scratch the next time it runs. |
| [GAME 8006E77C](../GAME/func_8006E77C.c) | `race_advance_turn` | Passes the go to the next player when players take turns; it can also ask for the race phases to be set up again. |
| [GAME 8006E7A8](../GAME/func_8006E7A8.c) | `race_reset_turn` | Gives the go back to the first player. |
| [GAME 8006E7B4](../GAME/func_8006E7B4.c) | `race_request_knockout_match` | In the knock-out, asks for the race phases to be set up again for the match about to be driven. |
| [GAME 8006E7C4](../GAME/func_8006E7C4.c) | `race_is_knockout_match_set_up` | Tells whether the race has already been set up for the next knock-out match. |
| [GAME 8006E7D4](../GAME/func_8006E7D4.c) | `race_clear_knockout_match_set_up` | Clears the note saying that the next knock-out match has been set up, once the match screen has faded and the game moves on. |
| [GAME 8006E7E0](../GAME/func_8006E7E0.c) | `race_get_current_turn` | Gives the number of the player whose go it is when players take turns on the same stage. |
| [GAME 8006E7F0](../GAME/func_8006E7F0.c) | `race_get_player_setup` | Gives how the players share this race: alone, two at once, players taking turns, or a knock-out match. |
| [GAME 8006E800](../GAME/func_8006E800.c) | `race_get_state_table` | Gives the list that says which phase each player is in (countdown, driving, finished, results). |
| [GAME 8006E978](../GAME/func_8006E978.c) | `race_start_stopwatch` | Notes the present moment as the starting point of a player's stopwatch. |
| [GAME 8006E9B0](../GAME/func_8006E9B0.c) | `race_update_stopwatch` | Brings a player's stopwatch up to date: time now minus the moment it was started, in hundredths of a second. |
| [GAME 8006E9FC](../GAME/func_8006E9FC.c) | `race_reset_stopwatch` | Sets a player's stopwatch back to zero. |
| [GAME 8006EA14](../GAME/func_8006EA14.c) | `race_get_stopwatch` | Tells what a player's stopwatch reads, in hundredths of a second; also used to time waits in the countdown and in effects. |
| [GAME 8006EA30](../GAME/func_8006EA30.c) | `race_add_stopwatch_seconds` | Adds a number of whole seconds to a player's stopwatch; the results code uses it to add 3 minutes to the player marked as beaten in a two-car stage. |
| [GAME 8006EA64](../GAME/func_8006EA64.c) | `race_prepare_start` | Gets everything ready once before a race starts: cameras, recordings, rival cars, clock and finishing order, route tracking, race screen and co-driver calls. |
| [GAME 8006EFFC](../GAME/func_8006EFFC.c) | `race_reset_timing` | Wipes split times, lap times, finish marks and running order before a race, and puts the cars in their starting order. |
| [GAME 8006F338](../GAME/func_8006F338.c) | `race_update_clock` | The race timer: moves the clock on by one step, then notes split times, lap times, finish times and the running order for every car still racing. |
| [GAME 8006F46C](../GAME/func_8006F46C.c) | `race_note_checkpoint_pass` | When a car passes a timing point, stores its time there and in which place it came through, and tells the car ahead who is right behind it. |
| [GAME 8006F758](../GAME/func_8006F758.c) | `race_advance_clock` | Moves the race clock on by one step, with a small random wobble so the hundredths look natural; if the time limit is reached the clock is stopped at 59:59.99. |
| [GAME 8006F8B0](../GAME/func_8006F8B0.c) | `race_reset_clock` | Sets the race clock back to zero at the moment the countdown ends. |
| [GAME 8006F8C4](../GAME/func_8006F8C4.c) | `race_get_clock` | Tells the race time so far, in hundredths of a second. |
| [GAME 8006F8D4](../GAME/func_8006F8D4.c) | `race_get_split_time` | Tells a player's time at a given timing point. |
| [GAME 8006F8FC](../GAME/func_8006F8FC.c) | `race_is_time_limit_reached` | Tells whether the race clock ran out of time. |
| [GAME 8006F90C](../GAME/func_8006F90C.c) | `race_get_finish_time` | Tells the time at which a car finished the race; answers -1 when no car is given. |
| [GAME 8006F930](../GAME/func_8006F930.c) | `race_check_car_timing` | For one car, checks whether it has just passed a timing point, completed a lap or finished, and records whichever happened. |
| [GAME 8006F9B4](../GAME/func_8006F9B4.c) | `race_record_finish` | Records that a car has finished: its final time and, in races with several cars, its place in the finishing order. |
| [GAME 8007F108](../GAME/func_8007F108.c) | `race_get_car_count` | Works out how many cars take part: players plus rivals in a race against rivals, always two in a head-to-head, otherwise just the players on screen. |
| [GAME 8008E528](../GAME/func_8008E528.c) | `race_play_countdown_calls` | During the countdown, has the voice call the last three seconds and sets the start lights for races against other cars. |
| [GAME 80091F90](../GAME/func_80091F90.c) | `race_has_codriver` | Tells whether this race has a co-driver: yes everywhere except in arcade. |
| [GAME 800AB73C](../GAME/func_800AB73C.c) | `race_sort_turn_times` | Puts the times of the players who drove one after the other in order, fastest first, for the final table of a time trial. |
| [GAME 800B3148](../GAME/func_800B3148.c) | `race_clear_unused_start_flag` | Sets to zero a marker that nothing else in the race program looks at; it is called on every tick of the countdown and looks like a leftover. |
| [GAME 800B3240](../GAME/func_800B3240.c) | `race_fade_and_continue` | The continue choice after a race: fades each screen to black, and while the first one is black leaves the results and moves on to the next stage or player. |
| [GAME 800B32B4](../GAME/func_800B32B4.c) | `race_continue_on_page_open` | Moves the game on from the results as soon as a certain after-race page opens, with no fade and no question. |
| [GAME 800B32D4](../GAME/func_800B32D4.c) | `race_restart_through_setup` | The second kind of restart, offered after a single rally or a time trial: it leaves the race and goes back through the program that comes before it, instead of starting again on the spot. |
| [GAME 800B334C](../GAME/func_800B334C.c) | `race_fade_and_restart` | The restart choice after a race: fades each screen to black, and starts again while the first one is black. |
| [GAME 800B3458](../GAME/func_800B3458.c) | `race_quit_from_results` | The quit choice after a race: tells the game to leave for good. In the knockout tournament it also marks the tournament board as abandoned. |
| [GAME 800B34F8](../GAME/func_800B34F8.c) | `race_continue_on_final_page_open` | Starts the fade out and the move onwards as soon as the last page of the championship opens. |
| [GAME 800B3518](../GAME/func_800B3518.c) | `race_restart_when_dark` | Asks for the race to be started again, for every player at once. |
| [GAME 800B3588](../GAME/func_800B3588.c) | `race_leave_results` | While the screen is black after the results, stops the replays, asks for the next step of the game and switches off the championship finale scene. |
| [GAME 800B75B0](../GAME/func_800B75B0.c) | `race_get_ranked_driver_name` | Finds which driver holds a given place, in the ranking at a timing point or in a two-car duel, and writes that name in capitals. |
| [GAME 800B7C70](../GAME/func_800B7C70.c) | `race_stub_setup` | Does nothing: an empty piece still called once while the race is being set up. |
| [GAME 800B7D38](../GAME/func_800B7D38.c) | `race_write_competitor_name` | Writes the name of a competitor from the list of drivers, using the player's own name when that competitor is a human. |
| [GAME 800BA048](../GAME/func_800BA048.c) | `race_record_knockout_result` | Enters the result of a knockout duel: both times and the winner, then moves on to the next duel and puts winners into the next round. |
| [GAME 800BA374](../GAME/func_800BA374.c) | `race_run_knockout_screen` | Runs the challenge's knockout table between races: shows the duels, counts up the times, launches the next race, slides winners to the next round and ends the cup after the final. |
| [GAME 800BB070](../GAME/func_800BB070.c) | `race_end_knockout_if_over` | Checks whether the challenge is over, because the final has been run or no human driver won a duel in the round. If so it resets the knockout screen and says yes. |
| [GAME 800BB0F8](../GAME/func_800BB0F8.c) | `race_set_knockout_rerun` | Marks that a restart in the challenge concerns only the current duel, not the whole knockout. |
| [GAME 800BB108](../GAME/func_800BB108.c) | `race_is_knockout_rerun` | Tells whether a restart in the challenge concerns only the current duel, not the whole knockout. |
| [GAME 800BB118](../GAME/func_800BB118.c) | `race_clear_knockout_rerun` | Forgets the mark that only the current duel of the challenge was to be run again. |
| [GAME 800C94D0](../GAME/func_800C94D0.c) | `race_update_checkpoints` | Each tick checks how far every car has moved along the route and notices when it passes a checkpoint, completes a lap or finishes. |
| [GAME 800C9564](../GAME/func_800C9564.c) | `race_place_checkpoints` | Works out where the timing points of the stage are: the marked points of the route, or in arcade races four points evenly spread round the lap. |
| [GAME 800C974C](../GAME/func_800C974C.c) | `race_reset_car_progress` | Clears a car's progress for a new run: laps, checkpoints and finished mark, and sets which lap and checkpoint will be its finish. |
| [GAME 800C99B4](../GAME/func_800C99B4.c) | `race_advance_car_progress` | Moves a car's progress along the route one point at a time up to where it is now, so that no checkpoint, lap or finish is missed, also when it drives backwards. |
| [GAME 800C9B8C](../GAME/func_800C9B8C.c) | `race_check_checkpoint` | Notices when a car reaches the next checkpoint it was due to pass, marks it as passed and sets the one after; checkpoints must be taken in order. |
| [GAME 800C9DD8](../GAME/func_800C9DD8.c) | `race_setup_checkpoints` | When a stage is loaded, prepares the checkpoints, the number of cars and the number of laps; the third arcade mode gets no lap limit. |
| [GAME 800C9E78](../GAME/func_800C9E78.c) | `race_reset_all_progress` | Resets the progress of every car for a new run; in a head-to-head stage the two cars get different starting points and finishes. |
| [GAME 800C9F20](../GAME/func_800C9F20.c) | `race_save_start_progress` | At the start signal, remembers where on the route every car stands, so that the replay can begin from the same place. |
| [GAME 800C9FC4](../GAME/func_800C9FC4.c) | `race_has_car_changed_point` | Tells whether a car has moved to another point of the route on this tick, a quick first check before looking at laps and splits. |
| [GAME 800C9FE8](../GAME/func_800C9FE8.c) | `race_is_checkpoint_passed_now` | Tells whether a car has passed a checkpoint on this tick. |
| [GAME 800CA00C](../GAME/func_800CA00C.c) | `race_is_start_line_crossed_now` | Tells whether a car has crossed the start line forwards on this tick, on courses driven in laps. |
| [GAME 800CA030](../GAME/func_800CA030.c) | `race_is_lap_completed_now` | Tells whether a car has completed a lap on this tick. |
| [GAME 800CA054](../GAME/func_800CA054.c) | `race_has_car_finished` | Tells whether a car has finished the race. |
| [GAME 800CA078](../GAME/func_800CA078.c) | `race_get_lap` | Tells which lap a car is on; it is below zero until the car first crosses the start line. |
| [GAME 800CA09C](../GAME/func_800CA09C.c) | `race_get_car_progress_point` | Tells which point of the route a car has been counted up to. |
| [GAME 800CA0C0](../GAME/func_800CA0C0.c) | `race_get_net_progress` | Tells how far along the route a car is, going back down if it drives backwards; used to rank cars and to help the one behind. |
| [GAME 800CA0E4](../GAME/func_800CA0E4.c) | `race_get_last_checkpoint_lap` | Tells the lap in which a car passed its latest checkpoint, used to file split and lap times under the right lap. |
| [GAME 800CA108](../GAME/func_800CA108.c) | `race_get_last_checkpoint` | Tells the number of the latest checkpoint a car has passed. |
| [GAME 800CA12C](../GAME/func_800CA12C.c) | `race_get_split_number` | Tells how many timing points a car has passed so far (on circuits, within the current lap), so its time can be filed under the right one. |
| [GAME 800CA150](../GAME/func_800CA150.c) | `race_get_tracked_car_count` | Tells how many cars are being timed on this stage. |
| [GAME 800CA160](../GAME/func_800CA160.c) | `race_get_timing_point_count` | Tells how many timing points the stage has, counting the start. |
| [GAME 800CA170](../GAME/func_800CA170.c) | `race_get_timing_point_position` | Tells where along the route a given timing point sits. |
| [GAME 800CA18C](../GAME/func_800CA18C.c) | `race_get_final_split_number` | Hands back the number of the last timing point of the stage, the one that counts as the finish. |
| [GAME 800CA19C](../GAME/func_800CA19C.c) | `race_get_first_lane_car` | On a head-to-head stage, tells which of the two cars starts from the stage's normal start line; the other takes the second lane. |
| [GAME 800CA1AC](../GAME/func_800CA1AC.c) | `race_get_start_position` | Gives the place on the ground where a car starts: its own grid slot when there are rivals, otherwise the stage's start or the second lane of a head-to-head. |
| [GAME 800CA2E8](../GAME/func_800CA2E8.c) | `race_get_best_progress` | Tells the furthest a car has got along the route, ignoring any driving backwards. |
| [GAME 800CA30C](../GAME/func_800CA30C.c) | `race_check_car_finished` | Marks a car as finished once it has reached the target lap and timing point, except in duels won by a time gap, which have no fixed end. |
| [GAME 800CB580](../GAME/func_800CB580.c) | `race_load_rival_time_table` | Picks the rival drivers' time table for the chosen difficulty out of the three that come with the stage, and keeps only that one in memory. |
| [GAME 800CB69C](../GAME/func_800CB69C.c) | `race_generate_rival_times` | Invents the stage times of the computer rally drivers, from the stage's time table, the weather and some luck; a restart gets the same times again. |
| [GAME 800CB7D8](../GAME/func_800CB7D8.c) | `race_insert_split_time` | Files a driver's time at a timing point and moves the slower drivers down one place in that point's ranking. |
| [GAME 800CB964](../GAME/func_800CB964.c) | `race_build_time_table_path` | Builds the disc file name of a stage's rival time table; nothing calls it, so it looks like a leftover from development. |
| [GAME 800CBB24](../GAME/func_800CBB24.c) | `race_score_drivers_for_conditions` | Gives each of the 16 drivers a score for the stage: a base value plus their dry and wet skill, weighed by how much of the route is dry or wet. |
| [GAME 800CBD20](../GAME/func_800CBD20.c) | `race_rank_rival_drivers` | Adds a random amount of luck to every driver's score, within that driver's own limits, and sorts them to decide the finishing order of the stage. |
| [GAME 800CBE0C](../GAME/func_800CBE0C.c) | `race_assign_times_to_drivers` | Hands the generated times to the drivers so the best placed gets the fastest time, then fills in who stood where at every earlier timing point. |
| [GAME 800CBF8C](../GAME/func_800CBF8C.c) | `race_split_sections_by_weather` | Works out how much of each timed section lies before, during and after the stretch where the weather changes. |
| [GAME 800CC1C8](../GAME/func_800CC1C8.c) | `race_blend_dry_wet_split_times` | Works out each rival's time for every section by mixing the stage's dry and wet times according to the weather there. |
| [GAME 800CC44C](../GAME/func_800CC44C.c) | `race_randomise_rival_split_times` | Makes the rivals' section times vary a little at random, with bigger swings on the first difficulty setting and smaller ones on the third. |
| [GAME 800CC6B8](../GAME/func_800CC6B8.c) | `race_get_player_competitor_number` | Turns a player number into that player's place in the list of 16 rally competitors, used to file times and look up standings. |
| [GAME 800CC6D0](../GAME/func_800CC6D0.c) | `race_get_time_table_end` | Gives the first free spot in memory after the rival time table, where the next stage data can be put. |
| [GAME 800CC6E0](../GAME/func_800CC6E0.c) | `race_clear_split_recording_flags` | Clears the marks saying the two drivers on the stage have finished, so their split times are recorded again. |
| [GAME 800CC708](../GAME/func_800CC708.c) | `race_setup_competitors` | Sets how many of the 16 competitors are computer drivers and gives the players the last numbers in the list, 15 downwards. |
| [GAME 800CC7A0](../GAME/func_800CC7A0.c) | `race_has_rally_rival_times` | Tells whether this stage has a loaded table of rival rally times, so the race screen knows if it can show real positions and times to beat. |
| [GAME 800CC7B0](../GAME/func_800CC7B0.c) | `race_get_player_position_at_split` | Gives a player's place in the rally standings at a chosen timing point of the stage. |
| [GAME 800CC7D8](../GAME/func_800CC7D8.c) | `race_get_player_stage_position` | Gives a player's place in the standings at the finish of the stage. |
| [GAME 800CC824](../GAME/func_800CC824.c) | `race_get_competitor_at_split` | Tells which competitor holds a given place at a timing point, or says nobody if fewer have a time there yet. |
| [GAME 800CC860](../GAME/func_800CC860.c) | `race_get_stage_finisher` | Tells which competitor holds a given place at the finish of the stage. |
| [GAME 800CC89C](../GAME/func_800CC89C.c) | `race_get_split_time_by_place` | Gives the time set by whoever holds a given place at a timing point, in hundredths of a second. |
| [GAME 800CC8E8](../GAME/func_800CC8E8.c) | `race_get_stage_time_by_place` | Gives the finishing time of whoever holds a given place on the stage, in hundredths of a second, or -1 for a place beyond the sixteenth. |
| [GAME 800CCA08](../GAME/func_800CCA08.c) | `race_record_split_times` | When a driver passes a checkpoint, enters the time into that split's ranking, for each driver on the stage who has not finished yet. |
| [GAME 800CCB20](../GAME/func_800CCB20.c) | `race_add_stage_times_to_overall` | After a stage, adds each competitor's stage time to their running total and re-sorts the overall rally standings. |
| [GAME 800CCB68](../GAME/func_800CCB68.c) | `race_get_split_time_count` | Tells how many competitors already have a time at a given timing point. |
| [GAME 800CCB80](../GAME/func_800CCB80.c) | `race_clear_stage_results` | Wipes the stage standings: all sixteen competitors in plain order with zero times at every timing point. |
| [GAME 800CCC04](../GAME/func_800CCC04.c) | `race_draw_rival_finish_order` | Decides the order in which the computer rivals will finish the stage, from each one's skill for the conditions plus some luck. |
| [GAME 800CCC2C](../GAME/func_800CCC2C.c) | `race_make_rival_split_times` | Makes up the rivals' times at every timing point of the stage and sorts them, before the player drives. |
| [GAME 800CCD08](../GAME/func_800CCD08.c) | `race_sum_rival_split_times` | Adds up the rivals' section times so that each timing point holds the total time since the start. |
| [GAME 800CCDE0](../GAME/func_800CCDE0.c) | `race_record_driver_split` | For one driver, files the time if they have just passed a checkpoint, and marks them as done if they have finished. |
| [GAME 800CCE40](../GAME/func_800CCE40.c) | `race_set_drivers_per_turn` | Lists who drives in each go: everybody at once, or one player per go when players take turns. |
| [GAME 800CCF40](../GAME/func_800CCF40.c) | `race_store_split_time` | Enters the current race time into the standings of the checkpoint the driver has just reached; not used in challenge mode. |
| [GAME 800CCF9C](../GAME/func_800CCF9C.c) | `race_mark_driver_done` | Marks a driver as having finished, so no more of their times are filed. |
| [GAME 800D0E40](../GAME/func_800D0E40.c) | `race_cars_can_collide` | Tells whether cars can bump into each other: always in arcade and challenge, but in rally modes only when two race head to head. |
| [GAME 800E8360](../GAME/func_800E8360.c) | `race_get_leader_split_time` | Gives the time of the first car through the checkpoint this car has just passed, so the screen can show the gap to the leader. |
| [GAME 800E845C](../GAME/func_800E845C.c) | `race_estimate_unfinished_times` | When the race is over, puts the cars still driving into the finishing order and invents a finish time for each from how much of the route it had covered. |
| [GAME 800E8664](../GAME/func_800E8664.c) | `race_record_lap` | When a car completes a lap, works out its lap time and checkpoint times, checks them against the records, and applies the two-driver winning rules. |
| [GAME 800E8AB4](../GAME/func_800E8AB4.c) | `race_update_positions` | Keeps the running order up to date: compares each car with the one in front and swaps them if it has gone further along the route. |
| [GAME 800E8C74](../GAME/func_800E8C74.c) | `race_get_car_position` | Tells which place a car is in right now, counting from 0 for the leader. |
| [GAME 800E8C98](../GAME/func_800E8C98.c) | `race_get_car_at_position` | Tells which car is in a given place at the moment. |
| [GAME 800E8CB0](../GAME/func_800E8CB0.c) | `race_get_lap_time` | Gives the time a car took for a given lap. |
| [GAME 800E8CDC](../GAME/func_800E8CDC.c) | `race_get_lap_split_time` | Gives a checkpoint time from a car's last completed lap, measured from the start of that lap. |
| [GAME 800E8D08](../GAME/func_800E8D08.c) | `race_get_split_time_at` | Gives one car's time at the checkpoint that another car has just reached, so the gap between the two can be shown. |
| [GAME 800E8DBC](../GAME/func_800E8DBC.c) | `race_get_split_position` | Tells in which place a car went through its last checkpoint, 0 for first and -1 if it has not reached one yet. |
| [GAME 800E8DE0](../GAME/func_800E8DE0.c) | `race_get_split_follower` | Tells which car came through the last checkpoint right behind this one, or -1 if none has. |
| [GAME 800E8E04](../GAME/func_800E8E04.c) | `race_has_follower_split` | Tells whether, on this tick, the car right behind has just come through the same checkpoint. |
| [GAME 800E8E28](../GAME/func_800E8E28.c) | `race_get_laps_led` | Tells how many laps a driver has finished in the lead, for the two-driver race won by leading a set number of laps. |
| [GAME 800E8E40](../GAME/func_800E8E40.c) | `race_get_duel_gap_time` | Gives the time, in hundredths, since the leading driver crossed the line, for the two-driver race won by a time gap. |
| [GAME 800E8E50](../GAME/func_800E8E50.c) | `race_get_duel_gap_leader` | Tells which driver crossed the line first and so started the time gap in a two-driver race. |
| [GAME 800E8E60](../GAME/func_800E8E60.c) | `race_is_duel_gap_running` | Tells whether the time gap clock is running: the leader has crossed the line and the other driver has not yet. |
| [GAME 800E8E70](../GAME/func_800E8E70.c) | `race_is_duel_decided` | Tells whether a two-driver race has been won early, by the time gap or by laps led. |
| [GAME 800E8E80](../GAME/func_800E8E80.c) | `race_has_personal_best_lap` | Tells whether a player beat their own best lap during this arcade race. |
| [GAME 800E8E98](../GAME/func_800E8E98.c) | `race_has_lap_record` | Tells whether anyone broke the lap record during this arcade race. |
| [GAME 800E8EA8](../GAME/func_800E8EA8.c) | `race_is_new_lap_record` | Tells whether the lap a car has just completed broke the lap record, so the screen can announce it. |
| [GAME 800E8ECC](../GAME/func_800E8ECC.c) | `race_get_current_lap_time` | Gives the time since a car last crossed the line, stopping at 59:59.99. |
| [GAME 800E8F18](../GAME/func_800E8F18.c) | `race_is_new_best_lap` | Tells whether the lap just completed is a new best, so that the ghost car can be replaced with it. |
| [GAME 800E8F3C](../GAME/func_800E8F3C.c) | `race_get_finisher_at_place` | Tells which car finished in a given place, counting from 0, or minus one for a place that does not exist. |
| [GAME 800E8F64](../GAME/func_800E8F64.c) | `race_get_finish_place` | Tells in which place a car finished, counting from 0 for the winner. |
| [GAME 800E8F7C](../GAME/func_800E8F7C.c) | `race_get_finisher_count` | Tells how many cars have finished so far. |
| [GAME 800E8F8C](../GAME/func_800E8F8C.c) | `race_add_result_to_arcade_standings` | Adds this race's finishing order and times to the running standings of an arcade championship: points, wins and total time. |
| [GAME 800E8FB8](../GAME/func_800E8FB8.c) | `race_retire_car_after_collision` | In a two-car special stage, takes a car out of the race and gives it a finish time three minutes later than the current clock. Used on the car lying behind when the two collide. |
| GAME 800E9050 | `race_order_data` | Not code: the start of the table that holds the running order of the race, the order at each timing point and lap, and the finishing order. |
| [GAME 800E9C38](../GAME/func_800E9C38.c) | `race_note_car_progress_time` | Notes the clock time at which a car reached the newest section of the route, so that cars level on distance can be ranked by who got there first. |
| [GAME 800E9C60](../GAME/func_800E9C60.c) | `race_check_time_gap_win` | In a two-driver race won by opening a time gap, ends the race as soon as the driver behind is later than the chosen number of seconds. |
| [GAME 800F6A7C](../GAME/func_800F6A7C.c) | `race_find_place_of_car` | Finds in which place a given car finished, counting from 0, or minus one if it is not in the finishing order. |
| [GAME 800F8968](../GAME/func_800F8968.c) | `race_is_human_left_in_knockout` | Tells whether any human player is still in the knockout tournament this round, either with a match to play or with a match already won. |
| [GAME 800F8C2C](../GAME/func_800F8C2C.c) | `race_setup_knockout_players` | Prepares the next knockout match: two views if both drivers are human, otherwise one, and gives each car its controller or none. |
| [GAME 800F8E80](../GAME/func_800F8E80.c) | `race_get_knockout_driver_name` | Gives the full name of the first or second driver of a knockout match, human or computer. |
| [GAME 800F8FA8](../GAME/func_800F8FA8.c) | `race_get_knockout_short_name` | Gives the name of the first or second driver of a knockout match, using a very short form for computer drivers. |
| [GAME 800F90D0](../GAME/func_800F90D0.c) | `race_format_knockout_time` | Writes the time of one driver in a knockout match as minutes, seconds and hundredths, optionally making the figures run up from zero to the final time. |
| [GAME 800FBDF8](../GAME/func_800FBDF8.c) | `race_is_knockout_winner_human` | Tells whether a knockout match was won by a human player. |
| [GAME 800FBE94](../GAME/func_800FBE94.c) | `race_get_knockout_match_driver` | Gives the first or second driver of the knockout match being played now. |
| [GAME 800FBF94](../GAME/func_800FBF94.c) | `race_reset_knockout_screen` | Puts the knockout tournament screen back to its first step. |
| [GAME 800FBFA0](../GAME/func_800FBFA0.c) | `race_get_knockout_match` | Gives the record of the knockout match being played now: its two drivers, their times and the winner. |
| [GAME 800FC07C](../GAME/func_800FC07C.c) | `race_is_knockout_side_human` | Tells whether the first or second driver of a knockout match is a human player; an empty place counts as no. |
| [GAME 800FC0D8](../GAME/func_800FC0D8.c) | `race_get_knockout_side_of_car` | Tells which of the two drivers in a knockout match belongs to a given car, putting the human player in the first car. |
| [GAME 800FC15C](../GAME/func_800FC15C.c) | `race_start_knockout_match` | After the screen has faded out, sends every player from the knockout screen into the next match and sets the screen's step for their return. |
| [GAME 800FC208](../GAME/func_800FC208.c) | `race_exit_knockout` | After the screen has faded out, marks the knockout tournament as over and takes all players out of the race program. |
| [GAME 800FC2A4](../GAME/func_800FC2A4.c) | `race_has_knockout_bye` | Tells whether a knockout match has an empty place, so the other driver goes through without racing. |
| [GAME 800FC620](../GAME/func_800FC620.c) | `race_place_starting_grid` | Works out where the cars line up: in races with rivals, two columns 8 metres apart with a new car every 5 metres; in head-to-head stages, who takes which of the two lanes, drawn at random or kept from before. |
| [GAME 800FC9A4](../GAME/func_800FC9A4.c) | `race_count_lap_crossing` | On circuits, adds a lap when a car crosses the start line forwards and takes one away when it goes back over it, never below minus one. |
| [GAME 800FCAA4](../GAME/func_800FCAA4.c) | `race_pass_checkpoint_open_lap` | Second way of counting checkpoints on a circuit: the start line always restarts the count, and the lap counts as completed only if the last checkpoint was the one just before the line. |
| [GAME 800FD580](../GAME/func_800FD580.c) | `race_remove_rival_from_rankings` | Takes the chosen rival's ready-made times out of the ranking at every timing point, so the time it really drives can be entered instead. |
| [GAME 800FD7E4](../GAME/func_800FD7E4.c) | `race_get_head_to_head_driver` | Gives the first or second driver of the pair racing in a given turn of a two-car stage. |
| [GAME 800FD804](../GAME/func_800FD804.c) | `race_get_knockout_planned_times` | Looks up the ready-made finish times of two computer drivers, used to decide a knockout match nobody drives. |
| [GAME 800FD9A4](../GAME/func_800FD9A4.c) | `race_set_head_to_head_match` | Remembers which knockout match is about to be driven, so the rival's hold-back numbers of that match are used. |
| GAME 800FD9B0 | `race_hold_head_to_head_pairs` | Not code but a table: for each turn or match of the two-car stages, the two drivers who race each other, one byte each. |
| [GAME 800FDA4C](../GAME/func_800FDA4C.c) | `race_get_head_to_head_index` | Tells which pair of a two-car stage is on the road: the match number in the knockout, otherwise the turn being played. |
| [SETUP 8005F6C4](../SETUP/func_8005F6C4.c) | `race_forecast_weather` | Makes the weather forecast for the four stages of a rally day: looks at the chances around the real weather, blurred by a random margin of up to 20 points each side, and keeps the likeliest, so it can be wrong. |
| [SETUP 8005F908](../SETUP/func_8005F908.c) | `race_set_stage_temperatures` | Works out the temperature of each of the four stages of a rally day from the country, the weather and the time of day: hottest from noon to four, coldest at night, cooler in bad weather. |
| [SETUP 8005FB64](../SETUP/func_8005FB64.c) | `race_generate_rally_weather` | When a new rally starts, draws by chance the weather at the start and end of every stage, keeping spells of the same weather and limiting sudden jumps, then makes the forecast and the temperatures. |
| [SETUP 80067558](../SETUP/func_80067558.c) | `race_count_stages_until_service` | Tells how many stages the service screen covers: two normally, only one for the special stage, time trial and one rally mode. |
| [SLUS 8001AF50](../SLUS/func_8001AF50.c) | `race_stub_prepare_start` | Does nothing: an empty piece, called while the start of a race is prepared. |
| [SLUS 8001C9A4](../SLUS/func_8001C9A4.c) | `race_save_setup_before_demo` | Remembers the chosen kind of game, difficulty, players, rally, stage, laps and rivals before the self-playing demo replaces them. |
| [SLUS 8001CAC8](../SLUS/func_8001CAC8.c) | `race_get_player_count` | Tells how many human players are taking part, including those waiting for their turn. |
| [SLUS 8001CAE0](../SLUS/func_8001CAE0.c) | `race_get_game_mode` | Tells which kind of game is being played: rally modes, time trial, the knock-out challenge, or the arcade modes. |
| [SLUS 8001CAF8](../SLUS/func_8001CAF8.c) | `race_get_difficulty` | Tells the chosen difficulty: novice, intermediate or expert. |
| [SLUS 8001CB10](../SLUS/func_8001CB10.c) | `race_is_taking_turns` | Says whether the players race one after the other instead of together on a split screen. |
| [SLUS 8001CB6C](../SLUS/func_8001CB6C.c) | `race_get_knockout_computer_level` | Tells how the challenge uses computer drivers: zero for none, otherwise how good they are, from novice to expert. |
| [SLUS 8001CE08](../SLUS/func_8001CE08.c) | `race_is_ghost_enabled` | Tells whether the ghost car option is switched on for time trials. |
| [SLUS 8001CE80](../SLUS/func_8001CE80.c) | `race_is_cheat_on` | Says whether one of the eight bonus cheats is working in this race, for example low gravity or monster truck. |
| [SLUS 8001CE9C](../SLUS/func_8001CE9C.c) | `race_is_cheat_switched_on` | Tells whether one of the bonus cheats is switched on in the menu. |
| [SLUS 8001CEB8](../SLUS/func_8001CEB8.c) | `race_get_active_cheats` | Gives all the bonus cheats working in this race at once; the game uses it to ask whether any is on. |
| [SLUS 8001CEE4](../SLUS/func_8001CEE4.c) | `race_is_catch_up_help_on` | Tells whether the option that helps the car behind is on in two-player races. |
| [SLUS 8001CFF4](../SLUS/func_8001CFF4.c) | `race_set_player_car` | Sets the car a player drives and remembers it in the player's profile as their last car. |
| [SLUS 8001E2B4](../SLUS/func_8001E2B4.c) | `race_get_player_driver_name` | Gives the name of the player in a given starting place, or nothing if no player profile is attached. |
| [SLUS 8001E9C0](../SLUS/func_8001E9C0.c) | `race_set_computer_entry` | Turns a starting place into a computer driver, storing which driver it is and wiping what the place held before. |
| [SLUS 8001EA1C](../SLUS/func_8001EA1C.c) | `race_get_player_car` | Tells which car model a given player has chosen. |
| [SLUS 8001EA9C](../SLUS/func_8001EA9C.c) | `race_get_player_gearbox` | Tells whether a player drives with automatic gears (1) or manual gears (0); a player with no profile counts as automatic. |
| [SLUS 8001EF04](../SLUS/func_8001EF04.c) | `race_get_player_results` | Finds the block holding a player's latest results (stage time, rally result, championship result, best lap); nothing if the player has no profile. |
| [SLUS 8001EFD0](../SLUS/func_8001EFD0.c) | `race_get_start_entry` | Gives access to the record of one starting place: its car, whether a human or a computer driver has it, and which profile. |
| [SLUS 8001F098](../SLUS/func_8001F098.c) | `race_draw_knockout_bracket` | Sets up a new knockout tournament: empties all duels, draws at random who meets whom, and adds computer drivers to fill the free places if they are wanted. |
| [SLUS 8001FAC4](../SLUS/func_8001FAC4.c) | `race_advance_to_next_stage` | After a stage, moves on to the next stage or the next rally, and says no when the rally or championship is over. The closing scene opens only if a player finished in the first six. |
| [SLUS 80020098](../SLUS/func_80020098.c) | `race_get_knockout_pair` | Tells which two drivers meet in the current duel of the knockout tournament. |
| [SLUS 80020210](../SLUS/func_80020210.c) | `race_store_knockout_times` | Writes the two drivers' times into the current knockout duel and marks the faster one as winner; on an exact tie the second driver wins. |
| [SLUS 800204D4](../SLUS/func_800204D4.c) | `race_fill_next_knockout_round` | Moves the winners of the knockout duels into the pairs of the next round, up to the final, with the lower-numbered player first when both are human. |
| [SLUS 80020984](../SLUS/func_80020984.c) | `race_update_type_flags` | Works out a set of yes/no facts about the race from the game mode and the stage: rally, arcade, time trial, special stage, rivals on the road, head to head. |
| [SLUS 80020ED8](../SLUS/func_80020ED8.c) | `race_get_arcade_level` | Tells which of the three arcade groups of races is being played, counting from 0. |
| [SLUS 80020EE8](../SLUS/func_80020EE8.c) | `race_get_arcade_race` | Tells which of the three races inside the arcade group is being played, counting from 0. |
| [SLUS 80020EF8](../SLUS/func_80020EF8.c) | `race_set_arcade_race` | Stores which of the three races of an arcade group is going to be driven and updates the facts about the race. |
| [SLUS 80020F34](../SLUS/func_80020F34.c) | `race_get_lap_count` | Tells how many laps the race has. |
| [SLUS 80020F44](../SLUS/func_80020F44.c) | `race_get_rival_count` | Tells how many computer-driven cars are on the road in an arcade race. |
| [SLUS 80020F54](../SLUS/func_80020F54.c) | `race_get_knockout_rounds` | Tells how many rounds the knockout tournament has, from one (only a final) to four (starting with eight duels). |
| [SLUS 80020F64](../SLUS/func_80020F64.c) | `race_get_knockout_rally` | Tells in which rally the knockout tournament is driven. |
| [SLUS 80020F74](../SLUS/func_80020F74.c) | `race_is_knockout_human_duel` | In the knockout tournament, tells whether both drivers of the current match are real players rather than computer ones. |
| [SLUS 8002100C](../SLUS/func_8002100C.c) | `race_get_knockout_bracket` | Gives access to the knockout tournament board: which round it is, which match, and who meets whom. |
| [SLUS 80021078](../SLUS/func_80021078.c) | `race_advance_arcade_championship` | Moves the arcade championship to its next race and says whether there is one to drive; the third group has no next race here. |
| [SLUS 800210F8](../SLUS/func_800210F8.c) | `race_set_view_count` | Stores how many views of the race are on screen, one or two. |
| [SLUS 80021120](../SLUS/func_80021120.c) | `race_get_view_count` | Tells how many views of the race are on screen at once (one, or two in split screen). |
| [SLUS 80021208](../SLUS/func_80021208.c) | `race_is_against_stage_times` | Tells whether this is a rally or challenge game, where drivers are ranked by their times at each checkpoint. |
| [SLUS 80021220](../SLUS/func_80021220.c) | `race_has_opponents_on_track` | Tells whether other cars drive on the track at the same time: arcade rivals, or the opponent of a head-to-head special stage. |
| [SLUS 80021238](../SLUS/func_80021238.c) | `race_has_stored_records` | Tells whether this kind of game keeps record times: rally, time trial and arcade do, the knockout challenge does not. |
| [SLUS 80021250](../SLUS/func_80021250.c) | `race_is_arcade` | Tells whether this is one of the arcade modes. |
| [SLUS 80021268](../SLUS/func_80021268.c) | `race_is_super_special_stage` | Tells whether this is the special stage at the end of a rally, where two cars run together. |
| [SLUS 80021280](../SLUS/func_80021280.c) | `race_has_rival_cars` | Tells whether this is an arcade race against a group of rival cars on the track. |
| [SLUS 80021298](../SLUS/func_80021298.c) | `race_is_head_to_head_stage` | Tells whether this is a special stage with two cars racing each other, leaving out time trials. |
| [SLUS 800212B0](../SLUS/func_800212B0.c) | `race_is_time_trial` | Tells whether this is a time trial, in rally or arcade. |
| [SLUS 800212C0](../SLUS/func_800212C0.c) | `race_uses_rally_stages` | Tells whether the game is played on rally stages rather than in arcade; used to note stage records. |
| [SLUS 800212D8](../SLUS/func_800212D8.c) | `race_get_rival_driver_name` | Gives the name of a computer-controlled driver, with a separate list for arcade races. |
| [SLUS 80021388](../SLUS/func_80021388.c) | `race_get_rival_short_name` | Gives the very short name of a computer driver, taking it from a different part of the list for each difficulty in arcade races. |
| [SLUS 800215E8](../SLUS/func_800215E8.c) | `race_get_rally_stage_count` | Tells how many stages a rally has: 4, 8 or 10 depending on difficulty, plus one special stage in every second rally. |
| [SLUS 80021634](../SLUS/func_80021634.c) | `race_get_last_stage` | Tells which stage closes a rally: the special stage in every second rally, otherwise the fourth, eighth or tenth depending on difficulty. |
| [SLUS 8002169C](../SLUS/func_8002169C.c) | `race_is_championship_finale` | Tells whether the game is on the extra scene after the last rally of a championship. |
| [SLUS 8002170C](../SLUS/func_8002170C.c) | `race_is_duel_rule_on` | Tells whether the race uses one of the special two-driver winning rules (laps, time gap or laps led). |
| [SLUS 80021724](../SLUS/func_80021724.c) | `race_get_duel_rule` | Tells which winning rule a two-driver race uses: 0 set number of laps, 1 opening a set time gap, 2 leading a set number of laps. |
| [SLUS 80021734](../SLUS/func_80021734.c) | `race_get_laps_to_lead` | Tells how many laps a driver must lead to win a two-driver race with that rule. |
| [SLUS 8002174C](../SLUS/func_8002174C.c) | `race_get_winning_time_gap` | Tells how many seconds ahead a driver must be to win a two-driver race with that rule. |
| [SLUS 80021798](../SLUS/func_80021798.c) | `race_pick_arcade_driver_name` | Works out which name on the list belongs to an arcade rival, so that each difficulty has its own drivers. |
| [SLUS 80022DF0](../SLUS/func_80022DF0.c) | `race_load_record_splits` | When a stage loads, copies the record's checkpoint times to where the race can compare with them, and resets the session's best time to one hour. |
| [SLUS 80022F30](../SLUS/func_80022F30.c) | `race_reset_stage_win_count` | Sets a player's count of stages won in the current rally back to zero, done after the first stage and before that stage is counted. |
| [SLUS 80022F6C](../SLUS/func_80022F6C.c) | `race_count_stage_win` | Adds one to a player's count of stages won in this rally if they finished the stage in first place. |
| [SLUS 80022FCC](../SLUS/func_80022FCC.c) | `race_reset_championship_tally` | Clears a player's championship tally, that is the total time and the number of first, second and third places, before the first rally is added. |
| [SLUS 80023010](../SLUS/func_80023010.c) | `race_add_rally_to_championship_tally` | Adds a finished rally to a player's championship tally: its time to the total and, for the top three, one more first, second or third place. |
| [SLUS 800230D0](../SLUS/func_800230D0.c) | `race_clear_new_record_marks` | Before each new race, clears the marks that say a stage record was just beaten, both each player's own and the shared one. |
| [SLUS 80023160](../SLUS/func_80023160.c) | `race_store_stage_time` | Writes the time a player has just set on a stage into that player's latest results, after refreshing which rally and stage it belongs to. |
| [SLUS 800231A4](../SLUS/func_800231A4.c) | `race_store_rally_result` | Writes a player's final result for the whole rally into the latest results: total time, final place and championship points. |
| [SLUS 80023244](../SLUS/func_80023244.c) | `race_store_championship_result` | Writes a player's final championship place and points into the latest results, and sets the total championship time to zero. |
| [SLUS 800232D8](../SLUS/func_800232D8.c) | `race_store_lap_time` | Writes the time of the lap a player has just completed into that player's latest results, in arcade races. |
| [SLUS 80023324](../SLUS/func_80023324.c) | `race_store_arcade_result` | Writes a player's final result for an arcade series into the latest results: place, points and total time. |
| [SLUS 800233CC](../SLUS/func_800233CC.c) | `race_check_session_best_stage` | Tells whether a player's stage time is the best since the stage was loaded, and if so remembers it as the new one to beat; a new best can become the ghost. |
| [SLUS 80023428](../SLUS/func_80023428.c) | `race_check_session_best_lap` | Tells whether a player's lap is the fastest since the stage was loaded, and if so remembers it as the new one to beat. |
| [SLUS 8002347C](../SLUS/func_8002347C.c) | `race_get_record_split` | Gives the record holder's time at a given checkpoint of the stage or circuit being driven. |
| [SLUS 800236A0](../SLUS/func_800236A0.c) | `race_refresh_record_selection` | Notes which rally and stage, or which arcade group and race, is being driven, so that times are filed under the right heading. |
| [SLUS 80023710](../SLUS/func_80023710.c) | `race_get_player_stage_time_slot` | Finds where a player's latest stage time is kept; gives nothing in modes that have no stage time, such as arcade and knockout. |
| [SLUS 80023768](../SLUS/func_80023768.c) | `race_get_player_rally_result` | Finds a player's latest result for a whole rally; gives nothing outside the two modes that have full rallies. |
| [SLUS 800238E4](../SLUS/func_800238E4.c) | `race_add_arcade_result` | After an arcade race, gives each driver points for the finishing place, counts a win for the first, adds up the times and re-sorts the table; level on points, more wins goes ahead, and if still level the first player does. |
| [SLUS 80023ADC](../SLUS/func_80023ADC.c) | `race_add_rally_points` | At the end of a championship rally, turns the overall order into championship points for the best placed, counts a rally win for the winner and re-sorts the championship; drivers with the same time get the same points. |
| [SLUS 80023C04](../SLUS/func_80023C04.c) | `race_rank_rally_standings` | Works out each competitor's place in the overall rally table from the sorted order; if a human player and a computer driver have the same time, the human goes ahead. |
| [SLUS 80023D44](../SLUS/func_80023D44.c) | `race_rank_championship_standings` | Works out each competitor's place in the championship from the sorted order; level on points, more rally wins goes ahead, and if still level a human goes ahead of a computer driver. |
| [SLUS 80023EBC](../SLUS/func_80023EBC.c) | `race_reset_arcade_standings` | Clears the arcade championship table for its six drivers: points, wins, times and the points of each of the three races. |
| [SLUS 80023F28](../SLUS/func_80023F28.c) | `race_store_arcade_grid_order` | Before each arcade championship race, notes every driver's place in the table so far, which then decides where the car lines up. |
| [SLUS 80023F60](../SLUS/func_80023F60.c) | `race_get_arcade_driver_at_place` | Tells which driver holds a given place in the arcade championship table. |
| [SLUS 80023F78](../SLUS/func_80023F78.c) | `race_get_arcade_place` | Tells which place a driver holds in the arcade championship table, counting from 0. |
| [SLUS 80023F90](../SLUS/func_80023F90.c) | `race_get_arcade_grid_place` | Tells which place in the table a driver had before this arcade race, used to line up the cars. |
| [SLUS 80023FA8](../SLUS/func_80023FA8.c) | `race_get_arcade_points` | Tells how many points a driver has in the arcade championship. |
| [SLUS 80023FC4](../SLUS/func_80023FC4.c) | `race_get_arcade_total_time` | Tells a driver's total time over the arcade championship races driven so far. |
| [SLUS 80023FE0](../SLUS/func_80023FE0.c) | `race_get_arcade_wins` | Tells how many races a driver has won in the arcade championship. |
| [SLUS 80023FF8](../SLUS/func_80023FF8.c) | `race_get_arcade_points_for_place` | Gives the points for a finishing place in an arcade championship race: 6, 4, 3, 2, 1 and 0 for the last. |
| [SLUS 80024058](../SLUS/func_80024058.c) | `race_reset_championship_standings` | Clears the championship table for all 16 competitors: points, points of the last rally and rally wins. |
| [SLUS 80024098](../SLUS/func_80024098.c) | `race_get_championship_driver_at_place` | Tells which competitor holds a given place in the championship. |
| [SLUS 800240B0](../SLUS/func_800240B0.c) | `race_get_championship_place` | Tells which place a competitor holds in the championship, counting from 0. |
| [SLUS 800240C8](../SLUS/func_800240C8.c) | `race_get_championship_points` | Tells how many championship points a competitor has. |
| [SLUS 800240E4](../SLUS/func_800240E4.c) | `race_get_championship_wins` | Tells how many rallies a competitor has won in the championship. |
| [SLUS 800240FC](../SLUS/func_800240FC.c) | `race_set_championship_wins` | Puts back a competitor's number of rally wins when a saved championship is loaded. |
| [SLUS 80024110](../SLUS/func_80024110.c) | `race_take_back_rally_points` | Takes away the championship points given for the last rally, when the player restarts that rally from its last stage. |
| [SLUS 80024150](../SLUS/func_80024150.c) | `race_set_championship_points` | Puts back a competitor's championship points from the saved driver list. |
| [SLUS 8002416C](../SLUS/func_8002416C.c) | `race_rebuild_standings` | Sorts the championship by points and the rally by time from scratch and gives everyone a place again, after the numbers have been put back from the saved driver list. |
| [SLUS 800241D4](../SLUS/func_800241D4.c) | `race_reset_rally_standings` | Clears the overall rally table: every one of the 16 competitors back to zero time. |
| [SLUS 80024208](../SLUS/func_80024208.c) | `race_add_stage_times_to_rally` | Adds each competitor's time on the stage just driven to the rally total, then sorts everyone from fastest to slowest and gives out the places. |
| [SLUS 80024290](../SLUS/func_80024290.c) | `race_get_rally_driver_at_place` | Tells which competitor holds a given place in the overall rally table. |
| [SLUS 800242A8](../SLUS/func_800242A8.c) | `race_get_rally_place` | Tells which place a competitor holds in the overall rally table, counting from 0. |
| [SLUS 800242C0](../SLUS/func_800242C0.c) | `race_get_rally_time_at_place` | Gives the total rally time, in hundredths of a second, of whoever holds a given place. |
| [SLUS 80024300](../SLUS/func_80024300.c) | `race_get_rally_time` | Gives a competitor's total rally time in hundredths of a second. |
| [SLUS 80024334](../SLUS/func_80024334.c) | `race_set_rally_time` | Puts back a competitor's total rally time, given in hundredths of a second, from the saved driver list. |
| [SLUS 80024378](../SLUS/func_80024378.c) | `race_get_last_rally_points` | Tells how many championship points a competitor earned in the rally just finished. |
| [SLUS 80024390](../SLUS/func_80024390.c) | `race_points_for_rally_place` | Gives the championship points for a finishing place in a rally: 12, 8, 6, 4, 2 and 1 for the first six, nothing for the others. |
| [SLUS 800243F0](../SLUS/func_800243F0.c) | `race_time_to_hundredths` | Turns a time in seconds, with its fraction, into a whole number of hundredths of a second, rounded to the nearest. |
| [SLUS 80024418](../SLUS/func_80024418.c) | `race_time_from_hundredths` | Turns a time counted in hundredths of a second into seconds with a fraction, the form used for sums and comparisons. |
| [SLUS 80024480](../SLUS/func_80024480.c) | `race_sort_ranking` | Puts a list of competitors in order by their score or time, highest first or lowest first; it can start from a fresh list or from the order already there. |
