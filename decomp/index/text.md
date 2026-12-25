# Text

Fonts, drawing words, the languages.

| piece | name | what it does |
|---|---|---|
| [BOOT 8005B314](../BOOT/func_8005B314.c) | `text_init_boot_fonts` | Sets up the two lettering styles available during start-up, joining each one's letter table with its picture. |
| [BOOT 8005B86C](../BOOT/func_8005B86C.c) | `text_load_boot_text` | Prepares the start-up program's text in the current language and arranges for it to be thrown away when start-up ends. |
| [BOOT 8005B90C](../BOOT/func_8005B90C.c) | `text_free_boot_text` | Throws away the start-up text and its line table to give the memory back. |
| [FRONTEND 80060FA4](../FRONTEND/func_80060FA4.c) | `text_set_language` | Stores the language the player has chosen. |
| [FRONTEND 80065FCC](../FRONTEND/func_80065FCC.c) | `text_register_menu_fonts` | Makes room for four fonts and hands the four menu fonts, already in memory, to the text drawing code. |
| [FRONTEND 800666E4](../FRONTEND/func_800666E4.c) | `text_load_menu_texts` | Prepares every line of text the menus use, 407 lines in each of 5 languages, and books its removal for when the menus close. |
| [GAME 80067B8C](../GAME/func_80067B8C.c) | `text_draw_title_part` | Writes one part of a screen title in the big font, adds a thin upright line after it unless it is the last part, and says where the next part should start. |
| [GAME 8006E20C](../GAME/func_8006E20C.c) | `text_load_race_texts` | Loads the file with all the words shown in the race, in the chosen language, and gets its lines ready to use. |
| [GAME 8006E2E0](../GAME/func_8006E2E0.c) | `text_free_race_texts` | Gives back the memory used by the race's words when the race closes. |
| [GAME 8006E80C](../GAME/func_8006E80C.c) | `text_load_race_fonts` | Loads the nine letter styles used in the race, sends their pictures to video memory and keeps only the letter tables. |
| [GAME 8006E940](../GAME/func_8006E940.c) | `text_free_race_fonts` | Gives back the memory used by the race's letter styles when the race closes. |
| [GAME 800CC958](../GAME/func_800CC958.c) | `text_format_race_time` | Writes a time as minutes, seconds and hundredths, ready to be shown. |
| [SETUP 80066F14](../SETUP/func_80066F14.c) | `text_register_setup_fonts` | Makes the six letter styles of the set-up screens ready for writing, joining each letter table to its picture. |
| [SETUP 80067624](../SETUP/func_80067624.c) | `text_load_service_texts` | Prepares the texts of the service area in the chosen language and books their clean-up for when it closes. |
| [SETUP 800676C4](../SETUP/func_800676C4.c) | `text_free_service_texts` | Throws away the service area texts and their line list when the service area closes. |
| [SETUP 80073ED4](../SETUP/func_80073ED4.c) | `text_draw_typed` | Writes a line of text letter by letter as if it were being typed, with the newest letter in a different look, until the whole line is shown. |
| [SETUP 8007409C](../SETUP/func_8007409C.c) | `text_draw_highlight_sweep` | Writes a line of text whose look changes from left to right: the part already reached is in one font and colour, the rest in another. |
| SLUS 80019B9C | `text_draw_letter` | Draws one single letter at a given place, in the font and colour chosen before. |
| SLUS 80019BE8 | `text_emit_letter` | Puts the picture of one letter on the list of things to draw on top of the screen. |
| SLUS 80019CAC | `text_measure_width` | Measures how wide a line of text would be in a given font, without drawing it. |
| SLUS 80019CE8 | `text_sum_line_width` | Adds up the widths of the letters of one line, with spaces and the special gaps between certain pairs of letters, stopping at the end of the line. |
| SLUS 80019DF0 | `text_draw_string` | Writes a text on screen in a chosen font, place and colour, with left, centred or right alignment, letter pair spacing and line breaks. |
| [SLUS 8001C090](../SLUS/func_8001C090.c) | `text_register_font` | Makes a loaded letter style ready to use: finds its parts in memory and marks it as available under a given number. |
| [SLUS 8001C184](../SLUS/func_8001C184.c) | `text_select_font` | Chooses the letter style, colour and see-through mode for the letters drawn next. |
| [SLUS 8001C2AC](../SLUS/func_8001C2AC.c) | `text_init_fonts` | Makes room for a given number of letter styles, all empty at first, and arranges for them to be cleared away later. |
| [SLUS 8001C32C](../SLUS/func_8001C32C.c) | `text_get_text_height` | Works out how tall a piece of text will be on screen, counting its lines. |
| [SLUS 8001C3F4](../SLUS/func_8001C3F4.c) | `text_get_line_height` | Tells how tall one line of a given font is, or zero if that font is not loaded. |
| [SLUS 8001C434](../SLUS/func_8001C434.c) | `text_set_unused_value` | Stores a number that nothing in the game ever reads back; it looks like a leftover from the text code. |
| [SLUS 8001C440](../SLUS/func_8001C440.c) | `text_swap_button_names` | Changes the button signs inside a message when the player uses a neGcon, the twisting controller, so the text shows that controller's own buttons. |
| [SLUS 8001C4FC](../SLUS/func_8001C4FC.c) | `text_free_fonts` | Throws away all the loaded letter styles and gives their memory back. |
| [SLUS 8001CA9C](../SLUS/func_8001CA9C.c) | `text_get_language` | Tells which language the player has chosen. |
| [SLUS 80025DB4](../SLUS/func_80025DB4.c) | `text_format` | Fills the gaps of a sentence with numbers or words and gives back the finished text, kept in one shared place until the next use. |
| [SLUS 80026294](../SLUS/func_80026294.c) | `text_to_uppercase` | Turns the small letters of a text into capitals, in place. |
| [SLUS 800262DC](../SLUS/func_800262DC.c) | `text_to_lowercase` | Turns the capital letters of a text into small ones, in place. |
| [SLUS 80033E84](../SLUS/func_80033E84.c) | `text_build_line_table` | Cuts the loaded text file of each language into single lines and notes where each one starts, so any line can be fetched by its number. |
| [SLUS 80033FAC](../SLUS/func_80033FAC.c) | `text_free_line_table` | Throws away the table of text lines and gives its memory back. |
| [SLUS 80034004](../SLUS/func_80034004.c) | `text_select_language` | Switches the texts to another of the languages already in memory; a language that is not there is ignored. |
| [SLUS 80034044](../SLUS/func_80034044.c) | `text_get_string` | Gives the text with a certain number in the current language, or «INVALID TEXT STRING» if the number is too high. |
