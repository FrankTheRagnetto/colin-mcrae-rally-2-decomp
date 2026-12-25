# Disc and files

Finding and reading files from the CD, unpacking them.

| piece | name | what it does |
|---|---|---|
| [GAME 80061214](../GAME/func_80061214.c) | `race_load_track_state` | Loading step before a race: loads the stage and then its sounds, moving the loading bar to 70 and then 85 percent; if the stage cannot be loaded it gives the race up. |
| [GAME 800612F4](../GAME/func_800612F4.c) | `race_load_cars_state` | Loading step before a race: loads the cars and takes the loading bar to 100 percent; if they cannot be loaded it gives the race up. |
| [GAME 8007EF0C](../GAME/func_8007EF0C.c) | `car_build_file_path` | Builds the disc folder and file name for a car: cars are split five at a time into the folders cars1 to cars4, the rest sit in the main folder. |
| [GAME 8007F67C](../GAME/func_8007F67C.c) | `car_load_model` | Loads one car from disc: decides which car it is, picks a model with more or less detail for the game mode and split screen, loads model and paint, and puts it on the start line. |
| [SLUS 8001B0DC](../SLUS/func_8001B0DC.c) | `sys_load_program_part` | Loads from the disc the part of the program needed now (start-up, menus, race setup, race) over the previous one, and hands it the free memory that is left. |
| [SLUS 8001B2F0](../SLUS/func_8001B2F0.c) | `sys_is_loading_program_part` | Tells whether the game is in the middle of loading another part of its program. |
| [SLUS 8001BC50](../SLUS/func_8001BC50.c) | `loading_index_main_folder` | Notes once where the files of the game's main folder sit on the disc, so they can be opened quickly later. |
| [SLUS 8001BC98](../SLUS/func_8001BC98.c) | `loading_index_cars_folder` | Notes once where all the car files sit on the disc, subfolders included. |
| [SLUS 8001BCE0](../SLUS/func_8001BCE0.c) | `loading_index_tracks_folder` | Notes once where all the stage files sit on the disc, subfolders included. |
| [SLUS 8001BD28](../SLUS/func_8001BD28.c) | `loading_index_movies_folder` | Notes once where the video files sit on the disc. |
| [SLUS 8001BD70](../SLUS/func_8001BD70.c) | `loading_index_setup_and_sounds` | Notes once where the files of the pre-stage screens and the sound files sit on the disc. |
| [SLUS 8001BDD4](../SLUS/func_8001BDD4.c) | `loading_get_main_folder` | Gives the name of the game's main folder on the disc, the start of a file name. |
| [SLUS 8001BE0C](../SLUS/func_8001BE0C.c) | `loading_get_tracks_folder` | Gives the name of the disc folder that holds the stages and the skies. |
| [SLUS 8001BE44](../SLUS/func_8001BE44.c) | `loading_get_cars_folder` | Gives the name of the disc folder that holds the cars. |
| [SLUS 8001BE7C](../SLUS/func_8001BE7C.c) | `loading_get_wavs_folder` | Gives the name of a folder of raw sounds; its only user throws the answer away, so it looks like a leftover. |
| [SLUS 8001BEB4](../SLUS/func_8001BEB4.c) | `loading_get_sounds_folder` | Gives the name of the disc folder that holds the sounds and the co-driver's speech. |
| [SLUS 8001BEEC](../SLUS/func_8001BEEC.c) | `loading_get_program_folder` | Gives the name of the disc folder that holds the separate parts of the program (menus, race and so on). |
| [SLUS 8001BF28](../SLUS/func_8001BF28.c) | `loading_get_fonts_folder` | Gives the name of the disc folder that holds the race lettering, which is the main folder. |
| [SLUS 8001BF64](../SLUS/func_8001BF64.c) | `loading_get_texts_folder` | Gives the name of the disc folder that holds the race texts, which is the main folder. |
| [SLUS 8001BFA0](../SLUS/func_8001BFA0.c) | `loading_get_ai_folder` | Gives the name of a folder with the rivals' time tables; the only piece that asks for it is never used itself. |
| [SLUS 8002554C](../SLUS/func_8002554C.c) | `cd_on_read_finished` | Called by itself when a disc read ends: marks the file as loaded and calls whoever was waiting; if the read failed it resets the drive and starts the file again. |
| [SLUS 80025680](../SLUS/func_80025680.c) | `cd_poll_seek` | Checks whether the disc drive has reached the start of the file; when it has, it starts the reading, and on an error it resets the drive and tries again. It answers yes while still waiting. |
| [SLUS 800257B4](../SLUS/func_800257B4.c) | `cd_fix_file_name` | Prepares a file name for the disc: capital letters, the ending of the original art files swapped for that of the ready-made console files, and the closing mark added. |
| [SLUS 800259A4](../SLUS/func_800259A4.c) | `cd_poll_file_load` | Moves the current file load forward and says whether it is still going on; if the disc gives an error it resets the drive and starts the file again. |
| [SLUS 80025B34](../SLUS/func_80025B34.c) | `cd_start_file_load` | Finds a file on the disc and starts reading it to a given place in memory without waiting for the end; it gives back the size of the file. |
| [SLUS 80025C94](../SLUS/func_80025C94.c) | `cd_start_file_load_alloc` | Finds a file, reserves enough memory for it, rounded up to whole disc blocks, and starts reading it there; it gives back where the file will be. |
| [SLUS 80025EDC](../SLUS/func_80025EDC.c) | `cd_load_file` | Loads a whole file from the disc into new memory and waits until it is all there, then trims the memory to the exact size of the file. |
| [SLUS 80025F64](../SLUS/func_80025F64.c) | `cd_get_loaded_size` | Gives the size in bytes of the last file loaded into its own memory. |
| [SLUS 80025F74](../SLUS/func_80025F74.c) | `cd_wait_file_load` | Waits, doing nothing else, until the current file load is finished. |
| [SLUS 80025FB4](../SLUS/func_80025FB4.c) | `cd_init_drive` | Starts the CD drive at power-on, clears the two disc callbacks and waits a moment. |
| [SLUS 80026000](../SLUS/func_80026000.c) | `cd_select_file` | Makes one disc file the current one, by name or from a ready position, can already send the drive towards it, and returns its size in bytes. |
| [SLUS 800260F0](../SLUS/func_800260F0.c) | `cd_start_read` | Begins loading the current disc file into memory in the background: notes how much and where, and sends the drive to the right spot, restarting it until it obeys. |
| [SLUS 800261C8](../SLUS/func_800261C8.c) | `cd_find_file` | Looks up a file on the disc by name; if it is missing it prints an error, restarts the drive and tries again for ever. |
| [SLUS 80026324](../SLUS/func_80026324.c) | `cd_on_seek_done` | Runs by itself when the drive answers the positioning order: if all went well it starts the real reading, otherwise it restarts the drive and begins again. |
| [SLUS 80026400](../SLUS/func_80026400.c) | `cd_read_sectors` | Asks the drive to read as many disc blocks as the file needs into memory; if the drive refuses, it restarts it and begins the load again. |
| SLUS 80033620 | `cd_add_file_to_index` | Adds one disc file to the game's own quick index, storing only a short code made from its name, its place and its size; if two names give the same code it prints an error and halts for the programmers. |
| [SLUS 80033824](../SLUS/func_80033824.c) | `cd_index_folder` | Reads a folder of the disc and adds each of its files to the quick index, going down into the folders inside it when asked. |
| [SLUS 80033A64](../SLUS/func_80033A64.c) | `cd_index_folder_tree` | Builds the quick index of the disc files under one folder, starting from the disc's main folder; it counts the folders done and refuses more than expected. |
| [SLUS 80033C78](../SLUS/func_80033C78.c) | `cd_find_file_in_index` | Finds a file on the disc from its name through the quick index, giving its place and size, without searching the disc itself. |
| [SLUS 80033E00](../SLUS/func_80033E00.c) | `cd_index_folder_on_big_stack` | Runs the indexing of a disc folder with a larger working space in main memory, because the game's usual one is small and very fast but would overflow. |
| [SLUS 800474F8](../SLUS/func_800474F8.c) | `cd_get_pack_item_size` | Tells how many bytes long the last item taken out of a loaded pack file is. |
| [SLUS 80047508](../SLUS/func_80047508.c) | `cd_rewind_pack` | Goes back to the first item of the loaded pack file, so its contents can be taken out again from the start. |
| [SLUS 80047524](../SLUS/func_80047524.c) | `cd_take_next_pack_item` | Takes the next item out of a loaded pack file: many small files joined in one, each with its length in front. Gives nothing for an empty item or at the end. |
| [SLUS 8004757C](../SLUS/func_8004757C.c) | `cd_open_pack` | Loads a pack file from the disc into memory and gets ready to take its items out one by one. |
