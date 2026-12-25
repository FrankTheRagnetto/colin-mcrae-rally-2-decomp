# Videos

Playing the intro and other film clips.

| piece | name | what it does |
|---|---|---|
| [BOOT 8005B9F4](../BOOT/func_8005B9F4.c) | `movie_get_next_frame` | Waits for the next film frame to arrive from the disc, notes whether the film is over or may now be skipped, and fits the picture to the frame's size. |
| [BOOT 8005BBB8](../BOOT/func_8005BBB8.c) | `movie_on_strip_decoded` | Each time a vertical strip of a film frame has been unpacked, sends it to picture memory and asks for the next one; after the last strip it marks the frame complete and swaps to the other picture. |
| [BOOT 8005BD18](../BOOT/func_8005BD18.c) | `movie_play_file` | Plays one film from the disc from start to end, with its sound, and lets the player skip it with a button once the first moments have passed. |
| [INTRO 8005AFB0](../INTRO/func_8005AFB0.c) | `movie_get_next_frame_intro` | Waits for the next compressed picture of the film to arrive from the disc, checks whether the film is over or may now be skipped, and sizes and centres the picture on screen. |
| [INTRO 8005B174](../INTRO/func_8005B174.c) | `movie_on_strip_decoded_intro` | Each time a vertical strip of the film picture is unpacked, copies it into video memory and asks for the next strip; after the last one it marks the picture complete and switches to the other screen buffer. |
| [INTRO 8005B2D4](../INTRO/func_8005B2D4.c) | `movie_play_file_intro` | Plays one film clip from the disc from start to end with its sound; after a set number of pictures the player can skip it with Start or Cross. |
