# Drawing

Putting the 3D world on screen: models, textures, lighting, weather, dust, the hand-tuned drawing core.

| piece | name | what it does |
|---|---|---|
| [BOOT 8005AF50](../BOOT/func_8005AF50.c) | `gfx_show_legal_screen` | Shows the legal notice picture at power-on, centred across the screen on a dimmed blue-grey background, then switches the background off again. |
| [BOOT 8005B0F4](../BOOT/func_8005B0F4.c) | `gfx_clear_after_movie` | Paints one fixed rectangle of picture memory black, right after each opening film ends. |
| [BOOT 8005B224](../BOOT/func_8005B224.c) | `gfx_present_empty_boot_scene` | Puts up one new picture of the empty start-up scene; the step that should have drawn the scene does nothing in the finished game. |
| [FRONTEND 80061298](../FRONTEND/func_80061298.c) | `gfx_set_screen_offset_x` | Stores the left-right position of the picture on the TV in the settings, as adjusted on the screen-position page. |
| [FRONTEND 800612A4](../FRONTEND/func_800612A4.c) | `gfx_set_screen_offset_y` | Stores the up-down position of the picture on the TV in the settings, as adjusted on the screen-position page. |
| [GAME 8005BF50](../GAME/func_8005BF50.c) | `gfx_group_sky_dome_corners` | Sorts the corners of the sky dome into rings of equal height, with the point where the sun sits kept apart, so the sky's colours and lower edge can be changed quickly. |
| [GAME 8005C4DC](../GAME/func_8005C4DC.c) | `gfx_measure_sky_dome` | Measures the lowest and highest points of the sky dome and finds the sun's place in it: the corner shared by the most triangles, the very top excluded. |
| [GAME 8005C81C](../GAME/func_8005C81C.c) | `gfx_load_sky` | Loads the stage's sky from disc: six sky models and their pictures, with one pair of pictures chosen by the stage's weather, then prepares the dome. |
| [GAME 8005CC88](../GAME/func_8005CC88.c) | `gfx_draw_sky` | Draws the sky around the camera: coloured dome, extra tinted layers, drifting layer and horizon strip; one more horizon layer appears only when the view is still or zoomed in. |
| [GAME 8005D010](../GAME/func_8005D010.c) | `gfx_color_sky_dome` | Paints the sky dome with a smooth blend from one colour at the bottom to another at the top, and mixes in a separate colour at the sun. |
| [GAME 8005D3D0](../GAME/func_8005D3D0.c) | `gfx_set_sky_heights` | Sets how high the sky dome, the horizon strip and the drifting layer sit, and flattens the bottom of the dome so it never hangs below the horizon. |
| [GAME 8005D500](../GAME/func_8005D500.c) | `gfx_copy_sun_pixels` | If the sun is inside the picture, has the drawing hardware copy the spot at the sun's position aside, so the game can later check whether something covers it. |
| [GAME 8005D64C](../GAME/func_8005D64C.c) | `gfx_check_sun_visible` | Looks at the colour copied from the sun's position: nearly white means the sun is in view, a clear change to a darker colour means something hides it. |
| [GAME 8005D79C](../GAME/func_8005D79C.c) | `gfx_set_horizon_color` | Sets the colour used to tint the horizon strip of the sky. |
| [GAME 8005D7C4](../GAME/func_8005D7C4.c) | `gfx_set_cloud_layer_color` | Sets the colour of the slowly turning layer of the sky, probably the clouds; black hides it. |
| [GAME 8005D7EC](../GAME/func_8005D7EC.c) | `gfx_get_sun_direction` | Works out where the sun is around the player, from its place on the sky dome and the dome's turn, so the scene can be lit from that side. |
| [GAME 8005D894](../GAME/func_8005D894.c) | `gfx_set_sky_rotation` | Sets how far three parts of the sky are turned: dome, horizon strip and drifting layer; a special value leaves the dome as it is. |
| [GAME 8005D92C](../GAME/func_8005D92C.c) | `gfx_set_sky_flash_color` | Sets the colour of the sky layer that lights up during a lightning flash; black hides it. |
| [GAME 8005D954](../GAME/func_8005D954.c) | `gfx_pick_random_sky_direction` | Picks a random compass direction and stores it, when a random weather timer runs out; no code read so far uses the stored direction. |
| [GAME 8005D9FC](../GAME/func_8005D9FC.c) | `gfx_stub_after_sky_direction` | Does nothing: an empty piece, called right after a random sky direction is picked. |
| [GAME 8005DA04](../GAME/func_8005DA04.c) | `gfx_set_sky_overlay_color` | Sets the colour of an extra tinted layer drawn over the sky dome, which follows the weather; black hides it. |
| [GAME 8005DA2C](../GAME/func_8005DA2C.c) | `gfx_get_sky_heights` | Hands back the three heights at which the parts of the sky sit. |
| [GAME 8005DA5C](../GAME/func_8005DA5C.c) | `gfx_stub_weather_setup` | Does nothing: an empty piece, called while the stage's weather is being set up. |
| [GAME 8005DA64](../GAME/func_8005DA64.c) | `gfx_stub_after_sky_colours` | Does nothing: an empty piece, called at the end of each update of the sky colours. |
| [GAME 8005DA6C](../GAME/func_8005DA6C.c) | `gfx_free_sky` | Gives back the memory used by the sky when the race is unloaded. |
| [GAME 8005DAB4](../GAME/func_8005DAB4.c) | `gfx_get_sun_screen_position` | Hands back where the sun falls on the screen. |
| [GAME 8005DAD4](../GAME/func_8005DAD4.c) | `gfx_load_sun_test_spot` | Loads a small picture whose place in video memory is then used to hold the pixels copied from the sun's position. |
| [GAME 8005DB30](../GAME/func_8005DB30.c) | `gfx_is_sun_hidden` | Tells whether something is covering the sun, so its glare can fade out. |
| [GAME 8005E310](../GAME/func_8005E310.c) | `gfx_set_night_sky` | Gives the sky one fixed look with nearly every colour black, used instead of the changing weather colours on stages that start at nine in the evening or later. |
| [GAME 8005E448](../GAME/func_8005E448.c) | `gfx_free_night_buffer` | Gives back a block of memory that was set aside when the lights of a night stage were created for a single full-screen view. |
| [GAME 8005E488](../GAME/func_8005E488.c) | `gfx_stub_before_model_draw` | Empty: does nothing. On night stages with one view it is registered as the routine to call before each model is drawn; the one for stage pieces, registered with it, is the real headlight routine. |
| [GAME 8005E490](../GAME/func_8005E490.c) | `gfx_aim_night_car_light` | On night stages, turns a light so that it always lines up with the direction the car is pointing. |
| [GAME 8005E528](../GAME/func_8005E528.c) | `gfx_set_night_light` | Sets the fixed lighting of a night stage: 40 percent general light and 60 percent directional light. |
| [GAME 80066930](../GAME/func_80066930.c) | `gfx_draw_frame` | Draws the thin outline of a rectangle in one colour, one dot thick; the camera page uses it as the body of its sliders. |
| [GAME 80067230](../GAME/func_80067230.c) | `gfx_create_sun_light` | Creates the main light of the race scene, a sun shining from a fixed direction, and sets the starting brightness: 60% from the sun and 40% everywhere. |
| [GAME 80067358](../GAME/func_80067358.c) | `gfx_prepare_player_view` | Gets one player's view of the race ready: chooses the part of the screen, places the camera, shows the right cars and objects, and adds tyre marks and, if wanted, the race information. |
| [GAME 8006764C](../GAME/func_8006764C.c) | `gfx_draw_player_view` | Draws one player's view and, on the last one, shows the finished picture. Also adds screen fades, the line between split screens and the message for a player who has finished while the other is still driving. |
| [GAME 80069300](../GAME/func_80069300.c) | `gfx_create_race_scene` | Builds the empty 3D scene for a race: resets the drawing settings, makes the top of the scene, room for the moving parts of each car, the sun and the effect pictures. |
| [GAME 800693E8](../GAME/func_800693E8.c) | `gfx_load_effect_textures` | Loads the file with the small pictures used during a race and hands them out in order to each part that needs them: tyre marks, weather, speedometer, pause menu and so on. |
| [GAME 800696F4](../GAME/func_800696F4.c) | `gfx_get_scene_root` | Hands back the top of the 3D scene created at race start, so other pieces can add things to it or draw it. |
| [GAME 800697F0](../GAME/func_800697F0.c) | `gfx_set_sun_brightness` | Changes how bright the sun of the race scene is; used to dim it for darker conditions or switch it off. |
| [GAME 8006EBA0](../GAME/func_8006EBA0.c) | `gfx_select_particle_kinds` | Tells the particle system to use the race's table of 32 kinds of particles, then hands back one of two addresses depending on the type of race; what those are used for was not seen. |
| [GAME 800774EC](../GAME/func_800774EC.c) | `gfx_set_car_visibility` | Chooses which players' screens show a car, and separately the one or two body parts that stay visible in the view over the bonnet. |
| [GAME 8007F460](../GAME/func_8007F460.c) | `gfx_load_car_textures` | Loads the pictures painted on a car into video memory, shifting them sideways for some cars, apparently so that different cars do not overwrite each other. |
| [GAME 800920C4](../GAME/func_800920C4.c) | `gfx_prepare_paint_flakes` | Before a race, makes ten random little triangles to use as flakes of paint, and notes each car's paint colours for them. |
| [GAME 800923AC](../GAME/func_800923AC.c) | `gfx_draw_impact_spark` | Draws one spark from a scrape or a crash as a thin streak pointing the way it flies, always turned towards the camera. |
| [GAME 80092618](../GAME/func_80092618.c) | `gfx_draw_paint_chip` | Draws one small flat chip flying off a car after a knock, in one of three colours taken from that car's own colour list and tinted by the scene light. |
| [GAME 800927F0](../GAME/func_800927F0.c) | `gfx_spawn_impact_particles` | Throws out a random burst of small particles where a car scrapes or hits something; the harder the hit, the faster they fly. Not used when rival cars are on track, nor for the ghost. |
| [GAME 80092B34](../GAME/func_80092B34.c) | `gfx_set_impact_particle_textures` | Prepares the two small triangles used for the bits thrown out by a crash (streaks and chips), giving each its picture and stretching the picture over it. |
| [GAME 80092BD4](../GAME/func_80092BD4.c) | `gfx_hold_spark_brightness` | Keeps a crash streak at its full starting brightness until the last moments of its life. |
| [GAME 80092C00](../GAME/func_80092C00.c) | `gfx_init_paint_chip` | Sets up a new chip flying off a car: remembers which car it came from, so it gets that car's colours, and picks one of ten random shapes. |
| [GAME 80092C80](../GAME/func_80092C80.c) | `gfx_stub_effects_setup` | Empty: does nothing. It is called once while the race effects are being set up, so something was probably removed here. |
| [GAME 80092C90](../GAME/func_80092C90.c) | `gfx_draw_effect_28_stub` | Empty: does nothing. It stands where the drawing step of one kind of particle should be, so that kind can never be seen. |
| [GAME 80092C98](../GAME/func_80092C98.c) | `gfx_init_effect_28_stub` | Empty: does nothing. It stands where the set-up step of one unused-looking kind of particle should be. |
| [GAME 80099D68](../GAME/func_80099D68.c) | `gfx_update_screen_fade` | Moves a player's screen fade on by one step and, when it is finished, runs whatever was waiting for the black screen. |
| [GAME 80099EFC](../GAME/func_80099EFC.c) | `gfx_reset_screen_fades` | Cancels every screen fade, so the race starts with a clear picture. |
| [GAME 80099F44](../GAME/func_80099F44.c) | `gfx_fade_out_and_in` | Fades a player's screen to black and back again, doing a chosen action while it is black, such as putting the car back on the road. |
| [GAME 80099F80](../GAME/func_80099F80.c) | `gfx_start_screen_fade` | Starts a fade on one player's screen (to black, from black, or both), unless one is already running. |
| [GAME 8009A0C4](../GAME/func_8009A0C4.c) | `gfx_set_fade_darkness` | Works out how dark the screen should be right now while it is fading. |
| [GAME 8009A1B4](../GAME/func_8009A1B4.c) | `gfx_draw_screen_fade` | Darkens one player's part of the screen by the current amount of fade, by laying a shaded tile over it. |
| [GAME 8009A2AC](../GAME/func_8009A2AC.c) | `gfx_is_fading` | Tells whether a player's screen is fading in or out at the moment. |
| [GAME 8009A2CC](../GAME/func_8009A2CC.c) | `gfx_is_fading_to_black` | Says whether a player's screen is still in the darkening half of a fade. |
| [GAME 8009A7EC](../GAME/func_8009A7EC.c) | `gfx_compute_firework_colour` | Works out the colour of a firework's stars: big fireworks change from one colour to another halfway through, and all of them fade to black in their last moments. |
| [GAME 800A33E8](../GAME/func_800A33E8.c) | `gfx_load_lamp_textures` | Switches off all lamps left from before and loads the pictures for the glow of car lamps and for its reflection on the road. |
| [GAME 800A34C0](../GAME/func_800A34C0.c) | `gfx_create_car_lamps` | Creates the glowing lamps of one car, notes its exhaust pipes, and ties each lamp to the nearest point of the bodywork so it moves with dents. |
| [GAME 800A39D0](../GAME/func_800A39D0.c) | `gfx_update_car_lamps` | Sets one car's lamps every picture: headlights, brake lights, reversing lights, broken ones off, flashing indicators after damage, and their reflection on the road. |
| [GAME 800A51D8](../GAME/func_800A51D8.c) | `gfx_load_particle_textures` | Loads the pictures for smoke, dust, snow, splashes and other small flying effects, and sets how see-through each one is. |
| [GAME 800A5550](../GAME/func_800A5550.c) | `gfx_setup_particle_kinds` | Before the race, prepares the flying effects (smoke, dust, snow, flames): how many can exist at once, and the picture and movement of each kind. |
| [GAME 800A5AC0](../GAME/func_800A5AC0.c) | `gfx_spawn_exhaust_and_engine_smoke` | Makes the first car's exhaust smoke, the flames that shoot from the exhaust pipes, and the smoke rising from a damaged engine. |
| [GAME 800A6138](../GAME/func_800A6138.c) | `gfx_spawn_wheel_dust_and_snow` | Throws up dust or snow from the first car's wheels, coloured to suit the country and the ground; rain stops the dust. |
| [GAME 800A7420](../GAME/func_800A7420.c) | `gfx_spawn_wheel_side_spray` | Throws a spray to the left or right of the first car's wheels on two special kinds of ground. |
| [GAME 800A7E28](../GAME/func_800A7E28.c) | `gfx_move_exhaust_flame` | Keeps an exhaust flame attached to the tail pipe of the moving car, switching between the two pipes if there are two. |
| [GAME 800A7FC0](../GAME/func_800A7FC0.c) | `gfx_swirl_wheel_debris` | Moves each loose bit thrown up by the wheels: it circles a little further every step, about ten degrees, at one of ten fixed distances, while staying with the car. |
| [GAME 800A8270](../GAME/func_800A8270.c) | `gfx_spawn_wheel_debris` | Throws loose bits up from each wheel of the first car above about 15 mph, choosing their kind and colour from the ground under the wheel and from the rally being driven. |
| [GAME 800A8B24](../GAME/func_800A8B24.c) | `gfx_spawn_debris_bit` | Creates one loose bit at a wheel, with a random upward push. It has either the colour it was given or one picked at random from five. |
| [GAME 800A8DD8](../GAME/func_800A8DD8.c) | `gfx_track_wheel_contacts` | For the first car only: notes where each wheel touches the ground, on which surface and how far it moved since last time, so that skid marks and dust can be drawn there. |
| [GAME 800A9200](../GAME/func_800A9200.c) | `gfx_spawn_car_dust_and_smoke` | Makes the first car throw up dust, spray and exhaust smoke. Skipped in arcade races with rivals, and cut down in head-to-head stages. |
| [GAME 800A9334](../GAME/func_800A9334.c) | `gfx_set_exhaust_position` | Remembers where one of the car's two exhaust outlets is, so smoke and flames can come out of it. |
| [GAME 800A9360](../GAME/func_800A9360.c) | `gfx_start_exhaust_flame` | Asks for a burst of flame from the first car's exhaust, lasting the given number of steps. |
| [GAME 800A9394](../GAME/func_800A9394.c) | `gfx_set_exhaust_glow` | Remembers the light that goes with one of the car's two exhaust outlets, so it can be lit when a flame comes out. |
| [GAME 800A9454](../GAME/func_800A9454.c) | `gfx_stub_before_car_dust` | Does nothing: an empty step still called for the car just before its dust and smoke are made. |
| [GAME 800A945C](../GAME/func_800A945C.c) | `gfx_raise_particle` | Lifts a puff by half its size, so that it sits on its starting point instead of being centred on it. |
| [GAME 800A9480](../GAME/func_800A9480.c) | `gfx_move_puff_with_car` | Keeps a puff with the car that made it, lifts it by half its size and stops it growing beyond one and a half units. |
| [GAME 800A951C](../GAME/func_800A951C.c) | `gfx_set_particle_car` | Marks a new particle with the number of the car that threw it up, so it can follow that car. |
| [GAME 800A9528](../GAME/func_800A9528.c) | `gfx_move_particle_with_car` | Adds the car's position to a particle, so that it stays with the car that made it. |
| [GAME 800B7BFC](../GAME/func_800B7BFC.c) | `gfx_is_split_screen` | Tells whether the screen is shared by two players racing at the same time. |
| [GAME 800B7ED4](../GAME/func_800B7ED4.c) | `gfx_is_split_side_by_side` | Tells whether two players share the screen with their views side by side. |
| [GAME 800BB124](../GAME/func_800BB124.c) | `gfx_init_race_effects` | Prepares the visual effects before a race: per-car effects, weather and trackside effects, plus fireworks when that extra is on and special ones for the championship's closing scene. |
| [GAME 800BB2B8](../GAME/func_800BB2B8.c) | `gfx_update_particle_tint` | Works out from the scene's general light how much to darken small coloured bits, such as flying debris, so they do not glow at night. |
| [GAME 800BB364](../GAME/func_800BB364.c) | `gfx_set_effects_ready_flag` | Switches on a flag when the race's visual effects are set up; nothing in the code we have ever looks at that flag. |
| [GAME 800BB374](../GAME/func_800BB374.c) | `gfx_update_car_shadows_and_lights` | Before drawing: updates each visible car's shadow and lights, then the weather, and the fireworks when they are switched on. |
| [GAME 800BB4B0](../GAME/func_800BB4B0.c) | `gfx_draw_car_shadows` | Draws the shadow of every car that can be seen in this view, then the fireworks when they are in use. |
| [GAME 800BB628](../GAME/func_800BB628.c) | `gfx_set_effect_step` | Sets how far weather, lamps and similar effects advance on each tick, so they run at the same real speed at 30 ticks a second as at 25. |
| [GAME 800BB678](../GAME/func_800BB678.c) | `gfx_tint_particle_color` | Darkens one colour to match the light of the scene; used for small coloured triangles thrown into the air. |
| [GAME 800BB720](../GAME/func_800BB720.c) | `gfx_reset_car_shadows` | Sets every car's shadow to its starting state; the separate dark patches under the wheels are switched on only for the first car, with a single view on screen. |
| [GAME 800BB980](../GAME/func_800BB980.c) | `gfx_draw_car_shadow` | Draws one car's shadow as a flat picture on the ground, plus a small dark patch under each wheel that fades as the wheel lifts. Arcade races with rivals use a simpler shadow. |
| [GAME 800BBF08](../GAME/func_800BBF08.c) | `gfx_fit_car_shadow` | Finds the four corners of a car's shadow on the ground: straight under the car when it is upright, or fitted round its whole outline when it is rolling over. |
| [GAME 800BC7BC](../GAME/func_800BC7BC.c) | `gfx_place_wheel_shadows` | Places the dark patch under each wheel, turned with the front wheels, and works out its strength: it fades as the wheel leaves the ground or the car leans over. Patches grow with the big-wheel cheat. |
| [GAME 800BCF10](../GAME/func_800BCF10.c) | `gfx_update_car_shadow` | Works out where one car's shadow falls for this frame: finds the ground point below the car, then places the wheel patches and the main shadow. |
| [GAME 800BD090](../GAME/func_800BD090.c) | `gfx_store_light_ground_direction` | Notes which way the main light points along the ground, reversed, and a number that grows as the light gets lower; nothing in the code we have uses either. |
| [GAME 800BD118](../GAME/func_800BD118.c) | `gfx_get_car_shadow` | Gives the shadow record of a car, so other pieces can use the wheel patches already placed on the ground. |
| [GAME 800BD134](../GAME/func_800BD134.c) | `gfx_alloc_car_shadows` | Reserves and clears the memory for the shadows of all cars in the race. |
| [GAME 800BD1A0](../GAME/func_800BD1A0.c) | `gfx_free_car_shadows` | Gives back the memory of the car shadows when the race is closed. |
| [GAME 800BD1D4](../GAME/func_800BD1D4.c) | `gfx_load_shadow_pictures` | Takes the two shadow pictures, one for the car and one for the wheels, from the loaded picture pack and sets them to darken what is behind them. |
| [GAME 800BF0B8](../GAME/func_800BF0B8.c) | `gfx_init_wheel_spray` | Sets how hard the mud and water thrown by the wheels fly, from a wanted height and flight time, and clears the timers of every wheel. |
| [GAME 800BF238](../GAME/func_800BF238.c) | `gfx_get_wet_spray_kind` | Turns the ground under a wheel into the kind of mud or water it throws up, with a separate list for each rally; most grounds throw nothing. |
| [GAME 800BF564](../GAME/func_800BF564.c) | `gfx_spawn_wet_wheel_spray` | Throws mud or water from each wheel that slips on wet ground, in the colour of that ground, and dirties the tyres above about 30 mph. |
| [GAME 800CA9E8](../GAME/func_800CA9E8.c) | `gfx_get_road_reflection_strength` | Tells how strongly a car's lamps shine back from the road, depending on the surface under the wheel and blending towards its wet version. |
| [GAME 800CE394](../GAME/func_800CE394.c) | `gfx_apply_stage_light` | Sets how strong the general light and the sun are for the stage, from its light file, time of day, weather and rally: heavier weather makes the sun faint and the light flat, night uses fixed low values. |
| [GAME 800CEBA0](../GAME/func_800CEBA0.c) | `gfx_load_stage_light` | Picks the light settings that match the stage's start and end time of day out of the 48 in the stage file, applies them, and switches the night flag on from nine in the evening. |
| [GAME 800CF200](../GAME/func_800CF200.c) | `gfx_load_skid_textures` | Loads the three pictures used for the marks that tyres leave on the ground and prepares the two triangles each piece of mark is drawn with. |
| [GAME 800CF3AC](../GAME/func_800CF3AC.c) | `gfx_add_skid_marks` | Lays new tyre marks behind the first car's wheels when they slide, or always on soft ground, and wipes out the old ones; in rain or snow they vanish much sooner, and none are laid at night. |
| [GAME 800CFD08](../GAME/func_800CFD08.c) | `gfx_clear_skid_marks` | Wipes out all the tyre marks and forgets where the wheels last touched the ground, for a fresh start. |
| [GAME 800CFE5C](../GAME/func_800CFE5C.c) | `gfx_find_skid_mark_centres` | Finds the middle of the patch under each of the first car's four wheels, which is where the next piece of tyre mark is laid. |
| [GAME 800CFF4C](../GAME/func_800CFF4C.c) | `gfx_draw_skid_marks` | Draws the first car's tyre marks as strips on the ground, with the picture and colour that suit the surface, joining several pieces into one where it can. |
| [GAME 800D04D0](../GAME/func_800D04D0.c) | `gfx_init_skid_marks` | Clears the tyre marks at the start of a race and chooses how coarsely they are joined together: coarser in arcade or when there is more than one car. |
| [GAME 800D0548](../GAME/func_800D0548.c) | `gfx_draw_all_skid_marks` | Goes through the cars in the race and draws their tyre marks, though in this version only the first car has any. |
| [GAME 800D059C](../GAME/func_800D059C.c) | `gfx_advance_skid_marks` | Moves on to the next piece of tyre mark for each wheel of the first car; each wheel keeps its last 28 pieces. |
| [GAME 800D0698](../GAME/func_800D0698.c) | `gfx_update_view_areas` | Works out the five possible areas of the screen a view can fill: the whole screen, top half, bottom half, left half and right half. |
| [GAME 800D07E8](../GAME/func_800D07E8.c) | `gfx_get_view_draw_area` | Gives the drawing set-up of one screen area: 0 the whole screen, 1 and 2 the halves one above the other, 3 and 4 the halves side by side. |
| [GAME 800D080C](../GAME/func_800D080C.c) | `gfx_get_view_area` | Gives the area of the screen that belongs to a player: the whole screen when there is one view, otherwise their half, stacked or side by side. |
| [GAME 800D0890](../GAME/func_800D0890.c) | `gfx_get_car_view_mask` | Decides in which players' halves of the screen a car or its parts are drawn: both, only the other player's, or none. |
| [GAME 800D0B04](../GAME/func_800D0B04.c) | `gfx_get_own_view_mask` | Gives the mark that makes something appear only in its own player's view, such as parts seen from inside the car. |
| [GAME 800D0CBC](../GAME/func_800D0CBC.c) | `gfx_should_draw_car_shadow` | Decides whether a car's shadow is drawn in a player's view: always for your own car, for the others only in arcade and challenge, in head-to-head stages, or when racing a ghost. |
| [GAME 800D0D88](../GAME/func_800D0D88.c) | `gfx_set_car_part_views` | Marks in which players' halves of the screen five separate parts of a car are to be drawn, so that a car can be hidden from the other player's view. |
| [GAME 800D1100](../GAME/func_800D1100.c) | `gfx_update_view_light_blend` | Works out, for one player's view, how far the look of the stage has moved from its starting light and weather to its final one, following the car along the route. |
| [GAME 800D1284](../GAME/func_800D1284.c) | `gfx_init_precipitation` | Prepares the falling rain or snow: shares 17 drops or flakes among the views and scatters them at random in a box in front of each camera, or in front of each car at night. |
| [GAME 800D1668](../GAME/func_800D1668.c) | `gfx_update_wind_gusts` | Makes the wind rise and fall by itself: it holds a strength for a random time, then drifts to a new random one; when it snows the new gusts are half as strong and slower to come. |
| [GAME 800D1848](../GAME/func_800D1848.c) | `gfx_update_lightning` | Runs the thunderstorm: at random intervals starts a short spell in which the sky flickers with lightning, but only when it is raining very hard. |
| [GAME 800D198C](../GAME/func_800D198C.c) | `gfx_move_precipitation` | Moves the rain drops or snowflakes of one view with gravity, wind and camera movement, wraps them round so they never run out, and fades the rain on two fixed stretches of road. |
| [GAME 800D23C4](../GAME/func_800D23C4.c) | `gfx_draw_precipitation` | Draws the falling rain as thin slanted streaks and the snow as swaying flakes, each repeated four times around the view; at night the flakes get darker with distance. |
| [GAME 800D30A8](../GAME/func_800D30A8.c) | `gfx_plan_stage_weather` | When a stage loads, turns its starting and ending weather into figures: what falls from the sky, how heavily, how wet the road is, and between which points of the route the change happens. |
| [GAME 800D320C](../GAME/func_800D320C.c) | `gfx_reset_weather_changes` | At the start of a race, sets up the three gradual changes along the route (sky, falling rain or snow, road wetness) and puts every view and car at their starting values. |
| [GAME 800D35E0](../GAME/func_800D35E0.c) | `gfx_start_weather` | Gets the weather ready at the start of a race: the changes along the route, the look of raindrops and snowflakes, the wind direction, the first drops in the air, the lightning timer and the sun's direction. |
| [GAME 800D37F8](../GAME/func_800D37F8.c) | `gfx_update_weather` | Moves the weather on by one step: wind gusts, lightning, how heavily it rains or snows at this point of the route, the drops in the air, and the clouds drifting with the wind. |
| [GAME 800D3A98](../GAME/func_800D3A98.c) | `gfx_draw_weather` | Draws the falling rain or snow in a player's view and, by day, the glare of the sun. On night stages it draws the rain or snow around every car, leaning with the movement of the camera. |
| [GAME 800D3D18](../GAME/func_800D3D18.c) | `gfx_get_wind_push` | Works out how hard and which way the wind pushes right now: the current gust times how heavy the rain or snow is, doubled in one of the two kinds of falling weather. |
| [GAME 800D3EE4](../GAME/func_800D3EE4.c) | `gfx_prepare_stage_skies` | When a stage loads, unpacks the colours and heights of two skies, the one at the start of the stage and the one at its end, so the race can blend between them. Uses a built-in blue sky if they are missing. |
| [GAME 800D4794](../GAME/func_800D4794.c) | `gfx_blend_light_settings` | Mixes two sets of sky and light settings into one, by a given proportion. |
| [GAME 800D49E0](../GAME/func_800D49E0.c) | `gfx_pick_light_for_time` | Works out the sky and light colours for a given clock time and weather, by mixing the ready-made sets for the two nearest times of day. |
| [GAME 800D4CE8](../GAME/func_800D4CE8.c) | `gfx_set_stage_fog` | On stages marked as foggy, and at night in split screen, sets fog that hides the scenery between 15 and 80 units away and switches the sky off. The fog is black at night, a dark sky colour by day. |
| [GAME 800D4E04](../GAME/func_800D4E04.c) | `gfx_update_sky_and_light` | Before drawing a view, blends the sky, clouds and light between the start and the end of the stage by how far the car has gone, and brightens everything for a moment when lightning strikes. |
| [GAME 800D5D90](../GAME/func_800D5D90.c) | `gfx_darken_car_in_shade` | Darkens a car when the ground under its wheels is in shade, fading gradually, and gives it full brightness on open ground. |
| [GAME 800D5EA8](../GAME/func_800D5EA8.c) | `gfx_draw_sun_glare` | Draws the glow around the sun on the screen, fading it in when the sun is visible and out when something covers it; no glow during heavy rain. |
| [GAME 800D6294](../GAME/func_800D6294.c) | `gfx_update_sun_direction` | Works out which way the sun lies from its place in the sky, and passes it on so shadows fall the opposite way. |
| [GAME 800D647C](../GAME/func_800D647C.c) | `gfx_load_weather_pictures` | Loads the seven small pictures of the weather, among them the sun's glow, the raindrop and three snowflakes, into video memory. |
| [GAME 800D6530](../GAME/func_800D6530.c) | `gfx_get_falling_weather` | Tells what is falling from the sky in a player's view: nothing, rain or snow. |
| [GAME 800D657C](../GAME/func_800D657C.c) | `gfx_get_rain_amount` | Tells how heavily it is raining or snowing in a player's view, from 0 to 1. |
| [GAME 800D65A0](../GAME/func_800D65A0.c) | `gfx_set_rain_amount` | Sets how heavily it rains or snows in one player's view and works out how many drops or flakes that means. |
| [GAME 800D65FC](../GAME/func_800D65FC.c) | `gfx_set_daylight_color` | Sets the colour of the general light on the scene and refreshes what depends on it; in the championship finale it also tints extra effects with it. |
| [GAME 800D6644](../GAME/func_800D6644.c) | `gfx_get_tyre_mark_color` | Gives the colour used for the tyre marks of one wheel of a car. |
| [GAME 800D6660](../GAME/func_800D6660.c) | `gfx_is_sky_hidden` | Tells whether the sky is switched off because the stage is in fog. |
| [GAME 800D6670](../GAME/func_800D6670.c) | `gfx_adjust_stage_lights` | Tidies the two sky settings of a stage at loading: removes the cloud layer where the weather is number 0, sets the fog if needed, and fills missing values of one sky from the other. |
| [GAME 800D67A8](../GAME/func_800D67A8.c) | `gfx_alloc_weather` | Reserves the memory for the weather, one set of records for each car in the race, and books its release for when the race closes. |
| [GAME 800D6828](../GAME/func_800D6828.c) | `gfx_pick_stage_lights` | Chooses the sky and light settings for the start and for the end of the stage from their two clock times. |
| [GAME 800D68E0](../GAME/func_800D68E0.c) | `gfx_switch_rain` | Starts or stops the rain or snow in a view when the wanted weather differs from the current one; when stopping, it waits until the last drops have gone. |
| [GAME 800D69A8](../GAME/func_800D69A8.c) | `gfx_free_weather` | Gives back the memory used by the weather when the race closes. |
| [GAME 800D6A14](../GAME/func_800D6A14.c) | `gfx_get_start_rain_amount` | Tells how heavily it rains or snows at the start of the stage. |
| [GAME 800E566C](../GAME/func_800E566C.c) | `gfx_create_night_headlight` | On night stages, adds the extra light that shines ahead of the car and, with one view on screen, switches on the routine that brightens the road and scenery near the car. |
| [GAME 800E575C](../GAME/func_800E575C.c) | `gfx_set_night_ambient_light` | Before drawing a night stage, sets the fixed general light and notes whether the car's damaged headlights are at half brightness at that moment. |
| [GAME 800EFE20](../GAME/func_800EFE20.c) | `gfx_free_fireworks` | Gives back the memory used by the fireworks when the scene is closed. |
| [GAME 800EFF00](../GAME/func_800EFF00.c) | `gfx_init_fireworks` | Prepares the fireworks of the championship finale: room for the rockets, the two spark shapes, the directions of a burst and the four launching spots. |
| [GAME 800F0350](../GAME/func_800F0350.c) | `gfx_update_fireworks` | Moves every firework one step: the rocket climbs leaving sparks, then bursts with a bang and a coloured flash or splits into one to four smaller ones, and the stars fall and die. |
| [GAME 800F0C10](../GAME/func_800F0C10.c) | `gfx_draw_fireworks` | Draws the fireworks: the rising rocket, its fading trail of sparks, and the burst, whose stars twinkle between two colours. |
| [GAME 800F130C](../GAME/func_800F130C.c) | `gfx_launch_firework` | Sends up one firework from a free place in the pool, picking its colours, number of stars, length and whistle at random. About one full burst in a hundred lasts twice as long. |
| [GAME 800F18F4](../GAME/func_800F18F4.c) | `gfx_update_firework_flash` | Lights up the whole scene for a moment in the colour of a firework that has just burst, then lets the light go back to normal. |
| [GAME 800F19F8](../GAME/func_800F19F8.c) | `gfx_launch_random_firework` | Launches a firework from one of the four launching spots, in a random, mostly upward direction and at a random speed. |
| [GAME 800F1B48](../GAME/func_800F1B48.c) | `gfx_set_firework_base_light` | Sets the normal scene light for the fireworks scene, a little darker than usual, and clears any flash. |
| [GAME 800F35D4](../GAME/func_800F35D4.c) | `gfx_choose_detailed_cars` | In races with rivals, chooses for each view which cars get their full model: the player's car and the two nearest ones in sight within 150 metres; the others get the simpler one. |
| [SETUP 800661BC](../SETUP/func_800661BC.c) | `gfx_prepare_car_shading` | Prepares the shading of the car model just loaded for the set-up screens: some pieces get flat shading worked out from their triangles, the others the finer shading stored in the file. |
| [SETUP 80066B24](../SETUP/func_80066B24.c) | `gfx_create_setup_scene` | Creates the empty 3D scene of the set-up screens, puts a camera in it and sets the general light colour. |
| [SETUP 80066D90](../SETUP/func_80066D90.c) | `gfx_get_setup_scene` | Gives the 3D scene of the set-up screens, so that the car can be put into it. |
| [SETUP 80066E34](../SETUP/func_80066E34.c) | `gfx_project_setup_point` | Finds where a point of the 3D scene falls on the screen, seen from the camera of the set-up screens. |
| [SETUP 8006DA80](../SETUP/func_8006DA80.c) | `gfx_draw_three_colour_bar` | Draws a horizontal bar that blends smoothly through three colours, built from a row of small coloured blocks. |
| [SETUP 8006DF30](../SETUP/func_8006DF30.c) | `gfx_draw_box_outline` | Draws the empty outline of a rectangle with lines two dots thick. |
| SLUS 80010000 | `gfx_data_packet_pool_marks` | Not code: four memory slots that remember where this frame's drawing list starts, how big it ever got, where the next free spot is, and a saved working-memory position. |
| SLUS 8001007C | `gfx_begin_draw_lists` | Prepares a fresh picture: empties the back-to-front drawing order and points the drawing memory at the half belonging to the current screen buffer. |
| SLUS 800100FC | `gfx_alloc_packet` | Hands out a small piece of this frame's drawing memory for one shape to be drawn. |
| SLUS 8001011C | `gfx_track_peak_packet_use` | Remembers the largest amount of drawing memory any frame has used so far; looks like a developers' check, as nothing found uses it. |
| SLUS 800101EC | `gfx_set_depth_order_range` | Sets up the back-to-front sorting for a view, so that everything out to the farthest visible distance fits in the available sorting steps. |
| SLUS 80010248 | `gfx_set_fog_depth_step` | Works out how distance is divided into 256 fog steps between where the fog starts and the farthest visible point. |
| SLUS 80010288 | `gfx_queue_shape_by_depth` | Puts one finished shape into the back-to-front drawing order according to its distance, skipping it if it is too near or too far. |
| SLUS 80010310 | `gfx_is_sphere_in_view` | Checks whether a ball-shaped area is inside the camera's view, so that things off screen are not drawn. |
| SLUS 800104A8 | `gfx_set_screen_clip_size` | Tells the drawing code how wide and tall the current view is, by rewriting numbers inside the drawing code itself; needed for split screen. |
| SLUS 80010558 | `gfx_patch_clip_limits` | Writes one pair of screen limits into one spot of the drawing code, for the three corners of a triangle. |
| SLUS 80010578 | `gfx_draw_sprite_list` | Draws all the flat pictures waiting in a list, such as effects, always turned to face the camera, then empties the list. |
| SLUS 80010888 | `gfx_set_mirrored_view` | Tells the drawing code which side of each triangle is the front, so the world still draws correctly when the picture is mirrored. |
| SLUS 80010938 | `gfx_keep_overflowed_triangles` | Turns on or off a rule that keeps very close triangles whose corners land far outside the screen, instead of testing which way they face. |
| SLUS 80010998 | `gfx_draw_track_cells` | Goes through the visible squares of the track and draws every object in them that the camera can see; nothing found uses it, another routine does this work. |
| SLUS 80015270 | `gfx_data_saved_offset_and_ambient` | Not code: a few memory slots that hold a saved view position and the current background light colour. |
| SLUS 800156BC | `gfx_load_object_transform` | Loads a full placement (rotation and position) into the console's 3D chip, ready to draw an object. |
| SLUS 80015890 | `gfx_load_object_rotation` | Loads only a rotation into the console's 3D chip, leaving the position as it was. |
| SLUS 800159F8 | `gfx_load_object_position` | Loads only a position into the console's 3D chip, leaving the rotation as it was. |
| SLUS 80015A5C | `gfx_load_lights_for_object` | Turns the light directions to match how an object is turned, then loads them and the background light into the 3D chip. |
| SLUS 80015E00 | `gfx_set_ambient_light` | Sets the background light colour for the whole scene, including shapes that are drawn without light calculations. |
| SLUS 80015E48 | `gfx_get_ambient_light` | Reads back the current background light colour. |
| SLUS 80016524 | `gfx_swap_view_position` | Puts a temporary position in the 3D chip and remembers the old one so that it can be restored. |
| SLUS 80016554 | `gfx_restore_view_position` | Puts back the 3D chip position that was remembered earlier. |
| SLUS 80016854 | `gfx_project_point` | Works out where a point of the world falls on the screen; if the point is behind the camera it answers -1000, -1000. |
| SLUS 80016908 | `gfx_draw_flat_mesh_tinted` | Draws a piece of scenery with one single colour for all its triangles instead of each triangle's own colour. |
| SLUS 80016964 | `gfx_draw_flat_mesh` | Draws a piece of scenery whose triangles each have one colour: skips what is off screen or facing away, fades far triangles into the fog, and has very near ones cut into smaller pieces. |
| SLUS 80016E1C | `gfx_test_flat_piece_on_screen` | Tells whether a small triangle, cut from a bigger one, is at least partly on screen. |
| SLUS 80016ECC | `gfx_split_flat_triangle` | Cuts a near triangle into four smaller ones, again and again while they are still too close, so the picture on it does not bend. |
| SLUS 800175FC | `gfx_start_flat_triangle_split` | Takes back the near triangle just drawn, puts its corners in order of distance and has it cut into smaller pieces. |
| SLUS 80017958 | `gfx_draw_sky_layer` | Draws one textured layer of the sky, such as horizon or clouds, in one colour and always at a fixed place in the drawing order, behind the scenery. |
| SLUS 80017C00 | `gfx_set_flat_mesh_light` | Sets the general light colour added to scenery triangles that have one colour each, by rewriting the drawing code itself. |
| [SLUS 80017C4C](../SLUS/func_80017C4C.c) | `gfx_stub_after_scenery_draw` | Does nothing: an empty piece, called once at the end of drawing the scenery of a view. |
| SLUS 80017C54 | `gfx_set_shaded_mesh_light` | Sets the general light colour added to scenery triangles that are shaded from corner to corner, by rewriting the drawing code itself. |
| SLUS 80017D5C | `gfx_test_shaded_piece_on_screen` | Tells whether a small shaded triangle, cut from a bigger one, is at least partly on screen. |
| SLUS 80017E0C | `gfx_split_shaded_triangle` | Cuts a near shaded triangle into four smaller ones, again and again while they are still too close, blending the shade at the new corners. |
| SLUS 8001872C | `gfx_start_shaded_triangle_split` | Takes back the near shaded triangle just drawn, puts its corners in order of distance and has it cut into smaller pieces. |
| SLUS 80018AA8 | `gfx_draw_shaded_mesh` | Draws a piece of scenery whose triangles have a different brightness at each corner, with the same fog and the same cutting up of near triangles. |
| SLUS 80019090 | `gfx_draw_lit_object` | Draws a moving object such as a car, lit by the scene's lights, and adds a shiny reflection on the triangles marked for it. |
| SLUS 80019628 | `gfx_draw_unlit_object` | Draws an object without lights, all in one level of grey brightness, which can be see-through. |
| SLUS 8001989C | `gfx_draw_sky_dome` | Draws the plain colour background of the sky: triangles without pictures, their colours blending from corner to corner, behind everything else. |
| [SLUS 8001AF58](../SLUS/func_8001AF58.c) | `gfx_stub_scene_setup_numbers` | Does nothing: an empty piece still given four fixed numbers whenever a 3D scene is set up. |
| [SLUS 8001AF70](../SLUS/func_8001AF70.c) | `gfx_stub_before_view_draw` | Does nothing: an empty piece called before a 3D view is drawn, with the scene, the camera and the view number. |
| [SLUS 8001AF78](../SLUS/func_8001AF78.c) | `gfx_draw_loading_wipe` | Closes the screen to black a little at each step, from the top and the bottom towards the middle, while the next part of the game loads. |
| [SLUS 8001B300](../SLUS/func_8001B300.c) | `gfx_set_race_view_distances` | Sets how wide and how far the race is seen. With a split screen the view gets wider, everything beyond 80 units is lost in haze and fewer pieces of scenery are drawn. It also flips the picture when the mirror cheat is on. |
| [SLUS 8001B4F4](../SLUS/func_8001B4F4.c) | `gfx_setup_menu_scene` | Prepares the screen and the 3D view for the menus: blanks an area of picture memory, sets lens, haze and drawing limits, picture pace and how fast a held button repeats. |
| [SLUS 8001B614](../SLUS/func_8001B614.c) | `gfx_setup_service_scene` | Prepares the screen and the 3D view for the screens before a stage, with the 3D picture confined to a window 360 by 210 dots instead of the whole screen. |
| [SLUS 8001B730](../SLUS/func_8001B730.c) | `gfx_draw_race_view_extras` | Draws what is special to a race in one player's view: sky, weather, car aerials, the drawing order of the car pieces, mud on the car and the night lights. |
| [SLUS 8001B974](../SLUS/func_8001B974.c) | `gfx_before_present_do_nothing` | Does nothing: an empty slot called just before a finished picture is shown. |
| [SLUS 8001B97C](../SLUS/func_8001B97C.c) | `gfx_after_view_do_nothing` | Does nothing: an empty slot called after the objects of a view have been drawn. |
| [SLUS 8001B984](../SLUS/func_8001B984.c) | `gfx_begin_race_view` | At the start of drawing one player's view in a race, loads that view's camera placement into the 3D hardware and, with rivals on the road, picks which cars get their full model. |
| [SLUS 8001BA2C](../SLUS/func_8001BA2C.c) | `gfx_add_part_draw_order` | Moves one piece of a 3D model forward or back in the drawing order by a given amount. |
| [SLUS 8001BA6C](../SLUS/func_8001BA6C.c) | `gfx_setup_race_scene` | Prepares the screen and the 3D view for a race: screen mode, view distance, no automatic background fill, picture pace and button repeat, with room for many more flat pictures in the championship ending scene. |
| [SLUS 8001BB18](../SLUS/func_8001BB18.c) | `gfx_update_race_textures` | Between two race pictures, refreshes images in video memory: mud spots on the car, lamp colours, and checks whether the sun is in sight. Skipped while a part of the game is loading. |
| [SLUS 8001BB74](../SLUS/func_8001BB74.c) | `gfx_set_part_draw_order` | Sets the drawing order of one piece of a 3D model, so for example wheels and glass come out in front of or behind the body. |
| [SLUS 8001BBA8](../SLUS/func_8001BBA8.c) | `gfx_get_part_draw_order` | Reads the drawing order of one piece of a 3D model; zero if the piece has no model. |
| [SLUS 8001BBDC](../SLUS/func_8001BBDC.c) | `gfx_set_part_blend_mode` | Chooses how the see-through surfaces of one model piece, such as car glass, mix with what is behind them. |
| [SLUS 8001CB28](../SLUS/func_8001CB28.c) | `gfx_is_split_stacked` | Says whether the two-player split screen puts the views one above the other instead of side by side. |
| [SLUS 8001CB40](../SLUS/func_8001CB40.c) | `gfx_set_split_stacked` | Saves whether the two-player split screen puts the views one above the other or side by side. |
| [SLUS 8001CDCC](../SLUS/func_8001CDCC.c) | `gfx_get_screen_offset_x` | Gives the saved left-right position of the picture on the TV. |
| [SLUS 8001CDDC](../SLUS/func_8001CDDC.c) | `gfx_get_screen_offset_y` | Gives the saved up-down position of the picture on the TV. |
| [SLUS 80024744](../SLUS/func_80024744.c) | `gfx_alloc_polygon_buffers` | Reserves the two memory areas where the shapes of each picture are written, one per picture; if there is not enough room it takes the largest gap left and splits it in two. |
| [SLUS 8002482C](../SLUS/func_8002482C.c) | `gfx_set_video_mode` | Sets the picture size from a table of screen modes and prepares the two picture buffers, blanking the screen meanwhile; tall modes use the interlaced picture. |
| [SLUS 80024B18](../SLUS/func_80024B18.c) | `gfx_change_screen_mode` | Switches the screen to another mode: waits for the drawing to finish, resets the graphics chip, sets the new size and rebuilds the drawing limits of both pictures. |
| [SLUS 80024C28](../SLUS/func_80024C28.c) | `gfx_present_frame` | Finishes a picture: waits for the drawing to end and for the right moment, puts it on screen, then prepares the other picture buffer for the next one. |
| [SLUS 80024FAC](../SLUS/func_80024FAC.c) | `gfx_redisplay_last_frame` | Shows the last prepared picture again without starting a new one, keeping the same pace as normal frames. |
| [SLUS 80025140](../SLUS/func_80025140.c) | `gfx_set_screen_position` | Moves the whole picture on the television, sideways and up or down: the screen-centring adjustment. |
| [SLUS 8002515C](../SLUS/func_8002515C.c) | `gfx_set_frame_interval` | Sets how many screen refreshes each picture lasts, and so the pace of the game, and restarts the count from now. |
| [SLUS 80025188](../SLUS/func_80025188.c) | `gfx_set_background_dimmed` | Turns the automatic background fill on or off and sets its colour, darkened to 60 percent of what is asked. |
| [SLUS 800252A4](../SLUS/func_800252A4.c) | `gfx_set_background_color` | Turns the automatic background fill on or off and sets its colour, with each part rounded to steps of 8. |
| [SLUS 80025350](../SLUS/func_80025350.c) | `gfx_enable_background_fill` | Turns the automatic background fill on or off and hands back the previous setting so it can be restored. |
| [SLUS 80025378](../SLUS/func_80025378.c) | `gfx_set_polygon_buffer_size` | Reserves the two areas for the shapes of each picture with a new size, chosen by whoever calls. |
| [SLUS 80025398](../SLUS/func_80025398.c) | `gfx_free_polygon_buffers` | Waits for the drawing to finish, then gives back the two memory areas of the shapes, leaving room for a loading job; it says how big they were. |
| [SLUS 80025404](../SLUS/func_80025404.c) | `gfx_measure_frame_time` | Measures how long the last picture took, as a fraction of one screen refresh, by counting the screen lines passed since the previous picture was shown. |
| [SLUS 80025454](../SLUS/func_80025454.c) | `gfx_restore_polygon_buffers` | Reserves again the two areas for the shapes of each picture, with the same size as before, after a loading job has borrowed the memory. |
| [SLUS 80025484](../SLUS/func_80025484.c) | `gfx_clear_screen_textures` | Empties the short list of textures that take their image from the picture itself and must be switched at every picture. |
| [SLUS 80025490](../SLUS/func_80025490.c) | `gfx_set_draw_list_shortening` | Turns on or off a clean-up that removes the empty steps from the drawing list before it is sent to the graphics chip. |
| [SLUS 8002AB64](../SLUS/func_8002AB64.c) | `gfx_queue_sprite` | Adds a flat picture placed in the 3D world (raindrop, snowflake, smoke, firework) to the list to draw, turned, mirrored, tinted and darkened as asked. |
| [SLUS 8002AF54](../SLUS/func_8002AF54.c) | `gfx_create_sprite_list` | Reserves room for the list of flat pictures to draw in the 3D world and empties it. |
| [SLUS 8002AFC8](../SLUS/func_8002AFC8.c) | `gfx_free_sprite_list` | Gives back the memory of the list of flat pictures drawn in the 3D world. |
| [SLUS 8002B01C](../SLUS/func_8002B01C.c) | `gfx_set_fog` | Sets the fog: the distance where it begins, the distance where it is full, its colour and strength, and prepares the 256 shades in between. |
| [SLUS 8002B254](../SLUS/func_8002B254.c) | `gfx_set_view_scale` | Prepares the stretch that fits the 3D picture to the screen, flipping it left-right or upside down if asked, and gives it to all five screen layouts (full, halves). |
| [SLUS 8002B3B0](../SLUS/func_8002B3B0.c) | `gfx_set_up_lens` | Sets the game's lens: how wide the view is, how near things are cut off, where the fog lies, and whether the picture is mirrored, as with the mirror cheat. |
| [SLUS 8002B57C](../SLUS/func_8002B57C.c) | `gfx_set_view_window` | Places one player's view on the screen: its rectangle and centre in each of the two picture buffers, cut so that it never leaves the buffer. |
| [SLUS 8002B754](../SLUS/func_8002B754.c) | `gfx_setup_view_layouts` | Prepares the five possible picture areas: full screen, top and bottom halves, left and right halves, each with its own drawing limits and depth list for both picture buffers. |
| [SLUS 8002BA74](../SLUS/func_8002BA74.c) | `gfx_draw_model_tree` | Draws a model and everything attached to it (body, wheels, parts), skipping what is hidden in this view or outside the picture, each at its own brightness. |
| SLUS 8002BC80 | `gfx_draw_stage_view` | Draws one view of the stage: picks the track squares in sight, draws sky and cars, then roadside objects, then the ground, limiting each so the drawing memory never runs out. |
| [SLUS 8002C478](../SLUS/func_8002C478.c) | `gfx_draw_scene` | Draws one complete 3D view from a given camera: updates positions, draws the stage or just the models, then particles, marks and the last touches, inside that view's part of the screen. |
| [SLUS 8002C758](../SLUS/func_8002C758.c) | `gfx_set_draw_distance` | Sets how far away things are still drawn, never beyond the distance chosen when the view was set up. |
| [SLUS 8002C7AC](../SLUS/func_8002C7AC.c) | `gfx_set_zoom` | Sets the zoom of the 3D view: a bigger number magnifies more. It is multiplied by the screen width to get the lens distance. |
| [SLUS 8002C7EC](../SLUS/func_8002C7EC.c) | `gfx_set_near_sorting_distance` | Sets the distance, a little short of the player's car, below which roadside objects are layered over each other by a different rule. |
| [SLUS 8002C808](../SLUS/func_8002C808.c) | `gfx_count_model_points` | Counts the corner points of a 3D model by finding the highest point number its faces use. |
| [SLUS 8002C900](../SLUS/func_8002C900.c) | `gfx_count_model_textures` | Counts the textures a model uses by finding the highest texture number on its three-sided faces, over all the versions of the model. |
| [SLUS 8002C984](../SLUS/func_8002C984.c) | `gfx_set_before_draw_hooks` | Registers two optional routines the drawing code calls just before each piece: one for models such as cars, one for pieces of the stage. |
| [SLUS 8002C998](../SLUS/func_8002C998.c) | `gfx_reset_scene_drawing` | Puts 3D drawing back to its starting state: picture areas prepared, standard position and light settings, no extra routines registered. |
| SLUS 8002CC0C | `gfx_load_draw_position` | Tells the 3D chip where the next piece to draw stands. |
| SLUS 8002CC2C | `gfx_load_draw_rotation` | Tells the 3D chip which way the next piece to draw is turned. |
| [SLUS 8002CCC0](../SLUS/func_8002CCC0.c) | `gfx_get_zoom` | Says how strong the zoom of the 3D view is now. |
| [SLUS 8002CCD0](../SLUS/func_8002CCD0.c) | `gfx_update_node_position` | Works out where a part of the scene really stands from its own position and that of what it is attached to, and which track square it is in. Only if something moved. |
| [SLUS 8002CE34](../SLUS/func_8002CE34.c) | `gfx_free_all_scene_nodes` | Clean-up job: frees every object of the 3D scene, with the model, light or camera data each one holds. |
| [SLUS 8002CF50](../SLUS/func_8002CF50.c) | `gfx_create_scene_node` | Creates a new empty object of the 3D scene and attaches it under another one, last in line. |
| [SLUS 8002D0A0](../SLUS/func_8002D0A0.c) | `gfx_turn_and_shift_node` | Turns an object of the 3D scene around its own three axes and shifts it by a given amount. |
| [SLUS 8002D82C](../SLUS/func_8002D82C.c) | `gfx_attach_loaded_node` | Attaches a just-loaded model part under another object of the scene, last in line; with nothing to attach to, places it at the origin. |
| [SLUS 8002D8AC](../SLUS/func_8002D8AC.c) | `gfx_set_node_content` | Says what an object of the 3D scene is (model, light or camera) and hands it the matching data. |
| [SLUS 8002D8B8](../SLUS/func_8002D8B8.c) | `gfx_update_scene_tree` | Before drawing, goes through the scene and its attached parts, updates positions and marks what this view should draw, leaving out things on track squares out of sight. |
| [SLUS 8002DA1C](../SLUS/func_8002DA1C.c) | `gfx_place_node_from_base` | Puts an object of the 3D scene back to its base position, then turns and shifts it by the given amounts. |
| [SLUS 8002DB1C](../SLUS/func_8002DB1C.c) | `gfx_set_node_rotation` | Sets which way an object of the 3D scene is turned, measured from its base direction, without moving it. Used for the steering wheel, wipers and the driver's head. |
| [SLUS 8002DC18](../SLUS/func_8002DC18.c) | `gfx_set_node_position` | Sets where an object of the 3D scene stands, relative to what it is attached to. |
| [SLUS 8002DC70](../SLUS/func_8002DC70.c) | `gfx_move_node_to_parent` | Takes an object off what it is attached to and attaches it to something else, for example wheels taken off the car body. |
| [SLUS 8002DD04](../SLUS/func_8002DD04.c) | `gfx_free_scene_node` | Removes an object from the 3D scene with everything attached to it, and frees its memory. |
| [SLUS 8002DE58](../SLUS/func_8002DE58.c) | `gfx_find_node_by_part` | Finds a part of a model by its part number, such as a wheel or the steering wheel. |
| [SLUS 8002DECC](../SLUS/func_8002DECC.c) | `gfx_create_scene_root` | Creates the top object of a 3D scene, the one everything else hangs from and that is never hidden for being out of sight. |
| [SLUS 8002DF10](../SLUS/func_8002DF10.c) | `gfx_mark_node_changed` | Notes that an object of the 3D scene and all it is attached to have changed, so their positions are worked out again before drawing. |
| [SLUS 8002DF40](../SLUS/func_8002DF40.c) | `gfx_register_loaded_node` | Adds one object that came ready-made from a model file to the list of all objects in the 3D world, unless it is already in it. |
| [SLUS 8002DF94](../SLUS/func_8002DF94.c) | `gfx_set_part_draw_flags` | Switches on drawing options for one 3D part; option 1 makes it visible from both sides, as used for panels torn off a car. |
| [SLUS 8002DFE8](../SLUS/func_8002DFE8.c) | `gfx_clear_part_draw_flags` | Switches off drawing options for one 3D part; the car set-up uses it so that some parts are drawn only from their front side. |
| [SLUS 8002E03C](../SLUS/func_8002E03C.c) | `gfx_set_part_fixed_brightness` | Gives one 3D part a brightness of its own that ignores the lights of the scene; two parts of each car get it, one full and one half. |
| [SLUS 8002E090](../SLUS/func_8002E090.c) | `gfx_set_object_brightness` | Sets how bright an object and the parts attached to it are drawn, used to darken a car in the shade. |
| [SLUS 8002E338](../SLUS/func_8002E338.c) | `gfx_set_part_list_visibility` | Chooses on which players' screens a row of 3D parts, and everything attached to them, is shown. |
| [SLUS 8002E3A0](../SLUS/func_8002E3A0.c) | `gfx_set_object_visibility` | Chooses on which players' screens an object and all the parts attached to it are shown. |
| [SLUS 8002E418](../SLUS/func_8002E418.c) | `gfx_update_view_matrix` | If the camera has moved, works out again how the world must be turned and shifted to be seen from it. |
| [SLUS 8002E454](../SLUS/func_8002E454.c) | `gfx_create_camera` | Creates a camera in the 3D world, attached to a given object, with a starting position and angle. |
| [SLUS 8002E510](../SLUS/func_8002E510.c) | `gfx_free_camera_record` | Throws away the small record that belongs to a camera when the camera is removed. |
| [SLUS 8002E548](../SLUS/func_8002E548.c) | `gfx_queue_world_triangle_packed` | Adds one loose triangle, such as a piece of skid mark or a raindrop, to the list drawn at the end of the view; the corners arrive already in short form. |
| [SLUS 8002E6F4](../SLUS/func_8002E6F4.c) | `gfx_queue_world_triangle` | Adds one loose triangle, such as a spark, a paint chip or a car's shadow, to the list drawn at the end of the view. |
| SLUS 8002E94C | `gfx_draw_queued_triangles` | Draws all the loose triangles collected for this view (sparks, skid marks, shadows, rain, light on the ground) and empties the list. |
| [SLUS 8002EC6C](../SLUS/func_8002EC6C.c) | `gfx_draw_screen_triangle` | Draws one plain coloured triangle straight on the screen; the needle of the rev counter is made of these. |
| [SLUS 8002ED38](../SLUS/func_8002ED38.c) | `gfx_set_triangle_depth_offset` | Sets how far forward or back the next loose triangles are sorted against the rest of the scene, and returns the previous value. |
| [SLUS 8002ED48](../SLUS/func_8002ED48.c) | `gfx_queue_triangle_like_last` | Adds another loose triangle with new corners but the same colour and picture as the one before, a short cut for rain and skid marks. |
| [SLUS 8002EE24](../SLUS/func_8002EE24.c) | `gfx_queue_vertex_triangle` | Turns three corners, each with its own place, colour and picture position, into one loose triangle for the end-of-view list. |
| [SLUS 8002EFDC](../SLUS/func_8002EFDC.c) | `gfx_draw_glow_reflection` | Draws the reflection of a lamp on the road: a streak that starts on the ground under the lamp, fading as the lamp gets higher. |
| [SLUS 8002F2D4](../SLUS/func_8002F2D4.c) | `gfx_draw_glow_on_ground` | Draws the pool of light a lamp throws on the ground beneath it, weaker the higher the lamp is. |
| [SLUS 8002F650](../SLUS/func_8002F650.c) | `gfx_draw_glows` | Draws every glowing lamp for one view: car lamps, starting lights and cheat shots, brighter when they face the camera, with their light and reflection on the ground. |
| [SLUS 8002FBB0](../SLUS/func_8002FBB0.c) | `gfx_alloc_glows` | Reserves room for the glowing lamps of a race, as many as asked, and arranges for it to be given back at the end. |
| [SLUS 8002FC2C](../SLUS/func_8002FC2C.c) | `gfx_clear_glows` | Removes all the glowing lamps, leaving their places free. |
| [SLUS 8002FC70](../SLUS/func_8002FC70.c) | `gfx_move_glow` | Moves a glowing lamp and turns it the way it faces; either part can be left unchanged. |
| [SLUS 8002FCC0](../SLUS/func_8002FCC0.c) | `gfx_create_glow` | Creates one glowing lamp: where it is, where it faces, its size, pictures, brightness and the object it is fixed to. |
| [SLUS 8002FDF0](../SLUS/func_8002FDF0.c) | `gfx_switch_glow` | Switches a glowing lamp on or off. |
| [SLUS 8002FE04](../SLUS/func_8002FE04.c) | `gfx_set_glow_ground` | Tells a glowing lamp what ground is under it and how strongly that ground mirrors it. |
| [SLUS 8002FE48](../SLUS/func_8002FE48.c) | `gfx_set_glow_brightness` | Sets how bright a glowing lamp is; at zero it is not drawn. |
| [SLUS 8002FE5C](../SLUS/func_8002FE5C.c) | `gfx_free_glows` | Gives back the memory of the glowing lamps when the race closes. |
| [SLUS 80030C20](../SLUS/func_80030C20.c) | `gfx_free_model` | Takes a 3D model out of a list and gives its memory back. |
| [SLUS 80030DD4](../SLUS/func_80030DD4.c) | `gfx_fade_palette_to_grey` | Recolours a picture's 16-colour palette towards grey by a given amount, from full colour to black and white. Black never becomes see-through by mistake. |
| [SLUS 80031044](../SLUS/func_80031044.c) | `gfx_move_model_textures` | Makes a model and all its parts look for their pictures in another place of the video memory, so two cars can each have their own paint. |
| [SLUS 800311F0](../SLUS/func_800311F0.c) | `gfx_set_palette_see_through` | Marks the colours of a 16-colour palette as solid or as able to be see-through, and builds a second palette of plain mid grey with the same outline. |
| [SLUS 800313BC](../SLUS/func_800313BC.c) | `gfx_light_scenery_model` | Bakes the stage's brightness into the colours of a scenery model when it is loaded, or paints it all one grey if asked. |
| [SLUS 8003166C](../SLUS/func_8003166C.c) | `gfx_prepare_model_file` | Makes a 3D file just read from disc ready to use: joins up its parts, adjusts the pictures' colours, lights the scenery and files away the placed objects and track squares. |
| [SLUS 800327F4](../SLUS/func_800327F4.c) | `gfx_set_colour_strength` | Sets how colourful the pictures of the next loaded models will be, from black and white to full colour. |
| [SLUS 80032804](../SLUS/func_80032804.c) | `gfx_get_colour_strength` | Tells how colourful newly loaded models are set to be; the car loader notes it before making the ghost car grey, then puts it back. |
| [SLUS 8003285C](../SLUS/func_8003285C.c) | `gfx_mark_ghost_model` | Puts a special mark on a model and all its parts; used only on the ghost car, so it is probably what makes it be drawn see-through. |
| [SLUS 800328D4](../SLUS/func_800328D4.c) | `gfx_set_flat_scenery_colour` | Turns on or off painting all the scenery loaded next in one plain grey, and sets how bright it is. |
| [SLUS 80034B7C](../SLUS/func_80034B7C.c) | `gfx_clear_video_memory` | Paints a rectangle of picture memory black, or a default area when none is given, taking extra care with the last column and the last row, which it blackens with thin lines. |
| [SLUS 80034D4C](../SLUS/func_80034D4C.c) | `gfx_queue_in_layer` | Puts one drawing order in the queue for this picture: on top of everything, behind everything, just over the 3D scene, or at an exact depth. |
| [SLUS 80034E78](../SLUS/func_80034E78.c) | `gfx_draw_plain_picture` | Draws a picture, or a part of it, on screen at its natural size, tinted and see-through if asked; one special look draws it twice, once brightening and once darkening. |
| [SLUS 80035310](../SLUS/func_80035310.c) | `gfx_draw_stretched_picture` | Draws a picture, or a part of it, stretched to fill any rectangle, optionally mirrored left-right or top-bottom, tinted and see-through if asked. |
| [SLUS 80035A58](../SLUS/func_80035A58.c) | `gfx_upload_picture` | Sends a picture from a loaded file to picture memory, with its colour table, and fills in a record of where it sits and how big it is, for drawing it later. |
| [SLUS 80035DA8](../SLUS/func_80035DA8.c) | `gfx_draw_filled_box` | Draws a rectangle filled with one colour, solid or see-through, in the chosen layer of the picture. |
| [SLUS 80036164](../SLUS/func_80036164.c) | `gfx_draw_picture_flipped` | Draws a whole flat picture at a given place on the screen, mirrored if asked, and skips it when it would fall entirely off the screen. |
| [SLUS 80036394](../SLUS/func_80036394.c) | `gfx_draw_color_box` | Draws a plain coloured rectangle, solid or see-through, in front of or behind what is already drawn; the menus use it for bars, frames and panels. |
| [SLUS 800363B4](../SLUS/func_800363B4.c) | `gfx_draw_picture_part` | Draws a chosen part of a picture into a chosen rectangle of the screen, stretching or mirroring it if asked. |
| [SLUS 80036520](../SLUS/func_80036520.c) | `gfx_set_picture_blend` | Chooses how a loaded picture mixes with what is behind it when it is see-through: half and half, added, subtracted or lightly added. |
| [SLUS 80036548](../SLUS/func_80036548.c) | `gfx_draw_picture_at` | Draws a whole flat picture at a given place on the screen, not mirrored; the car choice screens use it for the three pieces of the car photo. |
| [SLUS 80036570](../SLUS/func_80036570.c) | `gfx_load_picture` | Copies a picture and its colours from a loaded file into video memory and, unless told not to, returns a record used later to draw it. |
| [SLUS 800365BC](../SLUS/func_800365BC.c) | `gfx_reset_picture_list` | Clean-up job: forgets all the loaded pictures' records, so that the next part of the game can fill the list again from the start. |
| [SLUS 800365CC](../SLUS/func_800365CC.c) | `gfx_draw_solid_picture` | Draws a picture or a part of it at its own size, tinted with a colour and never see-through; used for the waving flag, the player figures and the stage map. |
| [SLUS 80036708](../SLUS/func_80036708.c) | `gfx_shift_next_picture` | Asks for the next picture to be stored at a shifted place in video memory, so that the paint of one car does not overwrite another's. |
| [SLUS 8003C1AC](../SLUS/func_8003C1AC.c) | `gfx_aim_light` | Works out which way a light of the 3D scene shines, either from its place towards a target or from a given direction, and hands it to the 3D chip. |
| [SLUS 8003C308](../SLUS/func_8003C308.c) | `gfx_create_light` | Creates a light in the 3D scene with its kind, colour, place and direction, attaches it to an object of the scene and switches it on. |
| [SLUS 8003C418](../SLUS/func_8003C418.c) | `gfx_free_light` | Removes a light from the 3D scene: turns its colour to black, takes it off the list of lights and gives its memory back. |
| [SLUS 8003C494](../SLUS/func_8003C494.c) | `gfx_switch_light` | Switches a light of the 3D scene on, with its own colour, or off, by making its colour black. |
| [SLUS 8003C564](../SLUS/func_8003C564.c) | `gfx_set_light_color` | Changes the colour and strength of a light already in the 3D scene, at once. |
| [SLUS 8003C5C8](../SLUS/func_8003C5C8.c) | `gfx_set_scene_ambient_color` | Sets the colour of the general light that falls on everything in the 3D scene, multiplied by the general light's strength. |
| [SLUS 8003C654](../SLUS/func_8003C654.c) | `gfx_get_scene_ambient_color` | Tells the colour chosen for the general light of the 3D scene, before its strength is applied. |
| [SLUS 8003C678](../SLUS/func_8003C678.c) | `gfx_get_light_by_index` | Finds a light of the 3D scene by its place in the list; used to add up all the lights when a 3D file is prepared. |
| [SLUS 8003C6A0](../SLUS/func_8003C6A0.c) | `gfx_count_lights` | Tells how many lights the 3D scene has. |
| [SLUS 8003C6B0](../SLUS/func_8003C6B0.c) | `gfx_set_sun_share` | Sets how strong the directional light, the sun, counts when the scenery is lit, next to the general light; the two should not add up to more than full. |
| [SLUS 8003C6E4](../SLUS/func_8003C6E4.c) | `gfx_set_ambient_level` | Sets how strong the general background light is, and lowers the sprites' share of direct light if the two together would pass full brightness. |
| [SLUS 8003C718](../SLUS/func_8003C718.c) | `gfx_get_direct_light_level` | Tells how strong the direct light (sun or headlight) is set, so models being loaded can have their colours shaded to match. |
| [SLUS 8003C728](../SLUS/func_8003C728.c) | `gfx_get_capped_direct_light` | Gives the direct light strength that still fits under full brightness once the background light is counted; flat pictures such as smoke are dimmed by it. |
| [SLUS 8003C738](../SLUS/func_8003C738.c) | `gfx_get_ambient_level` | Tells how strong the general background light is set, so models being loaded leave room for it in their colours. |
| [SLUS 8003C758](../SLUS/func_8003C758.c) | `gfx_update_particles` | Moves all the particles (dust, smoke, spray) one step: gravity, wind, bouncing on the ground, fading, growing, spinning and dying. |
| [SLUS 8003CC0C](../SLUS/func_8003CC0C.c) | `gfx_draw_particles` | Draws every live particle (smoke, dust, snow, flames): picks its picture or animation frame, size, angle, colour and place, and hands it on as a flat picture; special kinds draw themselves. |
| [SLUS 8003D010](../SLUS/func_8003D010.c) | `gfx_spawn_particle` | Creates one particle of a chosen kind at a place, with a speed, random scatter, size and colour; when all places are taken it replaces the oldest one. |
| [SLUS 8003D6F4](../SLUS/func_8003D6F4.c) | `gfx_create_particle_pool` | Reserves memory for the particles that can exist at once, marks them all unused and arranges for the memory to be given back later; does nothing if the kinds were not set first. |
| [SLUS 8003D7CC](../SLUS/func_8003D7CC.c) | `gfx_set_particle_kinds` | Tells the particle system which table of particle kinds to use and how many kinds it holds; with no table it forgets both. |
| [SLUS 8003D7F4](../SLUS/func_8003D7F4.c) | `gfx_clear_particles` | Removes every live particle at once, for example when a car is put back on the road or a run starts again. |
| [SLUS 8003D87C](../SLUS/func_8003D87C.c) | `gfx_set_particle_kind_look` | Gives one kind of particle its picture or list of animation pictures, and the special routines used when it is born, moves and is drawn. |
| [SLUS 8003D8F8](../SLUS/func_8003D8F8.c) | `gfx_kill_particle` | Marks one particle as no longer alive, so its place can be used again. |
| [SLUS 8003D910](../SLUS/func_8003D910.c) | `gfx_free_particle_pool` | Clean-up of the particles: switches them all off and gives their memory back. |
| [SLUS 8003D998](../SLUS/func_8003D998.c) | `gfx_set_particle_limit` | Sets how many particles may exist at once, without touching the memory reserved for them. |
| [SLUS 8003DC7C](../SLUS/func_8003DC7C.c) | `gfx_queue_line` | Notes down one 3D line to be drawn in this picture, with its two ends and a colour for each end; at most 32 lines, any more are dropped. |
| SLUS 8003DFC0 | `gfx_draw_queued_lines` | Draws all the 3D lines noted down for this picture, such as car aerials, solid or see-through, sorted by distance with the rest of the scene, then empties the list. |
| [SLUS 8003E264](../SLUS/func_8003E264.c) | `gfx_set_line_depth_offset` | Sets a shift in the drawing order for the next lines, on top of their real distance, and gives back the old value. |
| [SLUS 8003E274](../SLUS/func_8003E274.c) | `gfx_set_line_blend_mode` | Chooses how the next see-through lines mix with what is behind them, and gives back the old choice. |
| [SLUS 8003F7D0](../SLUS/func_8003F7D0.c) | `gfx_find_tim_palette` | Finds the colour table inside a picture in Sony's TIM format, with its place in video memory; nothing if the picture has none. |
| [SLUS 8003F840](../SLUS/func_8003F840.c) | `gfx_find_tim_pixels` | Finds the image itself inside a picture in Sony's TIM format, skipping the colour table, with its place in video memory. |
| [SLUS 800475D0](../SLUS/func_800475D0.c) | `gfx_set_shine_picture` | Chooses the picture used for the reflections on shiny things such as the car body. |
| [SLUS 8004760C](../SLUS/func_8004760C.c) | `gfx_set_shine_strength` | Sets how strong the reflections on shiny things are; at night and in the service area they are switched off. |
