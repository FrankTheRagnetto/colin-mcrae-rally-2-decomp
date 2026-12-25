# Camera

Where the view sits and how it follows the car.

| piece | name | what it does |
|---|---|---|
| [FRONTEND 800611A8](../FRONTEND/func_800611A8.c) | `cam_get_default_custom_view` | Hands out the standard settings of the adjustable camera: height, distance, tilt and how quickly it follows the car. |
| [FRONTEND 800611DC](../FRONTEND/func_800611DC.c) | `cam_get_default_view` | Tells the camera view given to a new driver at the start: the last favourite view stored in the general settings. |
| [GAME 800772C4](../GAME/func_800772C4.c) | `cam_place_on_car` | Puts an on-car camera at its fixed spot on the car, using that car's own list of spots, with other spots when the screen is split one above the other. |
| [GAME 8007767C](../GAME/func_8007767C.c) | `cam_load_on_car_spots` | Finds, in each car's own data file, the list of places where the on-car cameras are fixed. |
| [GAME 800776F4](../GAME/func_800776F4.c) | `cam_start_on_car_view` | Starts an on-car view: remembers the car and the camera spot, finds the car parts that may stay visible, then places the camera. |
| [GAME 80077840](../GAME/func_80077840.c) | `cam_update_on_car_view` | Every tick, turns an on-car camera towards the car's direction with a slight delay (backward for the look-behind view), then puts it at its spot on the car. |
| [GAME 800779F4](../GAME/func_800779F4.c) | `cam_snap_on_car_view` | Turns an on-car camera straight to the car's direction: forward, or backward for the look-behind view; the view over the bonnet also tips down about 10 degrees. |
| [GAME 80077B58](../GAME/func_80077B58.c) | `cam_leave_on_car_view` | When a player leaves an on-car view, makes the car visible again, unless the next view is the bonnet one, which shows only part of it. |
| [GAME 80077C04](../GAME/func_80077C04.c) | `cam_prepare_on_car_view` | When an on-car view is chosen, notes whether the view being left was also on the car, so the car is lifted together with the camera or not. |
| [GAME 80077C44](../GAME/func_80077C44.c) | `cam_finish_bonnet_view` | Completes the change to the view over the bonnet: hides the car from its driver's screen except the part seen in front of the camera. |
| [GAME 80077CAC](../GAME/func_80077CAC.c) | `cam_finish_bare_view` | Completes the change to the front view without any car in it, or to the look-behind view: hides the whole car from its driver's screen. |
| [GAME 80077CFC](../GAME/func_80077CFC.c) | `cam_update_chase_view` | Every tick, swings a chase camera gently round behind the car, following more or less quickly depending on the ground, then places it. |
| [GAME 80078240](../GAME/func_80078240.c) | `cam_place_chase_view` | Places a camera that follows the car from outside, at its distance and height behind the car, and tips it if it is the player's own adjusted view. |
| [GAME 80078400](../GAME/func_80078400.c) | `cam_set_custom_offset` | Stores the distance and height a player chose for the adjustable chase camera, and works out where the camera really goes: farther back brings its height closer to 2 units. |
| [GAME 800784E8](../GAME/func_800784E8.c) | `cam_start_chase_view` | Starts one of the outside chase views (near, high or the player's own), loading the player's saved distance, height, tilt and follow speed. |
| [GAME 800785B4](../GAME/func_800785B4.c) | `cam_snap_chase_view` | Puts a chase camera straight behind the car at once, with no gentle swing. |
| [GAME 80078630](../GAME/func_80078630.c) | `cam_prepare_chase_view` | Gives a new chase camera its starting direction: the same as the previous chase camera on that car, or else straight behind the car. |
| [GAME 80078760](../GAME/func_80078760.c) | `cam_reset_custom_view` | Puts a player's adjustable chase camera back to its standard setting: 1.5 high, 6.5 behind, a tilt of about 4 degrees and a medium follow speed. |
| [GAME 800787C0](../GAME/func_800787C0.c) | `cam_get_custom_offset` | Tells the height and distance a player chose for the adjustable chase camera. |
| [GAME 800787F8](../GAME/func_800787F8.c) | `cam_get_custom_tilt` | Tells how much a player has tilted the adjustable chase camera. |
| [GAME 80078818](../GAME/func_80078818.c) | `cam_set_custom_tilt` | Stores the tilt a player chose for the adjustable chase camera, and reduces the tilt really used as the camera gets farther from the car. |
| [GAME 800788B0](../GAME/func_800788B0.c) | `cam_get_custom_follow_time` | Tells how slowly a player's adjustable chase camera swings round behind the car. |
| [GAME 800788D0](../GAME/func_800788D0.c) | `cam_set_custom_follow_time` | Stores how slowly a player's adjustable chase camera swings round behind the car; a bigger number is a lazier camera. |
| [GAME 800788EC](../GAME/func_800788EC.c) | `cam_get_chase_offset` | Gives how far behind and above the car a chase camera sits: from the fixed list, or the player's own setting. |
| [GAME 80078950](../GAME/func_80078950.c) | `cam_init_cockpit` | Clears everything about the car interiors before they are built, with the wipers still and the driver's hand on the wheel. |
| [GAME 80078AAC](../GAME/func_80078AAC.c) | `cam_create_cockpit` | Builds the interior of the player's car and finds its moving parts: steering wheel, driver's hand, gear lever position and wipers. Only for the first car, and never in arcade races. |
| [GAME 80078EF4](../GAME/func_80078EF4.c) | `cam_finish_cockpit_view` | Completes the change to the view from inside the car: shows the interior on the driver's screen and hides the car's outside there, while others still see it. |
| [GAME 80079074](../GAME/func_80079074.c) | `cam_animate_steering_and_hand` | In the inside view, turns the steering wheel with the front wheels and moves the driver's hand to the gear lever and back when the gear changes or the handbrake is pulled. |
| [GAME 800795F4](../GAME/func_800795F4.c) | `cam_load_cockpit_data` | Finds, in the car's own data file, the measures of its interior: wiper angles and limits, steering wheel tilt and driver's head position. |
| [GAME 800796F8](../GAME/func_800796F8.c) | `cam_animate_wipers` | In the inside view, sweeps the windscreen wipers back and forth when it rains: slow in light rain, about twice as fast in heavy rain, finishing the last sweep when it stops. |
| [GAME 80079DE0](../GAME/func_80079DE0.c) | `cam_move_driver_head` | In the inside view, makes the driver's head lean and shift gently as the car brakes, accelerates and corners, and lines up the car's interior with it. |
| [GAME 8007A54C](../GAME/func_8007A54C.c) | `cam_free_cockpit` | Removes the car interiors and gives back their memory when the race ends. |
| [GAME 8007A668](../GAME/func_8007A668.c) | `cam_has_cockpit_view` | Tells whether the view from inside the car is available, that is, whether that car's interior was loaded. |
| [GAME 8007A684](../GAME/func_8007A684.c) | `cam_start_cockpit_view` | Starts the view from inside the car and places the camera at the driver's head. |
| [GAME 8007A738](../GAME/func_8007A738.c) | `cam_update_cockpit_view` | Every tick, updates the view from inside the car: steering wheel and hand, wipers, then the camera at the driver's head. |
| [GAME 8007A7AC](../GAME/func_8007A7AC.c) | `cam_snap_cockpit_view` | Turns the inside camera straight to the car's direction, with its small fixed tilt, then places it at the driver's head. |
| [GAME 8007A874](../GAME/func_8007A874.c) | `cam_place_in_cockpit` | Places the inside camera on the driver's head, so it moves with the head as the car brakes and corners. |
| [GAME 8007A9B0](../GAME/func_8007A9B0.c) | `cam_cockpit_stub` | Does nothing: an empty step kept for when the inside view has been left. |
| [GAME 8007A9B8](../GAME/func_8007A9B8.c) | `cam_prepare_cockpit_view` | When the inside view is chosen, switches on the car's interior on the driver's screen, keeps the outside visible, and makes the head start without a swing. |
| [GAME 8007AA78](../GAME/func_8007AA78.c) | `cam_leave_cockpit_view` | When a player leaves the inside view, shows the outside of the car again and hides the interior. |
| [GAME 8007AB34](../GAME/func_8007AB34.c) | `cam_clear_cockpit_files` | Forgets the loaded interior files of both players' cars before new cars are loaded. |
| [GAME 8007AB5C](../GAME/func_8007AB5C.c) | `cam_set_cockpit_file` | Remembers where the interior of a player's car was loaded, so the inside view can be built from it later. |
| [GAME 8007AB80](../GAME/func_8007AB80.c) | `cam_create_cockpit_stub` | Does nothing: an empty step left at the end of building the car's interior. |
| [GAME 8007AB88](../GAME/func_8007AB88.c) | `cam_update_cockpit_stub` | Does nothing: an empty step left between the wipers and the camera in the inside view's update. |
| [GAME 8007AB90](../GAME/func_8007AB90.c) | `cam_free_all` | Shuts the race cameras down when the race ends and puts their settings back to standard. |
| [GAME 8007ACC8](../GAME/func_8007ACC8.c) | `cam_init_all` | Sets up all the race cameras: two slots for each of two players, the on-car spots, the car's interior, and a shorter drawing distance if the stage starts or ends at nine in the evening or later. |
| [GAME 8007AECC](../GAME/func_8007AECC.c) | `cam_change_view` | Changes a player's view to another kind or another car, either cutting at once or gliding over 15 ticks; refused while a glide is running or if that view is not available. |
| [GAME 8007B190](../GAME/func_8007B190.c) | `cam_update_player_view` | Works out each player's camera every tick, including the smooth glide of about half a second when changing from one view to another. |
| [GAME 8007B750](../GAME/func_8007B750.c) | `cam_snap_to_car` | Puts a player's camera straight in place on the car with no gentle movement, for example at the start or after the car is put back on the road. |
| [GAME 8007B830](../GAME/func_8007B830.c) | `cam_refresh_in_pause` | Recalculates a player's camera while the pause menu is open, so a change to the camera settings shows on screen at once. |
| [GAME 8007BA30](../GAME/func_8007BA30.c) | `cam_apply_to_scene` | Puts the finished camera position into the picture, raising it and tilting it slightly when it would sit too close to the ground. |
| [GAME 8007C1E0](../GAME/func_8007C1E0.c) | `cam_start_view` | Sets up a camera when a view is chosen: chase, custom chase, cockpit, fixed on the car, looking back, or trackside, each with its own starting position. |
| [GAME 8007C3E8](../GAME/func_8007C3E8.c) | `cam_move_view` | Moves one camera for this tick in the way its kind needs (chase, inside, on the car or trackside), then notes how far it must be raised to stay about one metre above the ground. |
| [GAME 8007C640](../GAME/func_8007C640.c) | `cam_update_follow_pose` | Copies the car's position and direction for the camera to follow; while a special sway is on, it swings gently left and right around the car instead. |
| [GAME 8007C920](../GAME/func_8007C920.c) | `cam_cycle_view` | Moves the player on to the next camera view that is allowed, wrapping round to the first, and switches to it. |
| [GAME 8007C9F0](../GAME/func_8007C9F0.c) | `cam_pick_trackside_spot` | For the TV-style view, finds the trackside camera nearest the car and cuts to it when it changes. |
| [GAME 8007CA70](../GAME/func_8007CA70.c) | `cam_get_trackside_spot` | Tells which of the stage's trackside cameras a player's view is using. |
| [GAME 8007CAD4](../GAME/func_8007CAD4.c) | `cam_get_heading` | Works out the compass direction a player's camera is looking in. |
| [GAME 8007CB94](../GAME/func_8007CB94.c) | `cam_get_motion` | Works out how far a player's camera has moved since the last tick. |
| [GAME 8007CC38](../GAME/func_8007CC38.c) | `cam_get_view_kind` | Tells which kind of view a player is using, for example behind the car, on the car, or trackside. |
| [GAME 8007CCAC](../GAME/func_8007CCAC.c) | `cam_apply_lens_and_distance` | Before a player's view is drawn, sets its zoom and how far the stage is drawn; with the screen split one view above the other, the zoom is cut to two thirds. |
| [GAME 8007CD90](../GAME/func_8007CD90.c) | `cam_set_draw_distance` | Sets how far into the distance the stage is drawn for one player's view. |
| [GAME 8007CDAC](../GAME/func_8007CDAC.c) | `cam_get_watched_car` | Tells which car a player's camera is looking at. |
| [GAME 8007CDF4](../GAME/func_8007CDF4.c) | `cam_watch_car` | Makes a player's camera look at a given car, keeping the same kind of view or changing to another one. |
| [GAME 8007CEA8](../GAME/func_8007CEA8.c) | `cam_set_sway` | Starts or stops the gentle swing of the camera around the car, fading it in and out; the pause menu uses it on one line of the camera settings. |
| [GAME 8007CF3C](../GAME/func_8007CF3C.c) | `cam_reset_draw_distance` | Puts the drawing distance back to normal: 150 metres, or 80 metres in the dark (from nine in the evening) and when the screen is split. |
| [GAME 8007D0E0](../GAME/func_8007D0E0.c) | `cam_is_view_available` | Says whether a camera view can be used now: the cockpit needs its model loaded, and the trackside view needs a stage that has trackside cameras. |
| [GAME 8007D14C](../GAME/func_8007D14C.c) | `cam_get_follow_pose` | Gives the car position and direction a camera should follow: the prepared copy for a player's car, or the car model's own for any other car. |
| [GAME 8007D1C0](../GAME/func_8007D1C0.c) | `cam_snap_view` | Puts one camera straight into its proper place and direction with no smoothing, whatever kind of view it is; used when the car is put back on the road or the race restarts. |
| [GAME 8007D28C](../GAME/func_8007D28C.c) | `cam_place_view` | Places one camera at its spot for its kind of view, without turning it any further towards the car. |
| [GAME 8007D310](../GAME/func_8007D310.c) | `cam_leave_view` | When the player starts leaving a view fixed to the car, makes the car body visible again and hands over to the next view. |
| [GAME 8007D37C](../GAME/func_8007D37C.c) | `cam_prepare_next_view` | Gets the new view ready from the one being left, for example carrying over the chase camera's direction so the change does not jump. |
| [GAME 8007D430](../GAME/func_8007D430.c) | `cam_hide_cockpit` | When the player has left the cockpit view, hides the cockpit and shows the outside of the car again. |
| [GAME 8007D460](../GAME/func_8007D460.c) | `cam_enter_view` | When a new view takes over, hides or shows the right parts: cockpit in and body out for the cockpit view, body hidden for views fixed to the car. |
| [GAME 8007D4E4](../GAME/func_8007D4E4.c) | `cam_can_cycle_to_view` | Decides which views the change-camera button may offer: only the driving views, never trackside or looking back, and only if that view is ready. |
| [GAME 8007D5F4](../GAME/func_8007D5F4.c) | `cam_finish_leaving_view` | A hook run when the cockpit view has been left; it does nothing in the finished game. |
| [GAME 8007D624](../GAME/func_8007D624.c) | `cam_copy_car_pose` | Copies the car's main position and direction, for cameras to follow. |
| [GAME 8007D66C](../GAME/func_8007D66C.c) | `cam_copy_car_body_pose` | Copies the exact position and tilt of a car's body, for cameras that are fixed to the car. |
| [GAME 8007D6B4](../GAME/func_8007D6B4.c) | `cam_get_car_position` | Gives the position of a car, so the nearest trackside camera can be found. |
| [GAME 8007D6FC](../GAME/func_8007D6FC.c) | `cam_blend_views` | Mixes two cameras by a given share (position, direction, zoom and height lift) to make the smooth glide from one view to another. |
| [GAME 8007D85C](../GAME/func_8007D85C.c) | `cam_copy_view` | Copies one camera's view (kind, position, direction, zoom and lift) into another. |
| [GAME 8007D8F0](../GAME/func_8007D8F0.c) | `cam_start_trackside_view` | Starts filming from a chosen trackside camera, deciding at once whether the car is near enough to be followed. |
| [GAME 8007DAF8](../GAME/func_8007DAF8.c) | `cam_follow_trackside` | Runs a trackside camera for one tick: waits until the car comes in range, then follows it, turning, zooming and sliding at speeds that differ when the car approaches or goes away. |
| [GAME 8007DD94](../GAME/func_8007DD94.c) | `cam_snap_trackside_aim` | Points a trackside camera straight at its target with no smoothing: at the car if it is in range, otherwise along the camera's own fixed direction. |
| [GAME 8007E0D0](../GAME/func_8007E0D0.c) | `cam_build_trackside_view` | Builds the final trackside picture: camera position, sliding along its path, shaking as a fast car passes close, looking at the car, zoom and tilt. |
| [GAME 8007E628](../GAME/func_8007E628.c) | `cam_aim_trackside_at_car` | Works out where a trackside camera should look and how much to zoom, leading the aim when the car slides and zooming by its distance. |
| [GAME 8007E818](../GAME/func_8007E818.c) | `cam_move_trackside_aim` | Turns a trackside camera's aim towards the car by a limited step per tick; once it has caught the car it stays locked on it. |
| [GAME 8007E9A0](../GAME/func_8007E9A0.c) | `cam_get_trackside_count` | Tells how many trackside cameras this stage has. |
| [GAME 8007E9B0](../GAME/func_8007E9B0.c) | `cam_set_trackside_list` | Takes the stage's list of trackside cameras from the loaded stage file, and says whether there are any. |
| [GAME 8007E9F4](../GAME/func_8007E9F4.c) | `cam_leave_trackside_view` | When leaving the trackside view, if that camera was really one fixed to the car, makes the car body visible again. |
| [GAME 8007EA80](../GAME/func_8007EA80.c) | `cam_prepare_trackside_view` | When changing to the trackside view, handles the special trackside cameras that are really fixed to the car. |
| [GAME 8007EB10](../GAME/func_8007EB10.c) | `cam_enter_trackside_view` | When the trackside view takes over, hides the car body if that camera is really one fixed to the car. |
| [GAME 8007EB9C](../GAME/func_8007EB9C.c) | `cam_find_nearest_trackside` | Finds which trackside camera of the stage is nearest to the car. |
| [GAME 8007EC74](../GAME/func_8007EC74.c) | `cam_get_slot_trackside_spot` | Tells which trackside camera a given camera slot is using. |
| [GAME 8007EC94](../GAME/func_8007EC94.c) | `cam_move_trackside_zoom` | Moves a trackside camera's zoom towards the wanted zoom by a limited step per tick. |
| [GAME 8007ED54](../GAME/func_8007ED54.c) | `cam_slide_trackside` | Slides a moving trackside camera a little further along its path, stopping at the end. |
| [GAME 8007ED94](../GAME/func_8007ED94.c) | `cam_get_slide_offset` | Measures how far the car's nose points away from where it is really travelling, so a trackside camera can shift its aim when the car slides. |
| [GAME 800A011C](../GAME/func_800A011C.c) | `cam_switch_to_next_view` | When the change-view button is pressed, moves to the next camera view and, while waiting to start or driving, remembers it as that player's favourite. |
| [GAME 800A0328](../GAME/func_800A0328.c) | `cam_handle_look_back` | Switches to the backward view while the look-back button is held, and returns to the player's own view when it is released. |
| [SLUS 8001CD58](../SLUS/func_8001CD58.c) | `cam_set_default_custom_view` | Saves the player's adjustable camera, with its height, distance, tilt and follow time, as the starting choice for new players. |
| [SLUS 8001CD7C](../SLUS/func_8001CD7C.c) | `cam_set_default_view` | Saves the camera view that new players will start with. |
| [SLUS 8001EB70](../SLUS/func_8001EB70.c) | `cam_get_player_view` | Tells which kind of camera view a player prefers, as remembered in their profile or in the knockout player list. |
