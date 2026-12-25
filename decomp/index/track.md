# Tracks

The stages themselves: the road, the ground under the wheels, scenery, checkpoints, and loading them from the disc.

| piece | name | what it does |
|---|---|---|
| [FRONTEND 80064A88](../FRONTEND/func_80064A88.c) | `trk_make_weather_forecast` | Invents the weather forecast for four stages: it looks at the chances around the weather really drawn, with a random margin of up to 20 points each way, so the forecast can be wrong. |
| [FRONTEND 80064CCC](../FRONTEND/func_80064CCC.c) | `trk_compute_stage_temperatures` | Works out the temperature of four stages from the rally, the weather and the hour: coldest from nine at night to five in the morning, warmest between noon and four, lower in bad weather. |
| [FRONTEND 80064F28](../FRONTEND/func_80064F28.c) | `trk_generate_rally_weather` | Draws at random the weather at the start and end of every stage from the rally's own table, letting it change only gradually, then makes the forecast and temperatures. Stages from nine at night always get one kind. |
| [GAME 8007727C](../GAME/func_8007727C.c) | `trk_load_walls` | While a stage loads, takes the list of invisible walls and trigger lines around the road from the stage file and counts them. |
| [GAME 8008059C](../GAME/func_8008059C.c) | `trk_load_start_spots` | Takes the stage's start places and start direction from the loaded stage file. |
| [GAME 8008E25C](../GAME/func_8008E25C.c) | `trk_skip_file_block` | Steps over one block of the stage file without using it. |
| [GAME 8008E27C](../GAME/func_8008E27C.c) | `trk_get_ground_for_camera` | Looks up the ground height under a point for the camera, a shorter version of the usual ground question. |
| [GAME 8008E2A8](../GAME/func_8008E2A8.c) | `trk_get_ground_at_point` | Looks up the ground under a point of the track: gives its height and slope, which piece of ground it is, and what it is made of. |
| [GAME 80091EBC](../GAME/func_80091EBC.c) | `trk_load_pace_notes` | Takes the stage's pace notes out of the stage file and resets the co-driver. |
| [GAME 800999CC](../GAME/func_800999CC.c) | `trk_is_sparking_ground` | Says whether a kind of ground is hard enough to throw sparks when a loose body panel drags on it. |
| [GAME 8009C090](../GAME/func_8009C090.c) | `trk_build_object_collision_box` | Builds the collision box of a box-shaped piece of scenery from the sizes stored with the stage. |
| [GAME 8009E2C0](../GAME/func_8009E2C0.c) | `trk_measure_object_box` | While a stage loads, measures a piece of scenery (its direction, height and half sizes) so that cars can bump into it as a box. |
| [GAME 8009E66C](../GAME/func_8009E66C.c) | `trk_stub_after_scenery_load` | Empty: does nothing. It is called once at the end of a loading step, just after the scenery has been prepared, so something was probably removed here. |
| [GAME 8009EC08](../GAME/func_8009EC08.c) | `trk_get_ground_height` | Finds the ground under a point: how high it is, which way it slopes and what surface it is made of. |
| [GAME 8009ED3C](../GAME/func_8009ED3C.c) | `trk_load_ground_map` | Sets up the stage's ground map after loading: the search grid, the triangle lists and the surface type of every triangle. |
| [GAME 8009EE48](../GAME/func_8009EE48.c) | `trk_get_ground_triangle` | Fetches the three corners of one ground triangle, in world position. |
| [GAME 8009EF84](../GAME/func_8009EF84.c) | `trk_is_point_in_triangle` | Tells whether a point, seen from above, lies inside a given ground triangle. |
| [GAME 8009F2A0](../GAME/func_8009F2A0.c) | `trk_get_height_on_triangle` | Works out the exact ground height at a point on one triangle, plus its slope and its surface type. |
| [GAME 8009F434](../GAME/func_8009F434.c) | `trk_find_ground_triangle` | Searches the stage's ground map for the triangle under a point; where roads overlap it takes the one closest in height. |
| [GAME 8009F728](../GAME/func_8009F728.c) | `trk_get_ground_shade` | Tells how dark the shadow is on one triangle of the ground, so cars, dust and splashes can be darkened to match. |
| [GAME 8009F75C](../GAME/func_8009F75C.c) | `trk_free_ground_map` | Gives back the memory of the stage's ground map when the race closes. |
| [GAME 800A4054](../GAME/func_800A4054.c) | `trk_show_objects_for_view` | In two-player races, before drawing each player's view, raises or sinks each knock-down object so that everyone sees only the ones still standing for them. |
| [GAME 800A419C](../GAME/func_800A419C.c) | `trk_build_object_collisions` | At stage load, lists all roadside objects you can hit, separates those that can be knocked down from solid ones, and works out a box or a round shape for each. |
| [GAME 800A4D48](../GAME/func_800A4D48.c) | `trk_free_object_collisions` | Gives back the memory of all the lists of roadside objects when the race closes. |
| [GAME 800A4EE4](../GAME/func_800A4EE4.c) | `trk_set_object_shapes` | Remembers where the stage file keeps the collision shapes of the roadside objects, and how many there are. |
| [GAME 800A4EF8](../GAME/func_800A4EF8.c) | `trk_get_fixed_objects` | Lists the solid roadside objects, the ones a car cannot knock away, in one square of the stage. |
| [GAME 800A4F6C](../GAME/func_800A4F6C.c) | `trk_get_knockable_objects` | Lists the roadside objects a car can knock down in one square of the stage. |
| [GAME 800A4FE0](../GAME/func_800A4FE0.c) | `trk_get_all_knockable_objects` | Gives the full list of knock-down roadside objects on the stage and how many there are. |
| [GAME 800A5000](../GAME/func_800A5000.c) | `trk_get_object_position` | Gives the true position of a knock-down object, even if it has been hidden after being hit. |
| [GAME 800A50F0](../GAME/func_800A50F0.c) | `trk_is_object_standing` | Tells whether a knock-down roadside object is still standing for a given car. |
| [GAME 800A514C](../GAME/func_800A514C.c) | `trk_set_object_standing` | Marks a knock-down roadside object as standing or knocked down for a given car. |
| [GAME 800BB444](../GAME/func_800BB444.c) | `trk_update_start_lights` | Updates the starting lights beside the road, fading them on and off; in arcade, head-to-head and the championship finale it also moves the trackside smoke or spark effects. |
| [GAME 800BD24C](../GAME/func_800BD24C.c) | `trk_is_same_object_look` | Checks whether a roadside object uses exactly the same set of materials as a model already prepared, so that one model can serve for all objects of that kind. |
| [GAME 800BD4C0](../GAME/func_800BD4C0.c) | `trk_prepare_knockable_models` | Prepares the moving copies used when roadside objects are knocked down: four movable parts, up to five kinds of model, and whether each kind is thin enough to fly. |
| [GAME 800BD91C](../GAME/func_800BD91C.c) | `trk_launch_hit_object` | Starts the movement of a roadside object the car has just hit: thin ones fly off if the car is fast (over about 50 mph), the others just tip over. |
| [GAME 800BDDEC](../GAME/func_800BDDEC.c) | `trk_knock_down_object` | Reacts when a car hits a breakable roadside object: hides the standing one and starts a moving copy; at most four move at once, and the one farthest from the cars is reused. |
| [GAME 800BE268](../GAME/func_800BE268.c) | `trk_reset_knocked_objects` | Stands every knocked-down roadside object up again and hides the moving copies. |
| [GAME 800BE3B0](../GAME/func_800BE3B0.c) | `trk_settle_object_on_ground` | Finds the ground under a flying roadside object and how far its lowest corner is from it, so the object can land and lie on the slope. |
| [GAME 800BE530](../GAME/func_800BE530.c) | `trk_move_knocked_objects` | Moves the roadside objects that cars have hit: some tip over until they lie on the ground, others fly, fall, slide to a stop and settle flat. |
| [GAME 800BEE78](../GAME/func_800BEE78.c) | `trk_restore_knocked_object` | Puts one knocked-down roadside object back on its feet for one car, freeing its place for another. |
| [GAME 800BEF08](../GAME/func_800BEF08.c) | `trk_hide_knocked_copies` | At the start, forgets any knocked-down objects and moves their four moving copies far below the ground so they are not seen. |
| [GAME 800BEF58](../GAME/func_800BEF58.c) | `trk_set_knocked_draw_order` | Changes the drawing order of the knocked-down objects when the player looks from inside the car. |
| [GAME 800BEFD0](../GAME/func_800BEFD0.c) | `trk_free_knockable_models` | Gives back the memory of the models and lists used for knocked-down roadside objects when the race is closed. |
| [GAME 800C9C58](../GAME/func_800C9C58.c) | `trk_apply_draw_distance_mark` | As a car passes marked points of the route, changes how far the stage is drawn, from 80 to 200 metres; fixed at 80 on a split screen and left alone at night. |
| [GAME 800CA274](../GAME/func_800CA274.c) | `trk_set_cars_start_route_point` | Tells the route tracking where each car begins, giving every car its own starting point along the road. |
| [GAME 800CA394](../GAME/func_800CA394.c) | `trk_get_previous_route_point` | Gives the route point before a given one, going round to the last point on circuits. |
| [GAME 800CA3CC](../GAME/func_800CA3CC.c) | `trk_get_next_route_point` | Gives the route point after a given one, going round to the first point on circuits. |
| [GAME 800CAA40](../GAME/func_800CAA40.c) | `trk_get_ground_surface` | Turns the ground code stored in the track into the surface type used for grip. |
| [GAME 800CAA6C](../GAME/func_800CAA6C.c) | `trk_create_start_lights` | Builds the starting lights: works out where each lamp hangs on the start gantry, creates its glow (two per lamp on some stages) and leaves them all off. |
| [GAME 800CB118](../GAME/func_800CB118.c) | `trk_fade_start_lights` | Each tick fades every starting lamp on or off to match the current step of the countdown, and stops once all are dark at the end. |
| [GAME 800CB344](../GAME/func_800CB344.c) | `trk_load_start_light_textures` | Loads the two glow pictures used by the starting lights and sets them to be drawn as added light. |
| [GAME 800CB3BC](../GAME/func_800CB3BC.c) | `trk_advance_start_lights` | Moves the starting lights on to the next step of the countdown, stopping at the last step, where they go out. |
| [GAME 800CB3EC](../GAME/func_800CB3EC.c) | `trk_reset_start_lights` | Turns all the starting lights off and puts the countdown sequence back to its first step for a restart. |
| [GAME 800CB4B4](../GAME/func_800CB4B4.c) | `trk_set_start_lights_placement` | Stores where the starting lights stand and which way they face, as read from the stage's files. |
| [GAME 800CCFB4](../GAME/func_800CCFB4.c) | `trk_compute_route_direction` | Works out which way the road runs at a point of the route, averaging the stretch before and the one after, and remembers the last three answers. |
| [GAME 800CD258](../GAME/func_800CD258.c) | `trk_load_route` | Sets up the stage's route when the track loads: counts its points, finds the finish and decides whether the stage is a loop driven in laps. |
| [GAME 800CD43C](../GAME/func_800CD43C.c) | `trk_find_car_start_route_point` | On loop stages, finds the route point closest to where a car starts and makes it the car's starting point on the route. |
| [GAME 800CD5A0](../GAME/func_800CD5A0.c) | `trk_update_car_route_position` | Follows one car along the road: moves its route point forward or back as it drives, and finds the nearest point again if it has lost its place. |
| [GAME 800CDC0C](../GAME/func_800CDC0C.c) | `trk_get_car_stage_fraction` | Tells how much of the stage a car has covered, from 0 at the start to 1 at the finish, counting all the laps on loop stages. |
| [GAME 800CDD70](../GAME/func_800CDD70.c) | `trk_locate_cars_on_route` | Works out where every car is along the road: the nearest route point and how far past it. |
| [GAME 800CDDD8](../GAME/func_800CDDD8.c) | `trk_get_car_route_point` | Tells which point of the stage's route the car is currently at; gives zero if the stage has no route. |
| [GAME 800CDE18](../GAME/func_800CDE18.c) | `trk_get_route_point_count` | Tells how many route points the stage has from its start up to the finish; zero means no route. |
| [GAME 800CDE28](../GAME/func_800CDE28.c) | `trk_get_total_route_points` | Tells how many points the whole route of the stage has, including the stretch after the finish. |
| [GAME 800CDE38](../GAME/func_800CDE38.c) | `trk_get_route_point` | Gives the record of one point of the stage's route: its place on the ground, its flags and its co-driver note. |
| [GAME 800CDE6C](../GAME/func_800CDE6C.c) | `trk_set_car_route_point` | Puts a car at a chosen point of the route and restarts the search for the nearest point. |
| [GAME 800CDEE8](../GAME/func_800CDEE8.c) | `trk_get_car_reached_route_point` | Gives the route point a car has reached, which can go one past the last point of the route; checkpoints and the after-finish driving use it. |
| [GAME 800CDF28](../GAME/func_800CDF28.c) | `trk_is_loop_stage` | Tells whether the stage is a loop driven in laps rather than a road from one place to another. |
| [GAME 800CDF38](../GAME/func_800CDF38.c) | `trk_reset_all_route_progress` | Sends every car's place on the route back to its starting point for a new run. |
| [GAME 800CDF88](../GAME/func_800CDF88.c) | `trk_reset_car_route_progress` | Sends a car's place on the route back to its starting point and clears the distance covered. |
| [GAME 800CE008](../GAME/func_800CE008.c) | `trk_get_car_route_section_fraction` | Tells how far a car is between two points of the route, from 0 to 1; used to change the weather smoothly along the road. |
| [GAME 800CE030](../GAME/func_800CE030.c) | `trk_get_car_route_record` | Gives the record that says where a car is along the route. |
| [GAME 800CE04C](../GAME/func_800CE04C.c) | `trk_get_route_direction` | Gives the direction the road runs at a chosen point of the route. |
| [GAME 800CE074](../GAME/func_800CE074.c) | `trk_get_route_point_position` | Gives the ground position of one point of the stage's route, with the height left at zero. |
| [GAME 800CE0A4](../GAME/func_800CE0A4.c) | `trk_cleanup_route` | An empty clean-up step for the stage's route: it does nothing and says all went well. |
| [GAME 800CE0AC](../GAME/func_800CE0AC.c) | `trk_update_route_fraction` | Works out how far a car has got between the last route point it passed and the next one, as a share from 0 to 1; stays at zero on lap stages. |
| [GAME 800CE1C0](../GAME/func_800CE1C0.c) | `trk_reset_route_search` | Clears the search that finds which route point is nearest to each of two cars, so that it starts again from the beginning. |
| [GAME 800CE218](../GAME/func_800CE218.c) | `trk_build_stage_paths` | Puts together the folder and file name of the stage about to be raced, from the rally and stage number, or from the level and race number in arcade. |
| [GAME 800CED10](../GAME/func_800CED10.c) | `trk_load_stage` | Loads a whole stage from the disc, first its textures and then its main file, and sets up everything in it: light, scenery, route, trackside cameras, weather and ghost, moving the loading bar along. |
| [GAME 800CF1A4](../GAME/func_800CF1A4.c) | `trk_free_stage` | Gives back the memory taken by the loaded stage when the race is closed. |
| [GAME 800CF1E8](../GAME/func_800CF1E8.c) | `trk_get_stage_folder` | Gives the name of the disc folder that holds the current rally's stages. |
| [GAME 800CF1F4](../GAME/func_800CF1F4.c) | `trk_get_stage_path` | Gives the disc name of the current stage's files, without the ending. |
| [GAME 800D0ECC](../GAME/func_800D0ECC.c) | `trk_reset_weather` | Puts the falling rain or snow and the road wetness back to their start-of-stage values for every view and every car. |
| [GAME 800D0FB0](../GAME/func_800D0FB0.c) | `trk_update_route_weather` | For each car, works out a condition that changes gradually along the stage, probably how wet the road is at that point. |
| [GAME 800D6554](../GAME/func_800D6554.c) | `trk_get_wetness_at_car` | Tells how far the road under a car has changed from its dry to its wet state, which decides the grip there. |
| [GAME 800D6894](../GAME/func_800D6894.c) | `trk_get_wetness_change` | Tells how wet the road is at the start and at the end of the stage, and between which points of the route it changes. |
| [SETUP 80060090](../SETUP/func_80060090.c) | `trk_get_surface_mix` | Gives the list of road surfaces of a stage, each with its percentage, and says how many there are. |
| [SETUP 800600DC](../SETUP/func_800600DC.c) | `trk_get_stage_info_name` | Gives the piece of text, probably the stage's name, shown on the stage information panel of the service area. |
| [SETUP 8006010C](../SETUP/func_8006010C.c) | `trk_get_stage_info` | Finds the information card of a stage, which holds its length and its road surfaces. |
| [SLUS 8001FC84](../SLUS/func_8001FC84.c) | `track_get_stage_weather` | Gives the weather of a stage as two values, for its start and its end; arcade races use one fixed value for both. |
| [SLUS 8001FD70](../SLUS/func_8001FD70.c) | `track_get_start_time_of_day` | Gives the clock time at the start of the stage, written as hours and minutes (2100 = nine in the evening), used to decide day, night and headlights. |
| [SLUS 8001FF04](../SLUS/func_8001FF04.c) | `trk_get_end_time_of_day` | Gives the clock time at the end of the stage, written as hours and minutes, used for the light and how far one can see. Arcade races have a single time. |
| [SLUS 80020C4C](../SLUS/func_80020C4C.c) | `trk_list_rally_weathers` | Makes a sorted list, without repeats, of the kinds of weather the current rally can have, for the weather choice in the menu. |
| [SLUS 80020D8C](../SLUS/func_80020D8C.c) | `trk_get_stage_hour` | Gives the clock time at the start or end of any stage of any rally, written as hours and minutes. |
| [SLUS 80020DDC](../SLUS/func_80020DDC.c) | `track_is_night` | Tells whether the current stage is run at night. |
| [SLUS 80020DF4](../SLUS/func_80020DF4.c) | `trk_set_night` | Marks the current stage as run at night or not. |
| [SLUS 80020E1C](../SLUS/func_80020E1C.c) | `track_get_rally` | Tells which rally (country) is being driven, counting from 0. |
| [SLUS 80020E34](../SLUS/func_80020E34.c) | `trk_set_rally` | Stores which rally (country) is going to be driven. |
| [SLUS 80020E60](../SLUS/func_80020E60.c) | `trk_get_prepared_rally` | Tells for which rally the weather and car set-ups were last prepared, so that they are done once per rally. |
| [SLUS 80020E70](../SLUS/func_80020E70.c) | `trk_set_prepared_rally` | Remembers for which rally the weather and car set-ups have been prepared; minus one means none yet. |
| [SLUS 80020E7C](../SLUS/func_80020E7C.c) | `track_get_stage` | Tells which stage of the rally is being driven, counting from 0; number 10 is the special stage. |
| [SLUS 80020E94](../SLUS/func_80020E94.c) | `trk_set_stage` | Stores which stage of the rally is going to be driven and updates the facts that depend on it, such as whether it is the special stage. |
| [SLUS 80021018](../SLUS/func_80021018.c) | `trk_select_knockout_stage` | Chooses the track for a knockout duel: the special stage of the rally picked for the tournament. |
| [SLUS 80021138](../SLUS/func_80021138.c) | `trk_get_stage_forecast` | Gives the weather forecast shown to the player for a stage, which can differ from the weather that really comes. |
| [SLUS 8002114C](../SLUS/func_8002114C.c) | `trk_get_stage_fog_flag` | Finds the yes/no mark that says whether a stage is driven in fog. |
| [SLUS 8002115C](../SLUS/func_8002115C.c) | `trk_get_forecast_fog_flag` | Finds a second mark per stage which, when set, makes the forecast screen show one special value instead of the normal weather; the menus only ever set it to no. |
| [SLUS 800211F8](../SLUS/func_800211F8.c) | `trk_get_stage_temperature` | Finds the temperature of a stage, shown on the thermometer in the service area. |
| [SLUS 800215CC](../SLUS/func_800215CC.c) | `trk_get_weather_choices` | Gives the list of the different kinds of weather that can happen in the current rally. |
| [SLUS 800215D8](../SLUS/func_800215D8.c) | `trk_get_weather_choice_count` | Tells how many different kinds of weather can happen in the current rally. |
| [SLUS 80030C58](../SLUS/func_80030C58.c) | `trk_add_scenery_object` | Adds one placed object, such as a tree or a sign, to the list of scenery objects. |
| [SLUS 80030C84](../SLUS/func_80030C84.c) | `trk_sort_scenery_into_squares` | Hands every scenery object to the track square it stands on. On a split screen only the objects marked as always present are kept, so there is less to draw. |
| [SLUS 80030D38](../SLUS/func_80030D38.c) | `trk_take_first_scenery_object` | Removes the newest scenery object from the list and hands it over. The sky loader uses it to keep its sky models out of the scenery. |
| [SLUS 80030D6C](../SLUS/func_80030D6C.c) | `trk_count_scenery_objects` | Tells how many scenery objects are in the list. |
| [SLUS 80030DA0](../SLUS/func_80030DA0.c) | `trk_get_next_object_in_square` | From one scenery object, gives the next one standing on the same track square, or nothing at the end. |
| [SLUS 80030DC8](../SLUS/func_80030DC8.c) | `trk_set_full_scenery` | Chooses between all the scenery objects and only the ones marked as always present. |
| [SLUS 80032004](../SLUS/func_80032004.c) | `trk_build_knockable_model` | Builds a separate, movable copy of a roadside object's model, turned straight and with the direction each face looks, so it can tumble when hit. Shapes using more than 300 points are refused. |
| [SLUS 80032814](../SLUS/func_80032814.c) | `trk_clear_scenery_list` | Clean-up job that empties the list of scenery objects when that part of the game closes. |
| [SLUS 800328E8](../SLUS/func_800328E8.c) | `trk_get_knockable_model_size` | Tells how much memory the last movable copy of a roadside object took; the game asks but does nothing with the answer. |
| [SLUS 800328F8](../SLUS/func_800328F8.c) | `trk_find_visible_squares` | Finds which track squares the camera can see, walking outwards in a spiral from the camera's own square and stopping when enough are found, then adds the square the camera belongs to. |
| [SLUS 80032D80](../SLUS/func_80032D80.c) | `trk_build_square_grid` | When a stage loads, works out the grid of map squares it is cut into (size, rows, columns), then files every piece of scenery and every invisible wall under the square it stands on. |
| [SLUS 80033114](../SLUS/func_80033114.c) | `trk_find_square_and_neighbours` | Finds which map square a car is on and, when it is close to an edge, also names the up to three squares next to it, so the game checks collisions there too. |
| [SLUS 80033340](../SLUS/func_80033340.c) | `trk_clear_visible_squares` | Wipes the marks that say which map squares can be seen, before they are worked out again for a view. |
| [SLUS 8003336C](../SLUS/func_8003336C.c) | `trk_get_square_at_point` | Tells which square of the stage's map a point stands on, or that it is outside the map. |
| [SLUS 80033424](../SLUS/func_80033424.c) | `trk_is_square_visible` | Says whether a map square is among those seen in the current view, so that things standing on hidden squares are not drawn; a number outside the map counts as visible. |
| [SLUS 8003347C](../SLUS/func_8003347C.c) | `trk_forget_square_grid` | Clean-up job: when the race closes, forgets the stage's grid of map squares, its scenery and its walls. |
| [SLUS 800334EC](../SLUS/func_800334EC.c) | `trk_get_column_and_row` | Turns a position on the stage into the column and row of the map square under it, without checking that it is inside the map. |
| [SLUS 80033548](../SLUS/func_80033548.c) | `trk_add_visible_square` | Adds a map square to the list of squares to draw, unless it is already there; used so that the square the camera itself is in is always drawn. |
| [SLUS 800335F8](../SLUS/func_800335F8.c) | `trk_set_max_visible_squares` | Sets how many map squares may be drawn at once, never more than 32, and gives back the old limit: 16 with the normal view, 12 with the smaller split-screen one. |
