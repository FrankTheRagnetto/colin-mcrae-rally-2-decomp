# Saves

Reading and writing the memory card: championship progress, best times, settings.

| piece | name | what it does |
|---|---|---|
| [BOOT 8005B410](../BOOT/func_8005B410.c) | `save_load_settings_at_boot` | Reads the saved settings from the memory card in the first slot at power-on; if the file is sound it replaces the default options and moves the picture to the saved screen position. |
| [BOOT 8005C38C](../BOOT/func_8005C38C.c) | `save_set_default_settings` | Wipes the options and records and fills in the factory values: all volumes at 100, one player, screen position, the custom camera and empty controller set-ups for two pads. |
| [FRONTEND 8005D4D4](../FRONTEND/func_8005D4D4.c) | `save_list_championships` | Writes one line for each of the four places in the championship file: players' names, kind of game, rally and stage, or the empty text if nothing valid is there. |
| [FRONTEND 8005D794](../FRONTEND/func_8005D794.c) | `save_read_file` | Reads the wanted file from the memory card and chooses what to tell the player: loaded, damaged, no card, not found, or card not formatted. |
| [FRONTEND 8005DC20](../FRONTEND/func_8005DC20.c) | `save_write_file` | Writes a file to the memory card, first asking before replacing an existing one, and offers to format the card if needed. |
| [FRONTEND 8005E074](../FRONTEND/func_8005E074.c) | `save_update_profile_file` | Writes a player's profile over the copy already on the memory card; if that file is not there it does not make a new one but says so. |
| [FRONTEND 8005E3B8](../FRONTEND/func_8005E3B8.c) | `save_read_profile_file` | Reads a player's profile from the chosen memory card and reports whether it worked, was missing, or the card was taken out. |
| [FRONTEND 8005E7B0](../FRONTEND/func_8005E7B0.c) | `save_format_card` | Formats the memory card and tells the player whether it worked, then carries on with saving or gives up. |
| [FRONTEND 8005E968](../FRONTEND/func_8005E968.c) | `save_draw_card_dialog` | Draws the memory card window: a message, a question with two or three answers, or the list of four saved games plus cancel, with the chosen line highlighted. |
| [FRONTEND 8005EF24](../FRONTEND/func_8005EF24.c) | `save_update_card_dialog` | Runs the whole memory card conversation one step at a time: messages, questions, card slot choice, loading, saving, formatting, and noticing when the card is pulled out. |
| [FRONTEND 800603AC](../FRONTEND/func_800603AC.c) | `save_confirm_and_save_file` | Asks the player whether to save, then runs the memory card screen until it is done; tells whether the file was saved. Used for the game's settings and records. |
| [FRONTEND 8006057C](../FRONTEND/func_8006057C.c) | `save_confirm_and_save_profile` | Asks whether to save a player's profile, showing its name and date, then updates it on the memory card; tells whether it worked. |
| [FRONTEND 8006079C](../FRONTEND/func_8006079C.c) | `save_load_named_profile` | Asks which memory card holds a particular player's profile, naming it with its date, then loads it; tells whether it worked. |
| [FRONTEND 80060940](../FRONTEND/func_80060940.c) | `save_load_game_from_slot` | Runs the memory card window for loading a saved championship: checks the card, lists the four saved games, copies the chosen one into memory and tells whether it worked. |
| [FRONTEND 80060AFC](../FRONTEND/func_80060AFC.c) | `save_load_file_window` | Runs the memory card window for loading one file (the settings or a player profile): shows the messages and questions, checks that the file is valid, and tells whether it was loaded. |
| [FRONTEND 80060C94](../FRONTEND/func_80060C94.c) | `save_write_file_window` | Runs the memory card window for saving one file (the settings or a player profile): picks the card, asks before overwriting, writes it, and tells whether it was saved. |
| [FRONTEND 80060E34](../FRONTEND/func_80060E34.c) | `save_get_card_slot` | Tells which memory card slot the last load or save used. |
| [FRONTEND 80061148](../FRONTEND/func_80061148.c) | `save_clear_unlocks_changed` | Clears the note saying that something new was unlocked, once the settings have been offered for saving. |
| [FRONTEND 80061154](../FRONTEND/func_80061154.c) | `save_has_unlocks_changed` | Tells whether something new was unlocked in the last race, so that the game offers to save it. |
| [FRONTEND 80061418](../FRONTEND/func_80061418.c) | `save_toggle_secret_name` | Flips one secret unlock when its special player name is typed, and tells whether it is now on. |
| [FRONTEND 8006150C](../FRONTEND/func_8006150C.c) | `save_reset_all_profiles` | Wipes the four driver profiles, all starting places and what is known about the memory cards, giving each profile its default values, including a birthday of 1 January 1976. |
| [FRONTEND 80061738](../FRONTEND/func_80061738.c) | `save_set_player_name` | Stores the three-letter name a player is typing. For a saved profile it also draws two new random numbers that help tell it from others with the same name. |
| [FRONTEND 80061AE0](../FRONTEND/func_80061AE0.c) | `save_decode_profile_filename` | Turns the seven coded letters at the end of a memory card file name back into the driver's name, birthday and identity numbers, so the list can be shown without opening each file. |
| [FRONTEND 80061D14](../FRONTEND/func_80061D14.c) | `save_encode_profile_filename` | Packs a driver's name, birthday and identity numbers into seven letters that end the memory card file name, so each profile gets its own file. |
| [FRONTEND 80061F10](../FRONTEND/func_80061F10.c) | `save_poll_memory_cards` | Watches both memory card slots while the profile list is open: reads a newly seen card, then checks the two slots in turn and starts again when a card is put in or pulled out. |
| [FRONTEND 800620BC](../FRONTEND/func_800620BC.c) | `save_write_new_profile` | Saves a driver profile to the memory card, after stamping it with check numbers and a title with name and birthday. It lets the player choose the card and remembers which one was used. |
| [FRONTEND 80062298](../FRONTEND/func_80062298.c) | `save_store_player_profile` | Saves a player's profile to the memory card if it has changes and is not a guest's, then notes that it is up to date. |
| [FRONTEND 80062370](../FRONTEND/func_80062370.c) | `save_update_profile` | Writes a driver profile again to the memory card it came from, for example after a race, with fresh check numbers. |
| [FRONTEND 8006251C](../FRONTEND/func_8006251C.c) | `save_load_profile_from_list` | Loads the driver profile picked from the memory card list and gives it to a player, reusing the copy in memory if that driver is already there. The player starts with no points and no time. |
| [FRONTEND 80062A6C](../FRONTEND/func_80062A6C.c) | `save_load_profile_for_driver` | Loads the profile of one particular driver from a memory card, needed when a saved championship is resumed, and gives it to that player. |
| [FRONTEND 80062FAC](../FRONTEND/func_80062FAC.c) | `save_use_profile_in_memory` | When a saved championship is resumed, looks whether a driver's profile is already in memory and, if so, gives it to the player without asking for the memory card. |
| [FRONTEND 80063120](../FRONTEND/func_80063120.c) | `save_list_card_profiles` | Reads the contents of one memory card and lists the driver profiles of this game found on it, with the free space left. |
| [FRONTEND 800632D4](../FRONTEND/func_800632D4.c) | `save_assign_profile_slot` | Gives a player one of the four profile places in memory: the one asked for, or a free one, or else the least used, or the oldest if all were used equally. |
| [FRONTEND 80063660](../FRONTEND/func_80063660.c) | `save_get_best_rally_result` | Tells the best result a driver has in one of the eight rallies at one difficulty, from nothing up to first place, for the driver's record page. |
| [FRONTEND 800638E0](../FRONTEND/func_800638E0.c) | `save_reset_player_profile` | Wipes a player's profile and gives it its starting values: automatic gears on, a default date of 1 January 1976, the standard adjustable camera and nothing left to save. |
| [FRONTEND 80063C48](../FRONTEND/func_80063C48.c) | `save_count_free_profiles` | Counts the player profiles that are in memory but not taken by anyone in the current game, so the menu can offer them. |
| [FRONTEND 80063D18](../FRONTEND/func_80063D18.c) | `save_find_free_profile` | Turns the chosen line of the player menu into the profile it stands for: the n-th profile in memory that nobody is using. |
| [FRONTEND 80063DF0](../FRONTEND/func_80063DF0.c) | `save_get_free_profile_name` | Gives the name of the n-th profile in memory that nobody is using, to write it on the player menu. |
| [FRONTEND 80063ED0](../FRONTEND/func_80063ED0.c) | `save_count_profile_use` | When a race is about to start, adds one to a use counter in each player's profile (up to 255); the least used profile is the first to be replaced when room is needed. |
| [FRONTEND 80063F98](../FRONTEND/func_80063F98.c) | `save_set_player_typed_name` | Stores the name a player is typing in their profile and marks the profile as needing to be saved. |
| [FRONTEND 80064028](../FRONTEND/func_80064028.c) | `save_reset_player_camera` | Gives a player's saved settings the standard adjustable chase camera: 1.5 high, 6.5 behind, slight tilt, medium follow speed. |
| [FRONTEND 80064078](../FRONTEND/func_80064078.c) | `save_copy_shared_camera_to_player` | Gives a player the adjustable chase camera kept in the general settings, instead of one of their own; used for a guest player. |
| [FRONTEND 800640C4](../FRONTEND/func_800640C4.c) | `save_set_player_auto_gears` | Stores whether a player wants automatic gears, in their profile or in the knockout player list, and marks it as needing to be saved. |
| [FRONTEND 800641D0](../FRONTEND/func_800641D0.c) | `save_get_card_profile_count` | Tells how many saved player profiles were found on one of the two memory cards. |
| [FRONTEND 800641EC](../FRONTEND/func_800641EC.c) | `save_get_card_free_blocks` | Tells how many blocks were free on a memory card when it was read; the two load screens ask for it but ignore the answer. |
| [FRONTEND 80064208](../FRONTEND/func_80064208.c) | `save_get_card_profile_entry` | Finds one line of the list of saved profiles on a memory card: the player's three-letter name and date. |
| [FRONTEND 8006423C](../FRONTEND/func_8006423C.c) | `save_store_profiles_after_race` | Back in the menus after a race, saves to memory card every profile that gained something new, then the general settings if they need saving. |
| [FRONTEND 80064300](../FRONTEND/func_80064300.c) | `save_update_player_profile` | Saves one player's profile to the memory card and, if it worked, marks it as saved. |
| [FRONTEND 80064394](../FRONTEND/func_80064394.c) | `save_detach_player_profile` | Frees one player's place: no profile is attached to it any more and it no longer counts as a human player. |
| [FRONTEND 800643DC](../FRONTEND/func_800643DC.c) | `save_detach_used_profiles` | On return from a race, frees every starting place that has a profile attached, so that players choose again. |
| [FRONTEND 8006442C](../FRONTEND/func_8006442C.c) | `save_detach_all_profiles` | Frees all sixteen starting places at once: no profiles attached and no human players. |
| [FRONTEND 80064468](../FRONTEND/func_80064468.c) | `save_set_profile_date` | Stores the day, month and year entered by a player in their profile; most likely the date of birth. |
| [FRONTEND 80064554](../FRONTEND/func_80064554.c) | `save_is_card_profile_in_use` | Tells whether a profile listed on a memory card is already being used by a player, so it cannot be loaded twice. |
| [FRONTEND 80064658](../FRONTEND/func_80064658.c) | `save_request_card_check` | Makes the game check both memory cards again from the beginning. |
| [FRONTEND 80064694](../FRONTEND/func_80064694.c) | `save_get_card_state` | Tells how far the check of a memory card has got: still checking, read, or not usable. |
| [FRONTEND 800646B0](../FRONTEND/func_800646B0.c) | `save_get_championship_trophy` | Tells the best trophy a player has won in the championship at one difficulty: none, third, second or first place. |
| [FRONTEND 80064770](../FRONTEND/func_80064770.c) | `save_get_arcade_trophy` | Tells the best trophy a player has won in one arcade group at one difficulty; the easiest difficulty has only one group. |
| [FRONTEND 8006486C](../FRONTEND/func_8006486C.c) | `save_check_secret_name` | Compares the name just typed with the fifteen secret names; if one matches, switches its bonus on, or off if it was already on. |
| [FRONTEND 80064970](../FRONTEND/func_80064970.c) | `save_is_profile_file_valid` | Checks that a player profile read from the memory card is whole: right signature, right size and matching check numbers at both ends. |
| [FRONTEND 80082D00](../FRONTEND/func_80082D00.c) | `save_load_settings` | Loads the game settings from the memory card and, if that worked, applies them at once: screen position, effects volume and music volume. |
| [FRONTEND 80082E44](../FRONTEND/func_80082E44.c) | `save_write_settings` | Saves the game settings, records and unlocks to the memory card when the player asks, stamped with a check code so that a damaged file can be recognised. |
| [FRONTEND 80082FAC](../FRONTEND/func_80082FAC.c) | `save_autosave_settings` | Saves the game settings file by itself on the way back to the menus, after something new has been unlocked. |
| [FRONTEND 80084258](../FRONTEND/func_80084258.c) | `save_open_driver_load_page` | Opens the page for loading a saved driver: picks the memory card slot for this player, silences the menu sound, remembers the cursor and starts with nothing selected. |
| [FRONTEND 8008431C](../FRONTEND/func_8008431C.c) | `save_close_driver_load_page` | When the page for loading a saved driver closes, goes back to the first memory card slot and turns the menu sound on again. |
| [FRONTEND 800855A0](../FRONTEND/func_800855A0.c) | `save_load_profile_for_editing` | Loads the driver picked from the memory card list when the player is only managing profiles, then opens that driver's own page; an empty place just makes an error sound. |
| [FRONTEND 80086144](../FRONTEND/func_80086144.c) | `save_continue_saved_championship` | Loads a saved championship from the memory card and, if that worked, leaves the menus to carry on with it. |
| [FRONTEND 80086248](../FRONTEND/func_80086248.c) | `save_store_first_player_profile` | Saves the first player's profile to the memory card when that line of the profile menu is confirmed. |
| [FRONTEND 800862F8](../FRONTEND/func_800862F8.c) | `save_check_settings_file` | Checks that a settings file read from the memory card is really one of this game's and is not damaged. |
| [FRONTEND 8008E70C](../FRONTEND/func_8008E70C.c) | `save_load_championship` | Reads a championship in progress from the memory card and puts it all back: players, cars and their damage, set-ups, points, weather, rally and stage reached. It also reopens the rallies already unlocked. |
| [GAME 80069820](../GAME/func_80069820.c) | `save_award_race_unlocks` | After a race, gives each player what they have earned: trophies for the top three, new rallies and difficulty levels, bonus cars and bonus cheats; notes what is new so the results screen can announce it. |
| [SETUP 8005C4A8](../SETUP/func_8005C4A8.c) | `save_build_slot_labels` | After the memory card file is read, checks its four saved championships and writes a line for each: players' names, difficulty, rally and stage, or a standard text if the slot holds no valid save. |
| [SETUP 8005C768](../SETUP/func_8005C768.c) | `save_read_card_file` | Reads the saved-game file from the memory card and decides what follows: show the four slots, offer to format, or show the message for no card, no room or a failed read. |
| [SETUP 8005CBF4](../SETUP/func_8005CBF4.c) | `save_write_card_file` | Writes the saved game to the memory card. If the file is already there and nobody has agreed yet, it first asks; a card that is not formatted leads to the format question, other problems to a message. |
| [SETUP 8005D048](../SETUP/func_8005D048.c) | `save_rewrite_existing_file` | Writes the saved data back only if its file is already on the memory card; if the card is missing, unformatted or lacks the file, it shows a message and goes back to the card choice. |
| [SETUP 8005D38C](../SETUP/func_8005D38C.c) | `save_reload_existing_file` | Reads the saved data again from a file that must already be on the memory card, checks it if a checker is given, and copies it into memory; otherwise shows a message. |
| [SETUP 8005D784](../SETUP/func_8005D784.c) | `save_format_card_in_service` | Formats the memory card and shows whether it worked, or that there is no card. |
| [SETUP 8005D93C](../SETUP/func_8005D93C.c) | `save_draw_service_card_dialog` | Draws the memory card window: the frame, the message, and the two or three answers or the list of four save slots, with the chosen line in a different colour. |
| [SETUP 8005DEF4](../SETUP/func_8005DEF4.c) | `save_update_service_card_dialog` | Runs the memory card window one step at a time: reads up, down and confirm, moves the choice, and goes from choosing a card to reading, choosing a slot, agreeing to overwrite, writing, formatting or giving up. |
| [SETUP 8005F37C](../SETUP/func_8005F37C.c) | `save_run_progress_screen` | Opens the memory card window from the service area, keeps it on screen until the player has saved or given up, and tells whether the save worked. |
| [SETUP 8006F24C](../SETUP/func_8006F24C.c) | `save_store_rally_from_service` | Starts saving the rally in progress when the save choice of the service area is carried out. |
| [SETUP 80074274](../SETUP/func_80074274.c) | `save_write_championship` | Collects everything about the championship in progress (mode, players, results, car damage, set-ups, weather, current stage) and opens the memory card screen to save it. |
| [SLUS 8001C5A8](../SLUS/func_8001C5A8.c) | `save_reset_records` | Fills every record table with its starting values: one hour for rally totals, eight minutes for stages, four minutes for super special stages and arcade. |
| [SLUS 8001CB84](../SLUS/func_8001CB84.c) | `save_get_unlock_progress` | Hands back the notes on what the players have unlocked so far: rallies, stages, difficulty levels and arcade steps. |
| [SLUS 8001CB90](../SLUS/func_8001CB90.c) | `save_get_records_table` | Hands back the table of best times, with the names of who set them. |
| [SLUS 8001CB9C](../SLUS/func_8001CB9C.c) | `save_mark_unlocks_changed` | Notes that something new has been unlocked, so the menus know there is something to deal with when the player returns. |
| [SLUS 8001CDC0](../SLUS/func_8001CDC0.c) | `save_get_settings_block` | Hands back the whole block of saved settings, records and unlocks, so that it can be read from or written to the memory card. |
| [SLUS 8001CE20](../SLUS/func_8001CE20.c) | `save_is_cheat_unlocked` | Tells whether one of the eight bonus cheats has been won. |
| [SLUS 8001CE38](../SLUS/func_8001CE38.c) | `save_set_cheat_unlocked` | Opens or closes one of the eight bonus cheats in the saved settings; the game only uses it to open one after a won rally. |
| [SLUS 8001CEC8](../SLUS/func_8001CEC8.c) | `save_is_secret_name_active` | Says whether one of the secret unlocks, switched on by typing a special player name, is active. |
| [SLUS 8001CEFC](../SLUS/func_8001CEFC.c) | `save_get_total_driving_time` | Gives the total time ever spent driving, and optionally where it is kept so that the caller can add to it. |
| [SLUS 8001D108](../SLUS/func_8001D108.c) | `save_set_player_camera_view` | Remembers a player's favourite camera view. For a guest or in the knock-out challenge it also becomes the view that new drivers start with. |
| [SLUS 8001D220](../SLUS/func_8001D220.c) | `save_read_player_custom_camera` | Copies out a player's saved adjustable chase camera: its position, tilt and follow speed. |
| [SLUS 8001D478](../SLUS/func_8001D478.c) | `save_copy_standings_to_entries` | Before a championship is saved, copies each competitor's championship points and total rally time into the list of starting places. |
| [SLUS 8001D5A8](../SLUS/func_8001D5A8.c) | `save_is_car_available` | Tells whether a player may use a car: because they have won it, or, if secret names are allowed to count, because one of those opens it. |
| [SLUS 8001D718](../SLUS/func_8001D718.c) | `save_count_new_car` | Adds one to the player's count of cars won since their profile was loaded. |
| [SLUS 8001D788](../SLUS/func_8001D788.c) | `save_count_new_trophy` | Adds one to the player's count of better trophies won since their profile was loaded. |
| [SLUS 8001D7F8](../SLUS/func_8001D7F8.c) | `save_count_new_record` | Adds one to the player's count of records broken since their profile was loaded. |
| [SLUS 8001D868](../SLUS/func_8001D868.c) | `save_give_car_to_player` | Adds a car to those a player owns and says whether it was really new. |
| [SLUS 8001D948](../SLUS/func_8001D948.c) | `save_set_championship_trophy` | Stores a player's championship trophy for the present difficulty, if it is better than the one they had. |
| [SLUS 8001DAA0](../SLUS/func_8001DAA0.c) | `save_set_rally_trophy` | Stores a player's trophy for one of the eight rallies at the present difficulty, if it is better than the one they had. |
| [SLUS 8001E0E8](../SLUS/func_8001E0E8.c) | `save_set_arcade_trophy` | Stores a player's arcade championship trophy for the present group and difficulty, if it is better than the one they had. |
| [SLUS 8001E36C](../SLUS/func_8001E36C.c) | `save_get_player_typed_name` | Gives the full name a player typed for their profile, or nothing if they have no profile. |
| [SLUS 8001E3D4](../SLUS/func_8001E3D4.c) | `save_is_player_guest` | Tells whether a player is a guest whose progress is not kept; everyone counts as a guest in the knock-out challenge. |
| [SLUS 8001E454](../SLUS/func_8001E454.c) | `save_set_player_race_display` | Stores what a player wants to see over the race: times, clock, speedometer, progress and co-driver signs. |
| [SLUS 8001E524](../SLUS/func_8001E524.c) | `save_get_player_race_display` | Finds a player's choices of what to show over the race, or nothing if they have no profile. |
| [SLUS 8001E5DC](../SLUS/func_8001E5DC.c) | `save_set_player_camera_record` | Stores a whole set of adjustable chase camera values for a player and marks the profile as changed. |
| [SLUS 8001E70C](../SLUS/func_8001E70C.c) | `save_get_player_custom_camera` | Finds a player's saved adjustable chase camera, or nothing if they have no profile. |
| [SLUS 8001E7C4](../SLUS/func_8001E7C4.c) | `save_store_player_custom_camera` | Saves the chase camera a player has just adjusted: its height, distance, tilt and follow speed, always centred behind the car. |
| [SLUS 8001EC38](../SLUS/func_8001EC38.c) | `save_get_player_profile` | Finds the saved profile of the player in a given starting place, or nothing if that player has none. |
| [SLUS 8001EC9C](../SLUS/func_8001EC9C.c) | `save_mark_profile_changed` | Flags a player's profile as changed, done each time a record, a setting or a running tally in it is updated. |
| [SLUS 8001ED44](../SLUS/func_8001ED44.c) | `save_is_profile_changed` | Says whether a player's profile has changes that are not on the memory card yet. |
| [SLUS 8001EDF0](../SLUS/func_8001EDF0.c) | `save_get_profile_date` | Gives the day, month and year kept in a player's profile, most likely the date of birth; without a profile it answers 69 for all three. |
| [SLUS 8001EF68](../SLUS/func_8001EF68.c) | `save_get_player_records` | Finds the personal record book inside a player's profile; nothing if the player has no profile. |
| [SLUS 8001EFEC](../SLUS/func_8001EFEC.c) | `save_has_all_silver_trophies` | Says whether every trophy in a player's profile is exactly the second-place one: championship, arcade and rallies at all difficulties. A first-place trophy does not count. |
| [SLUS 800217F8](../SLUS/func_800217F8.c) | `save_reset_new_records` | Before a new rally or race, notes the players, game type and difficulty, and clears all the marks saying who has broken a record. |
| [SLUS 800218BC](../SLUS/func_800218BC.c) | `save_note_new_records` | After a stage or race, adds the records just broken to a running list, one mark per stage, arcade race or rally, for each player and for the overall record table. |
| [SLUS 80021AAC](../SLUS/func_80021AAC.c) | `save_count_new_records` | When a rally or race session ends, counts the records each player has broken, adds them to the player's own tally and marks the overall record table as changed. |
| [SLUS 80021D10](../SLUS/func_80021D10.c) | `save_store_best_stage_time` | Stores a player's stage time in their own record book if it is their fastest there, with the car and type of gears used. |
| [SLUS 80021E6C](../SLUS/func_80021E6C.c) | `save_store_best_rally` | Stores a player's rally result in their own record book if it is their best there: a better place wins, and with equal places the lower total time. |
| [SLUS 80021FF4](../SLUS/func_80021FF4.c) | `save_store_best_championship` | Stores a player's championship result in their own record book if it is their best at that difficulty: a better place wins, then more points. |
| [SLUS 8002215C](../SLUS/func_8002215C.c) | `save_store_best_lap` | Stores a player's lap time in their own record book if it is their fastest in that arcade race. |
| [SLUS 800222A4](../SLUS/func_800222A4.c) | `save_store_best_arcade_result` | Stores a player's arcade championship result in their own record book if it is their best: a better place wins, then more points. |
| [SLUS 80022434](../SLUS/func_80022434.c) | `save_store_stage_record` | If a stage time beats the overall record, stores it in the record table with the driver's name, car, type of gears and the times at each timing point. |
| [SLUS 800225DC](../SLUS/func_800225DC.c) | `save_insert_rally_record` | Puts a player's finished rally into the top five of that country and difficulty if it is good enough (better place first, then shorter time), moving the others down. |
| [SLUS 800227EC](../SLUS/func_800227EC.c) | `save_insert_championship_record` | Puts a player's finished championship into the top five of that difficulty, moving the others down; at equal place it favours the one with fewer points, which looks like a slip. |
| [SLUS 80022A00](../SLUS/func_80022A00.c) | `save_store_arcade_lap_record` | When an arcade lap beats the lap record of that circuit, stores the new time, its checkpoint times and the driver's name, car and gearbox. |
| [SLUS 80022BDC](../SLUS/func_80022BDC.c) | `save_insert_arcade_record` | Puts a player's finished arcade series into the top five of that race group and difficulty, moving the others down; at equal place it favours fewer points, which looks like a slip. |
| [SLUS 80023078](../SLUS/func_80023078.c) | `save_get_arcade_lap_record` | Gives the record lap time of the arcade circuit being raced, used on the race screen as the time to beat. |
| [SLUS 80023498](../SLUS/func_80023498.c) | `save_copy_rally_record` | Copies one line of the best rally results over another, used to move lines down when a new one is inserted. |
| [SLUS 80023538](../SLUS/func_80023538.c) | `save_copy_championship_record` | Copies one line of the best championship results over another, used to move lines down when a new one is inserted. |
| [SLUS 800235FC](../SLUS/func_800235FC.c) | `save_copy_arcade_record` | Copies one line of the best arcade series results over another, used to move lines down when a new one is inserted. |
| [SLUS 800237AC](../SLUS/func_800237AC.c) | `save_copy_stage_time` | Copies one stage time into a player's personal best. |
| [SLUS 800237B8](../SLUS/func_800237B8.c) | `save_copy_rally_result` | Copies a whole rally result (place, points, stages won, time) into a player's personal best. |
| [SLUS 80023828](../SLUS/func_80023828.c) | `save_copy_championship_result` | Copies a championship result (place, points, total time) into a player's personal best. |
| [SLUS 80023880](../SLUS/func_80023880.c) | `save_copy_arcade_result` | Copies an arcade series result (place, points, time) into a player's personal best. |
| [SLUS 800238D8](../SLUS/func_800238D8.c) | `save_copy_lap_time` | Copies one lap time into a player's personal best. |
| [SLUS 8003EB58](../SLUS/func_8003EB58.c) | `save_convert_title_letter` | Turns one ordinary letter, digit or sign into the wide Japanese-style character code that the console's own memory card screen needs for a save's title. |
| [SLUS 8003EC68](../SLUS/func_8003EC68.c) | `save_check_card` | Checks whether a memory card is in the slot and ready, accepts a freshly inserted one, and remembers whether it is formatted. |
| [SLUS 8003EDB4](../SLUS/func_8003EDB4.c) | `save_write_card_data` | Writes game data to a file on the memory card, first creating the file with its title and icon if it does not exist yet. |
| [SLUS 8003EFDC](../SLUS/func_8003EFDC.c) | `save_init_card_library` | Starts Sony's memory card system once at power-on and gets the picture that will be the icon of every save ready. |
| [SLUS 8003F174](../SLUS/func_8003F174.c) | `save_format_card_slot` | Formats the memory card in a slot, but only if the check says it is not formatted yet. |
| [SLUS 8003F210](../SLUS/func_8003F210.c) | `save_read_card_data` | Reads game data from a file on the memory card, skipping the title and icon at the front. |
| [SLUS 8003F354](../SLUS/func_8003F354.c) | `save_list_card_files` | Lists the names of the files on a memory card, up to fifteen. |
| [SLUS 8003F444](../SLUS/func_8003F444.c) | `save_count_free_blocks` | Counts how many of the fifteen blocks of a memory card are still free. |
| [SLUS 8003F520](../SLUS/func_8003F520.c) | `save_probe_card` | Asks the memory card in a slot for its state, waits for the answer and hands it back as it is, without accepting a new card. |
| [SLUS 8003F5A0](../SLUS/func_8003F5A0.c) | `save_start_card_check` | Starts checking one memory card slot in the background, so the menu keeps moving meanwhile. |
| [SLUS 8003F5EC](../SLUS/func_8003F5EC.c) | `save_poll_card_check` | Looks whether the background check of a memory card slot has finished and, if so, hands over the result. |
| [SLUS 8003F664](../SLUS/func_8003F664.c) | `save_check_file_exists` | Checks whether a named file is on the memory card, by opening and closing it. |
