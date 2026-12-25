# Engine room

Start-up, memory, timing, the plumbing that holds the game together.

| piece | name | what it does |
|---|---|---|
| [BOOT 8005B13C](../BOOT/func_8005B13C.c) | `sys_init_engine_at_boot` | First job at power-on: prepares the drawing system, puts up the legal notice, and creates an empty 3D scene with one viewpoint in it. |
| [BOOT 8005B390](../BOOT/func_8005B390.c) | `sys_boot_state_startup` | Start-up stage that does the real work: it hands over to the piece that prepares the game, plays the films and loads the settings. |
| [BOOT 8005B3B0](../BOOT/func_8005B3B0.c) | `sys_boot_state_wait` | Start-up stage that hands over to the short pause before start-up goes on. |
| [BOOT 8005B3D0](../BOOT/func_8005B3D0.c) | `sys_boot_state_pass` | Start-up stage that hands over to the piece that moves straight on to the next stage. |
| [BOOT 8005B3F0](../BOOT/func_8005B3F0.c) | `sys_boot_state_leave` | Start-up stage that hands over to the piece that tidies up and leaves the start-up program. |
| [BOOT 8005B648](../BOOT/func_8005B648.c) | `sys_run_boot_sequence` | The whole power-on sequence in order: prepare the game and show the legal notice, set default options, play the Codemasters clip and the intro film, read the saved settings, then move to the next stage. |
| [BOOT 8005B730](../BOOT/func_8005B730.c) | `sys_boot_wait_six_turns` | Waits until the current start-up stage has lasted six turns, then asks everyone to move to the next stage. |
| [BOOT 8005B7A8](../BOOT/func_8005B7A8.c) | `sys_boot_advance_all` | Asks every entry of the start-up stage list to move to the next stage at once, without waiting. |
| [BOOT 8005B80C](../BOOT/func_8005B80C.c) | `sys_leave_boot_program` | Ends start-up: runs the clean-up jobs registered since power-on and chooses which part of the game runs next. |
| [BOOT 8005B860](../BOOT/func_8005B860.c) | `sys_reset_boot_cleanup_level` | Notes that, when start-up ends, every registered clean-up job must be run. |
| [BOOT 8005B950](../BOOT/func_8005B950.c) | `sys_run_boot_state_machine` | The start-up program's main entry, called over and over: the first time it sets up the list of start-up stages, then it runs the current stage each turn. |
| [GAME 8006EC10](../GAME/func_8006EC10.c) | `sys_stub_race_startup_yes` | Does nothing and always answers yes; it is called once while the race program starts up, so it looks like an emptied step. |
| [GAME 80080854](../GAME/func_80080854.c) | `sys_cleanup_do_nothing` | An empty clean-up step: it does nothing and says all went well. |
| GAME 800DAB68 | `sys_empty_word_a` | Nothing: a single empty word, not a real piece of program. |
| GAME 800E37CC | `sys_empty_word_b` | Nothing: a single empty word, not a real piece of program. |
| [SETUP 80066E2C](../SETUP/func_80066E2C.c) | `sys_setup_stage_do_nothing` | Does nothing: it fills a place in the list of steps of the set-up part where no work is needed. |
| SLUS 80010010 | `sys_switch_stack` | Swaps the program between two working-memory areas, and swaps back when asked; nothing found in the game uses it. |
| SLUS 80019B00 | `sys_fill_memory` | Fills a block of memory with one repeated value, mostly zero, to wipe it before use. |
| SLUS 80019B4C | `sys_copy_memory` | Copies a block of memory from one place to another. |
| [SLUS 8001BA00](../SLUS/func_8001BA00.c) | `sys_init_screen_and_files` | Start-up step: sets the starting position of the picture on the television and notes where the main game files sit on the disc. |
| [SLUS 8001CA80](../SLUS/func_8001CA80.c) | `sys_get_program` | Tells which big part of the game is meant to be running: start-up, menus, service area or race. |
| [SLUS 8001CA90](../SLUS/func_8001CA90.c) | `sys_set_program` | Chooses which big part of the game runs next, such as the menus or the race. |
| [SLUS 8001CDEC](../SLUS/func_8001CDEC.c) | `sys_is_attract_demo` | Tells whether the game is running the self-playing demo that starts when nobody touches the menus. |
| [SLUS 8001CDFC](../SLUS/func_8001CDFC.c) | `sys_set_attract_demo` | Notes whether the game is now running the self-playing demo or a real game. |
| [SLUS 80024570](../SLUS/func_80024570.c) | `sys_run_current_program` | Runs one turn of the part of the game that is active (start-up, menus, intro, service area or race), loading that part from the disc first when it has changed. |
| [SLUS 8002547C](../SLUS/func_8002547C.c) | `sys_is_debug_display_on` | Always answers no: a switch left off in the finished game, which keeps some extra test numbers from being written on the race screen. |
| SLUS 80026D20 | `sys_alloc_memory` | Reserves a piece of memory of the asked size in the first gap big enough; if there is none it prints an error, paints the screen blue and stops the game. |
| SLUS 80026F34 | `sys_alloc_memory_top` | Reserves a piece of memory at the far end of the free area, away from everything else; if it does not fit it prints an error, paints the screen blue and stops the game. |
| [SLUS 800270E0](../SLUS/func_800270E0.c) | `sys_resize_memory` | Changes the size of a piece of memory already reserved; used after loading to give back the part no longer needed. |
| [SLUS 80027300](../SLUS/func_80027300.c) | `sys_free_memory` | Gives back a piece of memory reserved earlier; says 1 if it was found, 0 if not. |
| [SLUS 800273A4](../SLUS/func_800273A4.c) | `sys_wipe_memory` | Fills the whole working memory with zeros and marks it all as free. |
| [SLUS 800273E4](../SLUS/func_800273E4.c) | `sys_forget_all_memory` | Marks all the working memory as free in one go, without cleaning it. |
| [SLUS 800273F8](../SLUS/func_800273F8.c) | `sys_get_top_free_memory` | Tells how much memory was left at the far end the last time a piece was asked for there. |
| [SLUS 80027408](../SLUS/func_80027408.c) | `sys_set_memory_area` | Sets where the working memory begins and ends, but only while nothing is reserved in it. |
| [SLUS 8003408C](../SLUS/func_8003408C.c) | `sys_register_cleanup` | Adds a clean-up job to a list of at most 40, to be run when that part of the game closes; the same job is never added twice. |
| [SLUS 80034124](../SLUS/func_80034124.c) | `sys_run_cleanups` | Runs the registered clean-up jobs from the newest to the oldest until only the asked number is left, undoing whatever was set up after that point. |
| [SLUS 800341C0](../SLUS/func_800341C0.c) | `sys_get_cleanup_count` | Tells how many clean-up jobs are waiting, so that a part of the game can later undo only what came after this moment. |
| [SLUS 80034310](../SLUS/func_80034310.c) | `sys_advance_stages` | At the end of each turn, moves every entry of a stage machine to its next stage if a change was asked for, otherwise adds one to the count of turns spent in the current stage. |
| [SLUS 800343CC](../SLUS/func_800343CC.c) | `sys_init_stage_entry` | Prepares one entry of a stage machine, for example one player's race: its first stage, its number, no change pending and no turns counted. |
| [SLUS 800343F4](../SLUS/func_800343F4.c) | `sys_init_stage_machine` | Puts together a stage machine, the mechanism that runs start-up, race and set-up step by step: how many entries, their list, what each stage does and which event leads to which stage. |
| [SLUS 8003440C](../SLUS/func_8003440C.c) | `sys_request_state_change` | Asks for a player's game state to move to the next one after an event, following a table; a more urgent request replaces a weaker one. |
| [SLUS 800344F8](../SLUS/func_800344F8.c) | `sys_get_stage_turns` | Tells how many turns an entry of a stage machine has spent in its current stage. |
| [SLUS 80034514](../SLUS/func_80034514.c) | `sys_run_stage_updates` | Each turn, runs the action part of the current stage for every entry of a stage machine, for example every player in a race. |
| [SLUS 8003459C](../SLUS/func_8003459C.c) | `sys_run_stage_drawing` | Each turn, runs the drawing part of the current stage for every entry of a stage machine; skips one turn when asked. |
| [SLUS 80034640](../SLUS/func_80034640.c) | `sys_skip_next_drawing` | Asks to leave out the drawing part of the current turn once, used after the screen layout has changed or a message screen has just closed. |
| SLUS 80034674 | `sys_start_program` | The first code of the game: sets up the working space, wipes the memory the game will use, prepares Sony's library and starts the main loop. Its first two words are the limits of the memory the game can hand out. |
| [SLUS 80034798](../SLUS/func_80034798.c) | `sys_do_nothing_at_start` | Does nothing: an empty step at the very beginning of the game's start-up. |
| [SLUS 800347A0](../SLUS/func_800347A0.c) | `sys_discard_debug_print` | Stands in for the message printing used by the programmers: it takes the text and throws it away, so the finished game prints nothing there. |
| [SLUS 800347B8](../SLUS/func_800347B8.c) | `sys_run_main_loop` | The heart of the program: starts screen, disc, sound and pads, then forever updates the sounds and runs whichever part of the game is active (start-up, menus, race...), waiting for the screen if nothing was drawn. |
| [SLUS 8003489C](../SLUS/func_8003489C.c) | `sys_init_hardware` | Wakes the console up at power-on: disc drive, graphics, a cleared 320 by 240 picture, 3D maths, pads and sound, in that order, before the game's main loop starts. |
| [SLUS 8003E354](../SLUS/func_8003E354.c) | `sys_list_add_first` | Adds an item at the front of a chained list and counts it; the engine keeps its scene pieces, cameras, lights and scenery this way. |
| [SLUS 8003E398](../SLUS/func_8003E398.c) | `sys_list_remove` | Takes one item out of a chained list, wherever it sits, and lowers the count; does nothing if the item is not there. |
| [SLUS 8003E434](../SLUS/func_8003E434.c) | `sys_list_get_nth` | Finds the item at a given place in a chained list; used to pick light number so-and-so. |
| [SLUS 80047408](../SLUS/func_80047408.c) | `sys_get_clock_hundredths` | Tells the time passed since the clock was first asked, in hundredths of a second, by counting screen refreshes; it never runs backwards. |
| [SLUS 800474E8](../SLUS/func_800474E8.c) | `sys_reset_clock` | Makes the hundredths-of-a-second clock used by the menus start again from zero the next time it is read. |
