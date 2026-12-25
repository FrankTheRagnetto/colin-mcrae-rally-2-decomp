# The car

How the car moves: engine, gears, steering, grip on each surface, suspension, crashes and damage.

| piece | name | what it does |
|---|---|---|
| [FRONTEND 8006588C](../FRONTEND/func_8006588C.c) | `car_clear_player_setups` | Sets the car set-up of all four players to zero: tyres, gears, springs, power split, brakes and steering. |
| [GAME 8005DB40](../GAME/func_8005DB40.c) | `car_build_lamp_colors` | Makes the lamp colours of a car for this frame from their original colours and current brightness, for each side; half as bright when a damage mark is set. |
| [GAME 8005DDB8](../GAME/func_8005DDB8.c) | `car_init_light_palettes` | Remembers the original colours of a car's lamps from video memory, then blacks them out so the car starts with all its lights off. |
| [GAME 8005DF58](../GAME/func_8005DF58.c) | `car_upload_lamp_colors` | Sends a car's freshly made lamp colours to video memory, so its lamps look lit or dark. |
| [GAME 8005DFC4](../GAME/func_8005DFC4.c) | `car_set_lights` | Switches one kind of car light on or off, separately for the left and right side. |
| [GAME 8005E034](../GAME/func_8005E034.c) | `car_get_lamp_brightness` | Tells how bright one kind of lamp is on each side of a car, halved when a damage mark is set. |
| [GAME 8005E114](../GAME/func_8005E114.c) | `car_fade_lamps` | Makes each lamp glow up quickly when switched on and die down more slowly when switched off, instead of changing at once. |
| [GAME 8005E228](../GAME/func_8005E228.c) | `car_free_lamp_records` | Gives back the memory of every car's lamp record when the race is unloaded. |
| [GAME 8005E29C](../GAME/func_8005E29C.c) | `car_alloc_lamp_records` | Reserves one lamp record for each car in the race. |
| [GAME 8005E560](../GAME/func_8005E560.c) | `car_setup_model_parts` | Finds the pieces of a car's 3D model (wheels, body parts, glass, lamps), sets their drawing order and transparency, and notes the textures used for clean, cracked and broken glass. |
| [GAME 8005EE34](../GAME/func_8005EE34.c) | `car_sort_model_parts_rivals` | In arcade races with rivals, decides for each car which of its 13 model pieces are drawn in front of which, depending on the side the camera sees. |
| [GAME 8005F438](../GAME/func_8005F438.c) | `car_sort_model_parts` | Decides which of the 13 pieces of the player's car model are drawn in front of which, depending on the side the camera sees, so that wheels and glass do not show through the body. |
| [GAME 8005FA2C](../GAME/func_8005FA2C.c) | `car_set_tyre_picture` | Chooses the picture shown on one wheel: clean, dusty or splashed tyre, or a separate picture when the wheel is seen from its other side. |
| [GAME 8005FBE4](../GAME/func_8005FBE4.c) | `car_set_glass_state` | Changes the look of one window or lamp of a car: intact, cracked or broken. |
| [GAME 8005FD64](../GAME/func_8005FD64.c) | `car_free_model_parts` | Gives back the memory that held each car's list of model pieces and textures when the race is over. |
| [GAME 8005FDF4](../GAME/func_8005FDF4.c) | `car_alloc_model_parts` | Sets aside memory, for each car, for its list of model pieces and its list of tyre and glass textures. |
| [GAME 8005FE8C](../GAME/func_8005FE8C.c) | `car_set_mud_limits` | Works out how fast each area of the car's paintwork gets muddy and how much mud it can hold, in proportion to its size. |
| [GAME 8005FFE8](../GAME/func_8005FFE8.c) | `car_queue_mud_spot` | Asks for one small mud spot at a given point of an area of the paintwork, unless that area is already full or it is not yet time for another. |
| [GAME 80060188](../GAME/func_80060188.c) | `car_scatter_mud_in_arc` | Picks a random point under a curved arc on the side of the car and puts a mud spot there, so mud builds up in the shape of spray from a wheel. |
| [GAME 800604B4](../GAME/func_800604B4.c) | `car_add_mud_from_wheel` | Adds the mud thrown by one wheel: front wheels dirty their own side of the car in an arc that grows with speed, rear wheels dirty the other areas at random. |
| [GAME 80060750](../GAME/func_80060750.c) | `car_reset_mud` | Forgets all the mud on the car and its list of paintwork areas, ready for a car that is about to be loaded. |
| [GAME 80060808](../GAME/func_80060808.c) | `car_add_mud_area` | Adds one area of the car's paintwork to the list of places that can get muddy, and puts three browns into its colours. |
| [GAME 800609C4](../GAME/func_800609C4.c) | `car_paint_mud_spots` | Paints the waiting mud spots, each about 4 by 4 dots, straight onto the car's paintwork in picture memory, so the car really gets dirtier as it drives. |
| [GAME 80060CB8](../GAME/func_80060CB8.c) | `car_clean_off_mud` | Makes a dirty car clean again: reloads its paintwork from disc and resets the mud counters. |
| [GAME 80060EE4](../GAME/func_80060EE4.c) | `car_collect_mud` | Makes the player's car get muddy: each wheel that runs faster than 30 mph on certain wet surfaces throws mud on the paintwork. |
| [GAME 8006FA4C](../GAME/func_8006FA4C.c) | `car_update_panel_visibility` | Decides in which player's view one of a car's four loose body panels is drawn, and hides it for good once it has fallen off. |
| [GAME 8006FBB0](../GAME/func_8006FBB0.c) | `car_reset_loose_panels` | Puts a car's four hinged body panels back in their fixed place, so none is hanging loose any more. |
| [GAME 8006FCA8](../GAME/func_8006FCA8.c) | `car_attach_loose_panel` | Ties a body panel of the model to a free loose-panel record and saves its starting placement and direction, ready to swing. |
| [GAME 8006FDC0](../GAME/func_8006FDC0.c) | `car_start_loose_panel` | Makes one damaged body panel come loose: picks its hinge point for this car model, how heavily it swings and which movement it follows. |
| [GAME 800704B8](../GAME/func_800704B8.c) | `car_throw_off_panel` | Tears a hanging body panel off the car: gives it a launch speed from the force that hit it, steers it away from the bodywork, and lets it spin about its own centre. |
| [GAME 80070740](../GAME/func_80070740.c) | `car_compute_panel_flutter` | Works out how much loose body panels rattle: more with speed, varying with where the car is on the road, and never jumping suddenly. |
| [GAME 800708F8](../GAME/func_800708F8.c) | `car_place_loose_panel` | Puts a loose body panel in its place for this moment: turned about its hinge and moved along by its own flying speed. |
| [GAME 800709F0](../GAME/func_800709F0.c) | `car_rattle_front_panel` | Shakes the loose panel at the front, most likely the bonnet, up and down on its hinge while the car is moving; it never opens or falls off here. |
| [GAME 80070B38](../GAME/func_80070B38.c) | `car_drop_bumper_side` | Once a loose bumper is damaged beyond 80 percent, frees one end of it so that it hangs from the other; the damage of the two wheels beside it decides which end. |
| [GAME 80070C24](../GAME/func_80070C24.c) | `car_scrape_bumper_sparks` | Throws out sparks or bits where the hanging end of a bumper drags along a hard surface, stronger the faster it slides. |
| [GAME 80070EB0](../GAME/func_80070EB0.c) | `car_swing_loose_bumper` | Moves the loose rear bumper: it rattles, then hangs from one end and swings with the car's jolts and the road, scrapes, and is finally torn off. |
| [GAME 80071DE0](../GAME/func_80071DE0.c) | `car_swing_loose_rear_part` | Moves a small loose part at the rear that hangs from one side: it swings with the car's jolts, stops against the body, and flies off on a hard knock once badly damaged. |
| [GAME 800727D8](../GAME/func_800727D8.c) | `car_swing_loose_tailgate` | Moves the loose rear lid, most likely the boot or tailgate: it flaps open and shut with bumps and braking, bounces when it slams, and opens only so far. |
| [GAME 80072E84](../GAME/func_80072E84.c) | `car_check_panels_come_loose` | Checks the damage on four areas of the bodywork and makes the matching panel come loose when it is too high. |
| [GAME 80072FA0](../GAME/func_80072FA0.c) | `car_update_loose_parts` | Every tick, for every car, lets damaged panels come loose, swings the ones that are hanging, and moves the aerials. |
| [GAME 80073130](../GAME/func_80073130.c) | `car_lay_aerial_on_ground` | When the car is upside down, an aerial breaks off: it is laid flat on the ground at that spot and marked as lost. |
| [GAME 80073380](../GAME/func_80073380.c) | `car_bend_aerial` | Makes one aerial sway like a spring from the car's movement and the wind. |
| [GAME 80073538](../GAME/func_80073538.c) | `car_update_aerials` | Every tick, sways the aerials of each car, or breaks them if the car is lying on its roof. |
| [GAME 800737D4](../GAME/func_800737D4.c) | `car_draw_aerial` | Draws one of a car's aerials as a thin line: bent into a curve of three pieces while it stands, a single straight piece on the ground once broken off; it fades out between 10 and 50 metres from the camera. |
| [GAME 80073E78](../GAME/func_80073E78.c) | `car_draw_all_aerials` | Draws the aerials of every car in one player's picture; skipped for the ghost car, when there are rival cars, and for cars out of sight. |
| [GAME 80074060](../GAME/func_80074060.c) | `car_remove_fallen_panels` | When the race is cleaned up, deletes the body panels that have come off the cars and are lying loose in the world. |
| [GAME 8007413C](../GAME/func_8007413C.c) | `car_init_loose_panel_tables` | Fills the small tables for the four body panels that can come loose: which model piece, which damage area, and how much damage it takes. |
| [GAME 800741E4](../GAME/func_800741E4.c) | `car_load_aerial_data` | Finds, in each car's own data file, the part about its aerials: how many there are, where they stand, their direction and length. |
| [GAME 800742C8](../GAME/func_800742C8.c) | `car_reset_loose_panel_counter` | Sets one counter linked to the loose body panels back to zero; nothing seen ever raises it, so it looks like a leftover. |
| [GAME 800742D4](../GAME/func_800742D4.c) | `car_clear_loose_panels` | Empties the records of the body panels that can come loose, for all cars, before a race. |
| [GAME 800743BC](../GAME/func_800743BC.c) | `car_register_loose_panel` | Remembers which piece of a car's 3D model is each of the four panels that can come loose. |
| [GAME 80074414](../GAME/func_80074414.c) | `car_reset_aerial` | Straightens one aerial of a car and sets whether it is already broken off. |
| [GAME 80074460](../GAME/func_80074460.c) | `car_get_loose_panel_node` | Hands back the piece of the 3D model that is a given loose panel of a given car. |
| [GAME 80074490](../GAME/func_80074490.c) | `car_get_loose_panel_piece` | Tells which piece of the car model a given loose panel is. |
| [GAME 800744A8](../GAME/func_800744A8.c) | `car_alloc_panels_and_aerials` | Reserves the memory for the loose panels and the aerials of all the cars in the race. |
| [GAME 80074570](../GAME/func_80074570.c) | `car_free_panels_and_aerials` | Gives back the memory of the loose panels and aerials when the race ends. |
| [GAME 80074650](../GAME/func_80074650.c) | `car_hit_wall_end` | Handles a car running into the end of a wall: pushes it back out along the way it came and bounces it off. |
| [GAME 80075068](../GAME/func_80075068.c) | `car_check_wall_ends` | Checks both ends of a wall and lets the car crash into whichever is within its reach. |
| [GAME 80075300](../GAME/func_80075300.c) | `car_is_clear_of_wall_height` | Tells whether a car passes completely over or under a wall, so it cannot hit it. |
| [GAME 800753E0](../GAME/func_800753E0.c) | `car_check_two_sided_wall` | Tells whether a car is close enough to the line of a wall that is solid from both sides, and from which side it is coming. |
| [GAME 800754D4](../GAME/func_800754D4.c) | `car_check_one_sided_wall` | Tells whether a car is close enough to a wall that is solid from one side only; coming from the back it is let through. |
| [GAME 800755E4](../GAME/func_800755E4.c) | `car_find_corners_past_wall` | Finds which of the car's four corners have crossed a wall and how deep each one is. |
| [GAME 800759B8](../GAME/func_800759B8.c) | `car_apply_hit` | Gives a car the push and the spin of a crash; a hard enough hit sends it tumbling. |
| [GAME 80076000](../GAME/func_80076000.c) | `car_hit_wall` | Handles a car running into a wall: pushes it out, bounces it, slows it by scraping and throws sparks on some kinds of wall. |
| [GAME 80076874](../GAME/func_80076874.c) | `car_is_crossing_line` | Tells whether a car is touching or crossing an invisible line, without bouncing off it. |
| [GAME 80076970](../GAME/func_80076970.c) | `car_apply_rough_ground` | Shakes a car on rough or soft ground: each wheel gets a bump of up to 0.4 units, bigger with speed, and the car loses 3% of its speed every tick. |
| [GAME 80076B68](../GAME/func_80076B68.c) | `car_check_walls` | Tests a car against the invisible lines around it: most are walls it bounces off or scrapes, others are rough ground, or put the car back on the road at once or after 25 ticks. |
| [GAME 8007F028](../GAME/func_8007F028.c) | `car_prepare_for_race` | Gets the cars ready when a race loads: frees the drawing buffers to make room, loads and sets up every car, then reserves the drawing buffers again. |
| [GAME 8007F178](../GAME/func_8007F178.c) | `car_unload_after_race` | On leaving or changing a race, silences every sound and undoes everything set up since the cars began loading, which frees the cars. |
| [GAME 8007F1A8](../GAME/func_8007F1A8.c) | `car_create_all` | Creates every car in the race: counts players, rivals and the ghost, clears the car records, loads each car, then resets damage and tyre dirt; stops if one fails to load. |
| [GAME 80080440](../GAME/func_80080440.c) | `car_free_models` | Removes all the cars' 3D models from the scene and gives back the memory their files took. |
| [GAME 800804F8](../GAME/func_800804F8.c) | `car_count_needed` | Counts how many cars the race needs: the players, any rivals or head-to-head opponent, plus one for the ghost car in a time trial. |
| [GAME 80080580](../GAME/func_80080580.c) | `car_get_slot_model` | Tells which car model was loaded for a given place in the race. |
| [GAME 800805F0](../GAME/func_800805F0.c) | `car_get_start_position` | Gives the spot on the ground where a given car starts the stage. |
| [GAME 80080628](../GAME/func_80080628.c) | `car_get_start_rotation` | Gives the direction the cars face at the start of the stage, the same for every car. |
| [GAME 80080638](../GAME/func_80080638.c) | `car_get_data_section` | Finds one numbered section inside a car's data block, such as its on-car camera spots. |
| [GAME 80080694](../GAME/func_80080694.c) | `car_get_model_info` | Gives the record of the 3D model loaded for a car: which car it is, its main and body models, and the detail version used. |
| [GAME 800806A8](../GAME/func_800806A8.c) | `car_set_detail_level` | Switches one car between its detailed model (body and four wheels) and its simple stand-in, or hides both when the car is marked hidden. |
| [GAME 80080788](../GAME/func_80080788.c) | `car_place_at_start` | Puts a car on the start line facing the right way, loads its physical figures and settles it on the ground. |
| [GAME 8008085C](../GAME/func_8008085C.c) | `car_balance_head_to_head_power` | In two-player head-to-head arcade races, with the help switched on, gives the car behind a little more engine pull and the car in front a little less; the further apart they are, the stronger the help. |
| [GAME 80080A08](../GAME/func_80080A08.c) | `car_set_suspension` | Turns the suspension choice made before the stage (0 to 100) into the car's numbers: how stiffly the body resists leaning, how high it sits and how much of the bumps it feels. |
| [GAME 80080B84](../GAME/func_80080B84.c) | `car_set_gear_ratios` | Loads one of five gearboxes, from short gears (quick pull, low top speed) to long gears (high top speed); shorter gearboxes also get a touch more engine pull. |
| [GAME 80080DA8](../GAME/func_80080DA8.c) | `car_bounce_rev_limiter` | Makes the engine stutter when it hits its top revs: the limit is dropped and let back up over the next three ticks, and the result is what the rev counter shows. |
| [GAME 80080E64](../GAME/func_80080E64.c) | `car_apply_steering` | Turns the car's nose the way the front wheels point, more at higher speed but never faster than a fixed limit, pushes the front sideways, and slows the car when the ground suddenly gets steeper. |
| [GAME 8008141C](../GAME/func_8008141C.c) | `car_resist_sudden_slopes` | When a wheel, or a corner of a rolling car, runs into ground that suddenly tilts by more than 10 degrees, pushes back against the car, harder the sharper the change. |
| [GAME 80081878](../GAME/func_80081878.c) | `car_check_rollover` | Decides whether the car tips over: sliding sideways too fast for the surface makes it lean, and beyond a limit it starts to roll; standing on ground steeper than 30 degrees tips it too. |
| [GAME 80081E48](../GAME/func_80081E48.c) | `car_attach_models` | Connects a car to its 3D models, body and four wheels, prepares its breakable parts and makes sure they are in the scene that gets drawn. |
| [GAME 80081FC0](../GAME/func_80081FC0.c) | `car_aim_wheels` | Works out which way the front and rear wheels point this tick: the rear follows the body with a small delay, the front adds the steering angle, and damaged steering makes it wander. |
| [GAME 800823E0](../GAME/func_800823E0.c) | `car_find_ground_slope` | Works out the slope of the ground under the car from the ground height below its four lowest corners. |
| [GAME 800827E4](../GAME/func_800827E4.c) | `car_compute_grip_limits` | Works out how hard the ground pushes on each wheel or body corner, and from that how much grip each can give before and after it starts sliding, depending on surface and tyre. |
| [GAME 80082D3C](../GAME/func_80082D3C.c) | `car_shape_roof_corners` | Pulls in the four top corners of the car's box so that it has the shape of a cabin, not of a brick, for when it rolls or hits something. |
| [GAME 80082F7C](../GAME/func_80082F7C.c) | `car_update_body_corners` | Works out where the eight corners of the car's box are in the world, from its position and the way it is turned. |
| [GAME 80083390](../GAME/func_80083390.c) | `car_update_corner_speeds` | Works out how fast each of the eight corners of the car is moving, from the car's speed and its spin. |
| [GAME 80083938](../GAME/func_80083938.c) | `car_move_body` | Adds up everything pushing on the car, gravity, grip, air drag, knocks and slopes, then changes its speed and spin and moves and turns it for this tick. |
| [GAME 80084880](../GAME/func_80084880.c) | `car_drive_wheels` | Works out the engine's pull from throttle, revs and engine damage, multiplies it by the gear and shares it between front and rear wheels, then runs the tyres. |
| [GAME 80084A54](../GAME/func_80084A54.c) | `car_update_wheel_dig_in` | Tracks how much each wheel has been slipping on the same surface: it builds up gradually, drops at once when the slip drops, and restarts on a new surface; it adds grip as the tyre digs in. |
| [GAME 80084BC0](../GAME/func_80084BC0.c) | `car_update_engine_revs` | Sets the engine speed for this tick: from the wheels when in gear, from the throttle in neutral, with a scripted rev-up when one is asked for, and never above the engine's limit. |
| [GAME 80084F48](../GAME/func_80084F48.c) | `car_scrape_body` | When the car is not standing on its wheels, slows every corner of the body that is touching the ground, as if it were scraping along on its side or roof. |
| [GAME 80085104](../GAME/func_80085104.c) | `car_count_wheels_on_ground` | Checks which of the four wheels touch the ground, counts them, and splits the car's weight between those that do. |
| [GAME 8008527C](../GAME/func_8008527C.c) | `car_lock_axle_wheels` | Keeps the two wheels of the same axle turning together: if their speeds differ too much, both get the average. |
| [GAME 80085328](../GAME/func_80085328.c) | `car_compute_tyre_forces` | Works out, for each wheel, how fast it spins under engine and brakes, how much it slips, and the push the tyre gives the car: past the peak grip the tyre lets go and only the lower sliding grip is left. |
| [GAME 800868DC](../GAME/func_800868DC.c) | `car_update_suspension` | Moves each wheel's suspension one step as a spring with a damper, pushed by bumps in the ground, and stops it at its lower limit. |
| [GAME 80086B4C](../GAME/func_80086B4C.c) | `car_follow_ground_with_wheels` | Lets each wheel reach down to the ground, works out how unevenly the four wheels are loaded, shakes them on rough surfaces, then moves the suspension. |
| [GAME 800870DC](../GAME/func_800870DC.c) | `car_update_on_wheels` | Keeps a normally driving car on the road: finds the ground under the wheels, tilts the body to the slope, lets it take off over crests, and declares it rolling over if it leans too far from the ground. |
| [GAME 80087A40](../GAME/func_80087A40.c) | `car_update_rolling_over` | Handles a car that is rolling or crashing: hits of body corners on the ground, a car stuck on its roof, side or nose, the request to put it back on the road, and the return to normal driving once upright. |
| [GAME 800886FC](../GAME/func_800886FC.c) | `car_find_touching_corners` | Checks which of the eight corners of the car's box touch the ground, lists them, and notes when the whole car is in the air. |
| [GAME 80088798](../GAME/func_80088798.c) | `car_lift_out_of_ground` | Raises the whole car just enough that its deepest corner is no longer below the ground. |
| [GAME 800888E0](../GAME/func_800888E0.c) | `car_rest_on_ground` | Sets a rolling car exactly on the ground: raises it if a corner is buried, otherwise lowers it until the nearest touching corner rests on the ground. |
| [GAME 80088A60](../GAME/func_80088A60.c) | `car_handle_rolling_contact` | While a car rolls along the ground, notices each time it turns over onto its nose, side or roof, slows its spin, lets it settle in that position, and applies the knock and damage of hitting the ground. |
| [GAME 800898A4](../GAME/func_800898A4.c) | `car_smooth_rolling_attitude` | Softens sudden changes in how a rolling car is tilted, by moving only part of the way from the old tilt to the new one, then squares up the car's three directions. |
| [GAME 80089D0C](../GAME/func_80089D0C.c) | `car_is_reset_spot_taken` | Checks whether another car is standing on the spot of the road where this car is about to be put back. |
| [GAME 80089FEC](../GAME/func_80089FEC.c) | `car_reset_to_road` | Puts a car back on the road at the last route point it reached, moving further back if another car is in the way or that stretch is not allowed, and restarts its co-driver and camera. |
| [GAME 8008A18C](../GAME/func_8008A18C.c) | `car_place_standing_still` | Sets a car down at a given spot facing a given way, level with the ground, and wipes all its movement, spin, pedals, revs and tumbling. |
| [GAME 8008A7DC](../GAME/func_8008A7DC.c) | `car_tilt_body_on_springs` | Works out how the body sits on its four springs, leaning and rising or dropping at each corner, and builds the tilted position used to draw the bodywork. |
| [GAME 8008ACE0](../GAME/func_8008ACE0.c) | `car_update_matrices` | Copies the car's position and facing into the form used for drawing, then leans the bodywork on top of it. |
| [GAME 8008ADC0](../GAME/func_8008ADC0.c) | `car_lean_body_on_suspension` | Makes the car lean and dive: speeding up, braking and cornering push against the springs, giving the tilt of the body and the weight pressing on each wheel. It also shakes the body when the engine hits its rev limit. |
| [GAME 8008B76C](../GAME/func_8008B76C.c) | `car_split_weight_on_wheels` | Shares the car's weight among the four wheels according to how it leans. If one particular body part has been torn off, weight moves to the front wheels as speed rises. |
| [GAME 8008B984](../GAME/func_8008B984.c) | `car_wobble_damaged_wheels` | Makes damaged wheels wobble: each one turns with the car's speed and swings off centre by an amount that grows with its damage. |
| [GAME 8008BB90](../GAME/func_8008BB90.c) | `car_finish_step` | Second half of a car's step: moves it, on its wheels or tumbling after a crash, refreshes its drawn position, and fades out to put it back on the road when it needs rescuing. |
| [GAME 8008BCEC](../GAME/func_8008BCEC.c) | `car_compute_forces` | First half of every car's step: remembers where it was, reads pedals, gears and steering, then works out weight, springs, grip, engine pull and brakes, and the new engine speed. |
| [GAME 8008C50C](../GAME/func_8008C50C.c) | `car_init_specs` | Prepares a car for the stage: gives it the size, weight, engine power and rev limit of its model, then applies the player's set-up choices, the gearbox type, headlights at night and the cheats. |
| [GAME 8008D8CC](../GAME/func_8008D8CC.c) | `car_place_on_ground` | Sets a car down at its starting place: finds the ground under it, tilts it to match the slope, drops it to the right height and makes its past position equal to the present one. |
| [GAME 8008DC68](../GAME/func_8008DC68.c) | `car_update_model_matrices` | Refreshes where the car's body and its undercarriage are drawn, right after a car has been put in place or a run has been reset. |
| [GAME 8008DEAC](../GAME/func_8008DEAC.c) | `car_set_physics_rate` | Sets the length of one physics step from the number of ticks per second, so the cars move at the same speed whatever the rate. |
| [GAME 8008DEFC](../GAME/func_8008DEFC.c) | `car_engage_first_gear` | Launches a car off the line: puts it in first gear and sets the driven wheels spinning to match the engine speed. Used for cars with automatic gears. |
| [GAME 8008DFAC](../GAME/func_8008DFAC.c) | `car_sample_ground` | Finds the ground under each wheel or corner of the car: its height, slope and surface, with bumps and wheel wobble added. Also counts how long the car has been off the edge of the ground. |
| [GAME 8009207C](../GAME/func_8009207C.c) | `car_is_codriver_silenced` | Tells whether a car is marked so that its co-driver must stay quiet. |
| [GAME 800920A0](../GAME/func_800920A0.c) | `car_is_codriver_silenced_copy` | The same question as the piece just before it; its answer is thrown away by the only one who asks. |
| [GAME 80092C88](../GAME/func_80092C88.c) | `car_stub_part_fully_damaged` | Empty: does nothing. It is called when a part of a car reaches its worst damage, so something was probably removed here. |
| [GAME 80092CA0](../GAME/func_80092CA0.c) | `car_stub_after_damage_update` | Empty: does nothing. It is called once for each car at the end of the damage update, so something was probably removed here. |
| [GAME 80092CA8](../GAME/func_80092CA8.c) | `car_apply_handbrake_cheats` | Turns the handbrake into a special button for two bonus cheats: one pushes the car forward like a turbo, the other launches something ahead of the car. The real handbrake is then switched off. |
| [GAME 80092F18](../GAME/func_80092F18.c) | `car_apply_driver_controls` | Turns what the driver is pressing into car commands: engine pull from the throttle, brake force, handbrake, steering angle, gear changes, and the brake and reverse lights. |
| [GAME 800933AC](../GAME/func_800933AC.c) | `car_shift_gear_manual` | Manual gearbox: goes up or down one gear when the player asks, through neutral to reverse. A badly damaged gearbox changes slowly and can sometimes jump a gear. |
| [GAME 80093608](../GAME/func_80093608.c) | `car_check_gear_too_high` | For manual gears, notes whether a lower gear than the present one would suit the car's speed better. |
| [GAME 8009373C](../GAME/func_8009373C.c) | `car_shift_gear_automatic` | Automatic gearbox: picks the gear that keeps the engine just under its limit, waits a little between changes, and goes into reverse when you brake at a standstill. A damaged gearbox can skip a gear. |
| [GAME 80093C6C](../GAME/func_80093C6C.c) | `car_steer_analogue` | Turns the front wheels for a stick or wheel: the wheels follow the stick, closing a share of the gap each tick, with one share for turning in and another for returning to centre. |
| [GAME 80093EA0](../GAME/func_80093EA0.c) | `car_steer_digital` | Turns the front wheels for plain buttons: steering builds up while a direction is held, recentres when released, and the wheels move at most about 3 to 6 degrees per tick. |
| [GAME 800941F8](../GAME/func_800941F8.c) | `car_compute_steering_lock` | Works out how far the front wheels may turn right now: the full angle when slow, less and less as the car goes faster, never below 30 percent of it. |
| [GAME 800942E0](../GAME/func_800942E0.c) | `car_read_steering_direction` | Notes which way the steering buttons are pressed: full one way, full the other, or none. |
| [GAME 8009438C](../GAME/func_8009438C.c) | `car_compute_digital_steer_step` | Decides how much button steering is added this tick, with smaller and smaller additions as the steering gets near its limit. |
| [GAME 80094498](../GAME/func_80094498.c) | `car_ramp_digital_throttle` | Turns an on/off throttle button into a smooth push: engine force climbs to full over about 20 ticks and drops twice as fast when released. |
| [GAME 80094640](../GAME/func_80094640.c) | `car_ramp_digital_brake` | Turns an on/off brake button into a smooth push: braking climbs to full strength over about 20 ticks and stops at once when released. |
| [GAME 80094720](../GAME/func_80094720.c) | `car_ramp_handbrake` | Applies the handbrake smoothly: its force climbs to full over about 10 ticks and vanishes as soon as the button is released. |
| [GAME 800947E8](../GAME/func_800947E8.c) | `car_get_arcade_setup` | Picks the ready-made car set-up (tyres, gears, springs, power split, brakes, steering) for the arcade race being run. |
| [GAME 80094840](../GAME/func_80094840.c) | `car_get_rally_setup` | Picks a ready-made car set-up for the current rally; four of the rallies have their own and the others share one. |
| [GAME 800948C4](../GAME/func_800948C4.c) | `car_free_damage_memory` | Gives back all the memory used for car damage when the race is closed: damage records, stored knocks and the copies of the undamaged bodies. |
| [GAME 80094AD4](../GAME/func_80094AD4.c) | `car_alloc_damage_memory` | Reserves the memory for the damage of every car in the race, and arranges for it to be given back at the end. |
| [GAME 80094BC0](../GAME/func_80094BC0.c) | `car_clear_damage_history` | Empties one car's stored damage history: no remembered knocks, no worn components, no lost parts. |
| [GAME 80094DB4](../GAME/func_80094DB4.c) | `car_prepare_part_shading` | Prepares one piece of a car model for lighting: works out which way the surface of each wheel faces, or unpacks the ready-made directions for the other parts; the big-wheels cheat also makes the wheels 2.5 times larger. |
| [GAME 80095264](../GAME/func_80095264.c) | `car_init_damage` | Prepares every car's damage at the start of a race: lists its body parts, sets how fragile each component is, loads damage carried over from earlier stages and applies it. |
| [GAME 80095B28](../GAME/func_80095B28.c) | `car_build_body_outline` | Builds a simple 12-point outline of the car (floor, bonnet and boot height, roof) used to place a dent on its surface. |
| [GAME 80095CB0](../GAME/func_80095CB0.c) | `car_move_body_point` | Moves one point of the bodywork when it is dented, without letting it go further than that point is allowed to. |
| [GAME 80096068](../GAME/func_80096068.c) | `car_measure_body_dents` | Measures how bent the whole body is, from 0 (new) to 1 (wrecked), by comparing every body point with its original place. |
| [GAME 80096318](../GAME/func_80096318.c) | `car_dent_body_flat` | Dents the bodywork after hitting something flat such as a wall: points near the contact are pushed in and the area around them is crumpled. |
| [GAME 80096958](../GAME/func_80096958.c) | `car_dent_body_round` | Dents the bodywork after hitting something narrow such as a post or a corner: points around an upright line are pushed in and the edge is crumpled. |
| [GAME 80096E88](../GAME/func_80096E88.c) | `car_handle_impact` | Handles one knock to a car: plays the bang, shakes the pad, dents the body, and wears the parts near the hit according to how hard it was. |
| [GAME 80097400](../GAME/func_80097400.c) | `car_store_impact` | Remembers a knock so the same dents can be rebuilt later; up to 20 are kept, and when full the weakest one makes room for a stronger one. |
| [GAME 80097844](../GAME/func_80097844.c) | `car_unpack_impact` | Turns a stored knock back into full numbers: where it hit, in which direction and how hard. |
| [GAME 80097988](../GAME/func_80097988.c) | `car_add_zone_damage` | Adds a knock to the damage of the areas of the car near the hit; the car is divided into nine areas, three along its length by three across. |
| [GAME 80097B58](../GAME/func_80097B58.c) | `car_apply_damage_to_parts` | Turns area damage into worn components and their effects: less engine power, weaker brakes, steering that wanders, slower gear changes, shifted power split and lopsided suspension. |
| [GAME 80097F80](../GAME/func_80097F80.c) | `car_break_small_parts` | Changes the look of eight small parts (probably windows and lamps) to cracked and then broken when their wear passes two limits, with a smashing sound. |
| [GAME 800981AC](../GAME/func_800981AC.c) | `car_restore_body_shape` | Puts the bodywork back to its original shape, clears the area damage and makes the small breakable parts look whole again. |
| [GAME 8009846C](../GAME/func_8009846C.c) | `car_rebuild_damage` | Rebuilds a car's damage from the stored record: starts from a clean body, repeats every remembered knock without sound, then reloads part wear and missing parts. |
| [GAME 800986D0](../GAME/func_800986D0.c) | `car_store_final_damage` | When a player finishes, stores the state of the car (worn components, lost parts, broken lamps) in a compact form, once per race, so it can be carried to the next stage. |
| [GAME 800987E8](../GAME/func_800987E8.c) | `car_scrape_underside` | When the springs of all four wheels are past their limit and the belly meets hard ground, throws sparks, adds damage under the middle of the car, plays a scrape and slows it slightly. |
| [GAME 80098C80](../GAME/func_80098C80.c) | `car_attach_body_shapes` | Links each body part of a car to its original undamaged shape, resets the drawn part to it and measures the size of every part and of the whole body. |
| [GAME 8009917C](../GAME/func_8009917C.c) | `car_save_body_shape` | Keeps a copy of the undamaged shape of a car's body panels, point by point, so the dents can be undone later. |
| [GAME 8009957C](../GAME/func_8009957C.c) | `car_flicker_damaged_headlights` | Makes the headlights flicker once the front of the car is badly damaged: they drop to half brightness for short random moments, more often the worse the damage. |
| [GAME 800996BC](../GAME/func_800996BC.c) | `car_get_broken_lamps` | Tells whether the lamps on each of the two sides of a car are broken, so that side is no longer lit. |
| [GAME 8009971C](../GAME/func_8009971C.c) | `car_get_damage_record` | Hands back the damage record of a given car: how battered each part and wheel is. |
| [GAME 80099738](../GAME/func_80099738.c) | `car_lose_body_part` | Marks one of the four loose body panels as fallen off for good, then updates the car's worn components. |
| [GAME 80099784](../GAME/func_80099784.c) | `car_is_body_part_lost` | Says whether one of the four parts that can fall off a car (numbered 0 to 3) has already been lost. |
| [GAME 800997B8](../GAME/func_800997B8.c) | `car_clear_all_damage_history` | At race set-up, empties the stored damage history of every car and resets the timers that space out crash and scraping sounds. |
| [GAME 80099858](../GAME/func_80099858.c) | `car_clear_damage_records` | Wipes the damage records of a run of cars, so they start as new. |
| [GAME 800998DC](../GAME/func_800998DC.c) | `car_get_body_point` | Gives the present position of one point of a car's bodywork, dents included, so that lamps can move with the metal they are fixed to. |
| [GAME 80099958](../GAME/func_80099958.c) | `car_update_body_parts_visibility` | Every tick, shows or hides the four parts that can fall off a car, hiding the ones already lost. |
| [GAME 80099A24](../GAME/func_80099A24.c) | `car_check_ground_impacts` | Goes through every car in the race and checks whether it has come down hard on the ground, which adds damage, sound and vibration. |
| [GAME 80099AA4](../GAME/func_80099AA4.c) | `car_set_damage_enabled` | Chooses whether a given car can be dented and damaged. |
| [GAME 80099AB8](../GAME/func_80099AB8.c) | `car_disable_all_damage` | Turns denting off for all six cars, before the cars of the race are loaded and the right ones are turned back on. |
| [GAME 80099AE0](../GAME/func_80099AE0.c) | `car_is_damage_enabled` | Tells whether a given car can be dented. |
| [GAME 80099AFC](../GAME/func_80099AFC.c) | `car_save_damage_for_next_stage` | At the end of a stage, copies a player's car damage (knocks, wear, lost parts) into the storage that carries it to the next stage. |
| [GAME 80099CE4](../GAME/func_80099CE4.c) | `car_reset_damage_stub` | Does nothing: an empty leftover, called for each car at the end of the damage reset. |
| [GAME 80099CEC](../GAME/func_80099CEC.c) | `car_prepare_model_shading` | Goes through all the pieces of a car model and prepares each one for lighting, skipping a piece that shares its shape with the one just done. |
| [GAME 8009AA80](../GAME/func_8009AA80.c) | `car_find_box_edges_contact` | Given one edge from each of two collision boxes, works out how far one must slide in a given direction before the edges only just touch, and which edge end does it. |
| [GAME 8009AF10](../GAME/func_8009AF10.c) | `car_find_crossed_boxes_depth` | Handles two collision boxes that cross without a corner of either being inside the other: tries all pairs of sides and finds how deep they overlap. |
| [GAME 8009B270](../GAME/func_8009B270.c) | `car_push_boxes_apart` | Moves two overlapping collision boxes apart, sharing the movement between them in a given proportion. |
| [GAME 8009B580](../GAME/func_8009B580.c) | `car_collide_box_with_box` | Tests whether two upright collision boxes overlap, notes which corners touch and on which side, and separates them. Used for car against car and car against box-shaped scenery. |
| [GAME 8009BCE0](../GAME/func_8009BCE0.c) | `car_place_collision_box_corners` | Works out the four corners, seen from above, of a car's collision box from its centre, length, width and direction. |
| [GAME 8009BE74](../GAME/func_8009BE74.c) | `car_build_collision_box` | Builds the upright collision box around a car, however it is tilted or rolled, once per tick. |
| [GAME 8009C268](../GAME/func_8009C268.c) | `car_collide_box_with_cylinder` | Tests whether a car touches a round object, such as a post or a tree trunk, on a side or on a corner, and moves the car out of it. |
| [GAME 8009C83C](../GAME/func_8009C83C.c) | `car_hit_box_object` | Checks a car against a box-shaped piece of scenery and, if they touch, works out where on the car the hit is and which way it pushes back. |
| [GAME 8009CF28](../GAME/func_8009CF28.c) | `car_hit_round_object` | Checks a car against a round piece of scenery and, if they touch, works out where on the car the hit is and which way it pushes back. |
| [GAME 8009D260](../GAME/func_8009D260.c) | `car_collide_with_scenery` | Checks one car against all the scenery in the four map squares around it: solid things stop it, light things are knocked over, soft things only slow it down. |
| [GAME 8009D8A0](../GAME/func_8009D8A0.c) | `car_react_to_scenery_hit` | Applies the result of hitting scenery: stops the car's movement into the object, makes it spin, adds damage and, if the hit is hard enough, sends it into a roll. |
| [GAME 8009DF28](../GAME/func_8009DF28.c) | `car_limit_collision_spin` | Caps how much spin a collision can give a car around each of its three axes. |
| [GAME 8009E094](../GAME/func_8009E094.c) | `car_push_touching_cars` | Moves a car by the same amount as the one pushing it, then does the same to every car touching it, so a queue of cars moves together. |
| [GAME 8009E490](../GAME/func_8009E490.c) | `car_run_collisions` | Handles all the collisions of one race tick: cars against each other, then each car against the scenery and the walls beside the road. |
| [GAME 8009E664](../GAME/func_8009E664.c) | `car_restore_parts_stub` | Does nothing: an empty leftover, called when a car's fallen parts are put back. |
| [GAME 8009E674](../GAME/func_8009E674.c) | `car_get_collision_box` | Hands back the collision box of a given car. |
| [GAME 8009E698](../GAME/func_8009E698.c) | `car_start_push_chain` | After a car has been moved out of a collision, passes the same movement on to the cars touching it, leaving out the car itself and the one it hit. |
| [GAME 8009E7A0](../GAME/func_8009E7A0.c) | `car_are_cars_touching` | Says whether two cars are touching each other at this moment; in head-to-head races, touching while almost level can end the run of one of them. |
| [GAME 8009E7B0](../GAME/func_8009E7B0.c) | `car_clamp_hit_point` | Keeps the point where a car was hit within the car's own size, on each side, so a collision never pushes from outside the bodywork. |
| [GAME 8009F784](../GAME/func_8009F784.c) | `car_read_player_pad` | Turns what a player presses on the controller into the car's steering, throttle, brake, handbrake and gear requests, and handles the change-view and look-back buttons. |
| [GAME 8009FD68](../GAME/func_8009FD68.c) | `car_read_controls` | Clears a car's controls for this tick and fills them again: from the player's pad, or from the computer driver when no pad is attached to that car. |
| [GAME 8009FE7C](../GAME/func_8009FE7C.c) | `car_hold_on_start_line` | Keeps a car on the start line with the handbrake on; players can rev the engine and computer cars blip the throttle at random. |
| [GAME 800A0054](../GAME/func_800A0054.c) | `car_brake_to_stop` | Brings a car to rest after the finish: throttle off, brakes on, and its speed cut a little every tick. |
| [GAME 800A0844](../GAME/func_800A0844.c) | `car_brake_to_stop_steerable` | Brings a car to rest after the finish like the plain version, but still reads the steering, for a car being recorded or replayed. |
| [GAME 800A08F0](../GAME/func_800A08F0.c) | `car_check_visible` | Works out whether a rival-race car is out of sight in each player's view: more than 30 metres from the camera or behind it. |
| [GAME 800A0B00](../GAME/func_800A0B00.c) | `car_sort_by_physics_detail` | At the start of each tick, sorts the cars into those that get the full driving physics and the computer rivals that get a simpler, cheaper version. |
| [GAME 800A183C](../GAME/func_800A183C.c) | `car_place_body_and_wheels` | After the physics, puts each car's body in its place in the scene and works out where every wheel sits, how far it is steered, spun and bent. |
| [GAME 800A1DC8](../GAME/func_800A1DC8.c) | `car_spin_wheels` | Turns each car's wheels round by how fast they are spinning, and leaves them still when the car is parked and no pedal or handbrake is pressed. |
| [GAME 800A1FA4](../GAME/func_800A1FA4.c) | `car_reset_for_new_run` | Puts cars back to a fresh start for a new run or a replay: wipes their records but keeps their models, then sets up position, damage, tyre dirt and wheels again. |
| [GAME 800A2478](../GAME/func_800A2478.c) | `car_run_physics_step` | Moves every car by one step: records or replays controls, works out engine, grip and suspension, handles knocks and crashes, turns the wheels, moves body parts and shakes the pad. |
| [GAME 800A26F4](../GAME/func_800A26F4.c) | `car_place_wheels` | Places and turns the four wheels of every car in the picture: steering, spin, suspension height, and narrower wheels on certain tyres. |
| [GAME 800A2FF8](../GAME/func_800A2FF8.c) | `car_has_narrow_tyres` | Tells whether a car runs on the narrow kind of tyre, which makes its wheels and tyre marks thinner. Three car models and one cheat are left out. |
| [GAME 800A3060](../GAME/func_800A3060.c) | `car_get` | Gives the full record of a car from its number. |
| [GAME 800A307C](../GAME/func_800A307C.c) | `car_get_wheel_speed` | Turns the spinning speed of one wheel into a road speed, in miles or kilometres per hour. |
| [GAME 800A30F0](../GAME/func_800A30F0.c) | `car_clear_records` | Wipes the data of a run of cars to zero before a race is set up. |
| [GAME 800A317C](../GAME/func_800A317C.c) | `car_reset_wheel_rotation` | Puts the wheels of a run of cars back to zero rotation before the race. |
| [GAME 800A31C4](../GAME/func_800A31C4.c) | `car_stub_setup_leftover` | Hands the number 100 to a routine that does nothing and stores the number 6 in a place no other race piece reads. |
| [GAME 800A31F4](../GAME/func_800A31F4.c) | `car_get_count` | Tells how many cars are in this race, players and rivals together. |
| [GAME 800A3204](../GAME/func_800A3204.c) | `car_get_active_list` | Gives the list of car numbers taking part in this race. |
| [GAME 800A3210](../GAME/func_800A3210.c) | `car_init_lists_and_pads` | At race set-up, lists the cars in number order and gives the first cars to the players' controllers. |
| [GAME 800A32D8](../GAME/func_800A32D8.c) | `car_get_pad_port` | Tells which controller drives a given car, or that none does. |
| [GAME 800A32F0](../GAME/func_800A32F0.c) | `car_set_pad_port` | Chooses which controller drives a given car, or none. |
| [GAME 800A3304](../GAME/func_800A3304.c) | `car_alloc_records` | Reserves the memory for all the cars of the race and notes where each one is. |
| [GAME 800A3394](../GAME/func_800A3394.c) | `car_free_records` | Gives back the memory of all the cars when the race closes. |
| [GAME 800A33C8](../GAME/func_800A33C8.c) | `car_stub_on_restart` | Does nothing: an empty piece still called for each car whenever a run is restarted or a recording starts. |
| [GAME 800A33D0](../GAME/func_800A33D0.c) | `car_get_extra_part` | Would hand back an extra part of a car to be saved in a recording, but in this version there are none, so it always answers nothing. |
| [GAME 800A33D8](../GAME/func_800A33D8.c) | `car_get_extra_part_count` | Says how many extra car parts must be saved with a recording; in this version always zero. |
| [GAME 800A33E0](../GAME/func_800A33E0.c) | `car_stub_clear_effects` | Does nothing: an empty piece called when a car's effects are cleared. |
| [GAME 800A71C8](../GAME/func_800A71C8.c) | `car_reset_tyre_dirt` | At the start of a stage carries over the dust on each tyre from earlier stages and clears the splashes; on a restart puts back what they were at that start. |
| [GAME 800A72EC](../GAME/func_800A72EC.c) | `car_add_tyre_dirt` | Adds dust or splash marks to one tyre and decides how all four tyres look: clean, dusty or splashed. |
| [GAME 800A93C0](../GAME/func_800A93C0.c) | `car_clear_tyre_dirt` | Makes one tyre of a player's car clean again by wiping all its dust and splash counters. |
| [GAME 800A9598](../GAME/func_800A9598.c) | `car_get_tyre_look` | Tells how one tyre of a player's car should look: clean, dusty or splashed. |
| [GAME 800CA400](../GAME/func_800CA400.c) | `car_update_surface_grip` | Sets each wheel's grip, drag and tipping limits from the ground under it and the tyre fitted, blending towards the second version of that ground as conditions change. |
| [GAME 800CAA60](../GAME/func_800CAA60.c) | `car_snap_surface_smoothing` | Makes the car's smoothed ground value jump straight to its target, used when a car is placed on the track so nothing drifts in. |
| [GAME 800D0408](../GAME/func_800D0408.c) | `car_get_wheel_slide` | Tells how much one wheel of the first car is sliding, sideways or lengthwise, from 0 (gripping) to 1; small slips are ignored. |
| [GAME 800D0630](../GAME/func_800D0630.c) | `car_get_wheel_long_slip` | Tells how much one wheel is slipping lengthwise, as when it spins or locks, from 0 to 1; small slips are ignored. |
| [GAME 800E57B4](../GAME/func_800E57B4.c) | `car_get_random_pick_model` | Turns a number from 0 to 5 into a car model, using a short fixed list; the knock-out challenge uses it to draw its car at random. |
| [GAME 800EEED0](../GAME/func_800EEED0.c) | `car_reset_cheat_shots` | Gets the shots of the bonus shooting cheat ready at the start of a race: clears all 18 (three per car) and prepares a hidden glow for each. |
| [GAME 800EF02C](../GAME/func_800EF02C.c) | `car_fire_cheat_shot` | With one of the bonus cheats on, fires a shot from the front of the car when the handbrake is pressed. Each car can have three in flight and must wait about two thirds of a second between shots. |
| [GAME 800EF270](../GAME/func_800EF270.c) | `car_move_cheat_shots` | Moves the shots fired with the bonus cheat along the ground, half a metre up, leaving a trail of particles behind them, and fades each one out after about two seconds. |
| [GAME 800EF6FC](../GAME/func_800EF6FC.c) | `car_take_cheat_shot_hit` | Checks whether a shot fired by another car has reached this one; if so the car is thrown up and spun, its bodywork is damaged and the shot disappears. |
| [GAME 800EFA58](../GAME/func_800EFA58.c) | `car_draw_cheat_shots_empty` | Does nothing: counts through the 18 cheat shots and leaves. Probably the remains of code that once drew them. |
| [GAME 800F1BE0](../GAME/func_800F1BE0.c) | `car_separate_touching_cars` | Tests whether two cars overlap; if they do, finds where they touch and in which direction, and moves them apart so they no longer sit inside each other. |
| [GAME 800F24C8](../GAME/func_800F24C8.c) | `car_check_car_collisions` | Compares every pair of cars and, when two touch, handles the crash. Cars just put back on the road cannot be hit for the first two seconds, nor until they are clear of others; the ghost never collides. |
| [GAME 800F2B40](../GAME/func_800F2B40.c) | `car_apply_crash_between_cars` | Works out the crash between two cars: they share their speed according to their weight, get pushed and spun, are dented and throw sparks. A hard knock spins them twice as much. |
| [SETUP 8005B778](../SETUP/func_8005B778.c) | `car_setup_service_model_parts` | When a car is loaded for the service area, finds the pieces of its 3D model, sets their drawing order and transparency, notes the pictures for clean, cracked and broken glass, and gives it clean tyres. |
| [SETUP 8005C2C8](../SETUP/func_8005C2C8.c) | `car_set_service_glass_state` | Changes the look of one of the eight windows or lamps of the car in the service area: whole, damaged or broken. |
| [SETUP 8005C44C](../SETUP/func_8005C44C.c) | `car_blank_service_lamp_colors` | Makes two small colour sets of a car empty again after its pictures have been reloaded into video memory, so the parts that use them stay invisible. |
| [SETUP 80060140](../SETUP/func_80060140.c) | `car_copy_damage_for_repair` | On entering the service area, copies each player's car damage to a working copy and clears the marks that say which parts have been repaired. |
| [SETUP 800602C4](../SETUP/func_800602C4.c) | `car_get_repair_damage_percent` | Tells how damaged one of the 11 repairable parts of a player's car is, from 0 to 100, either as it arrived or after the repairs chosen so far; for parts in several pieces it takes the worst one. |
| [SETUP 80063250](../SETUP/func_80063250.c) | `car_measure_body_part` | Takes one body part of the car model shown in the service area, notes its shape and works out its size and centre, for the dents. |
| [SETUP 80063530](../SETUP/func_80063530.c) | `car_copy_clean_body` | Keeps a clean copy of every body part of the car model, with the direction of the surface at each point, so the car can be dented and later made as new. |
| [SETUP 80063950](../SETUP/func_80063950.c) | `car_prepare_dentable_body` | Prepares the car model in the service area for showing dents: lists its body parts, measures them, closes the gaps in the list and links each to its clean copy. |
| [SETUP 80063C50](../SETUP/func_80063C50.c) | `car_restore_clean_body` | Makes the bodywork of the car in the service area look new: puts every point of its shape back in place and the windows and lamps back to unbroken. |
| [SETUP 80063F14](../SETUP/func_80063F14.c) | `car_rebuild_damage_for_setup` | Makes the car in the set-up screens look as battered as it left the last stage: clean body first, then every remembered knock again, cracked glass, lost panels, sagging suspension and bent wheels. |
| [SETUP 80064084](../SETUP/func_80064084.c) | `car_unpack_stored_knock` | Turns one remembered knock, kept in 13 small numbers, back into full values: where it hit, in which direction, how hard, what kind and how wide. |
| [SETUP 800641C8](../SETUP/func_800641C8.c) | `car_apply_knock_to_shown_body` | Chooses how deep and how wide one remembered knock must dent the car shown in the set-up screens, then dents it the flat way or the round way according to its kind. |
| [SETUP 80064340](../SETUP/func_80064340.c) | `car_build_outline_for_setup` | Works out the simple outline of the car shown in the set-up screens (box corners, bonnet and boot height, roof) from the sizes of its model, and notes where its wheels are, each turned at random. |
| [SETUP 80064A84](../SETUP/func_80064A84.c) | `car_move_shown_body_point` | Moves one point of the shown car's bodywork when it is dented, never further than that point is allowed to go. |
| [SETUP 80064E3C](../SETUP/func_80064E3C.c) | `car_dent_shown_body_flat` | Dents the car shown in the set-up screens as if it had hit a wall: points near the hit are pushed in, and the band around them is crumpled. |
| [SETUP 8006545C](../SETUP/func_8006545C.c) | `car_dent_shown_body_round` | Dents the car shown in the set-up screens as if it had hit a post or a corner: points around a line through the hit are pushed in and the edge is crumpled. |
| [SETUP 80065978](../SETUP/func_80065978.c) | `car_tilt_shown_body` | Sets how the body of the shown car sits over its wheels: bent suspension makes it lean, and softer springs raise it, following the springs choice live while the player changes it. |
| [SETUP 80065EB0](../SETUP/func_80065EB0.c) | `car_place_shown_wheels` | Puts the four wheels of the shown car the right way round, left and right mirrored, and makes them narrower when one special kind of tyre is chosen. It also works out spin and lean, but never uses them. |
| [SETUP 800665DC](../SETUP/func_800665DC.c) | `car_show_or_hide_in_setup` | Shows one player's car in the set-up screens, with its remaining body parts and the right pictures on it, or hides it when it is another player's turn. |
| [SETUP 8006668C](../SETUP/func_8006668C.c) | `car_load_bent_suspension` | Reads how worn the four suspension corners were after the last stage and turns that into how much each corner of the shown car sinks or rises. |
| [SETUP 80066788](../SETUP/func_80066788.c) | `car_straighten_suspension` | Puts the four corners of the shown car back level after the player has the suspension repaired. |
| [SETUP 800667C8](../SETUP/func_800667C8.c) | `car_straighten_wheels` | Clears the bend of the four wheels of the shown car after the player has the wheels repaired. |
| [SETUP 80066808](../SETUP/func_80066808.c) | `car_load_bent_wheels` | Reads how damaged each of the four wheels was after the last stage and keeps it, from 0 to 1, for the car shown in the set-up screens. |
| [SETUP 80066988](../SETUP/func_80066988.c) | `car_show_broken_glass` | Makes the windows and lamps of the shown car look cracked or broken, according to the damage left from the last stage. |
| [SETUP 80066A60](../SETUP/func_80066A60.c) | `car_show_remaining_parts` | Shows the body parts the car still has and hides the ones it lost in the last stage. |
| [SETUP 80066AF0](../SETUP/func_80066AF0.c) | `car_needs_narrow_tyres` | Tells whether the shown wheels must be drawn narrow: yes with one special kind of tyre, except on three of the cars. |
| [SETUP 800675BC](../SETUP/func_800675BC.c) | `car_has_adjustable_part` | Tells whether a car model has a given part: only two parts are ever missing on some cars, the turbo and the adjustable power split. |
| [SETUP 8006DD3C](../SETUP/func_8006DD3C.c) | `car_load_service_models` | Loads the car of every player for display in the service area. |
| [SETUP 8006E8BC](../SETUP/func_8006E8BC.c) | `car_repair_selected_part` | Repairs the chosen part if the player has enough service time left; if there is damage but not enough time, a warning flashes. |
| [SETUP 8006EA54](../SETUP/func_8006EA54.c) | `car_confirm_setup_change` | Confirms a new car set-up value: a change costs service time only once, and going back to the original value gives the time back. |
| [SLUS 8001AF60](../SLUS/func_8001AF60.c) | `car_stub_setup_number` | Does nothing: an empty piece, given the number 100 while the cars are set up. |
| [SLUS 8001BFD8](../SLUS/func_8001BFD8.c) | `car_get_model_name` | Gives the full name of a car, such as Ford Focus or Mini Cooper S, in the chosen language. |
| [SLUS 8001C028](../SLUS/func_8001C028.c) | `car_get_file_name` | Gives the disc file name of a car model from its number. |
| [SLUS 8001C044](../SLUS/func_8001C044.c) | `car_has_turbo` | Tells whether a car model has one particular engine part that can wear out and be repaired, most likely the turbo. |
| [SLUS 8001C05C](../SLUS/func_8001C05C.c) | `car_has_adjustable_drive_split` | Tells whether the player can change how a car model shares its power between front and rear wheels. |
| [SLUS 8001C074](../SLUS/func_8001C074.c) | `car_get_base_model` | Turns a car version into its base model, so the four Ford Focus versions count as the same car. |
| [SLUS 8001E908](../SLUS/func_8001E908.c) | `car_get_tyre_dirt_record` | Finds the record of dust and splashes on a player's four tyres; gives nothing if the player has no profile. |
| [SLUS 8002116C](../SLUS/func_8002116C.c) | `car_get_carried_state` | Finds the storage where one player's car condition is kept from one stage to the next. |
| [SLUS 80021190](../SLUS/func_80021190.c) | `car_clear_carried_state` | Wipes the stored car condition of all four players, so that everybody starts again with a fresh car. |
| [SLUS 800211E0](../SLUS/func_800211E0.c) | `car_get_player_setup` | Finds the car set-up of one player: tyres, gears, springs, power split, brakes and steering. |
| [SLUS 80021428](../SLUS/func_80021428.c) | `car_get_rival_car` | Tells which car a computer driver uses: a fixed list in rallies, the car already chosen for that place in arcade races. |
| [SLUS 800214C4](../SLUS/func_800214C4.c) | `car_get_arcade_slot_car` | Tells which car was picked for each of the six places in an arcade race. |
| [SLUS 800214E0](../SLUS/func_800214E0.c) | `car_set_rally_default_setups` | Gives all four players the standard car set-up for the current rally, and moves to the next tyre when a fixed bad weather has been chosen. |
| [SLUS 80021764](../SLUS/func_80021764.c) | `car_get_rally_default_setup` | Finds the standard car set-up for the current rally; the ghost car uses it. |
