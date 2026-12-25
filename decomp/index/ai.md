# Other cars

The rival cars in arcade races and the ghost car.

| piece | name | what it does |
|---|---|---|
| [FRONTEND 80065454](../FRONTEND/func_80065454.c) | `ai_choose_rival_cars` | Chooses the car models of the arcade rivals: two drive the player's car and the others get two different models drawn from the same class; the self-playing demo uses fixed cars. |
| [GAME 8006ECCC](../GAME/func_8006ECCC.c) | `ai_load_driving_file` | Asks for the rivals' driving file to be set up while the race is loading, and passes back where the free memory after it begins. |
| [GAME 8006ECEC](../GAME/func_8006ECEC.c) | `ai_stub_cleanup_yes` | Does nothing and always answers yes; it is registered as the clean-up job of the rival cars, which have nothing to clean up. |
| [GAME 8006ECF4](../GAME/func_8006ECF4.c) | `ai_unpack_driving_file` | Picks one of three driving files for the rival cars according to the difficulty, moves it into place, and finds every table inside it, ending with the lines the rivals follow. |
| [GAME 8009E8E0](../GAME/func_8009E8E0.c) | `ai_setup_ghost_car` | Marks a car as the ghost car and hides one special kind of piece in its two models. |
| [GAME 8009EA10](../GAME/func_8009EA10.c) | `ai_start_ghost` | Starts the ghost car driving its recorded run from a chosen point. |
| [GAME 8009EA78](../GAME/func_8009EA78.c) | `ai_stop_ghost` | Stops the ghost car's recorded run. |
| [GAME 8009EAA0](../GAME/func_8009EAA0.c) | `ai_swap_ghost_recording` | Turns the lap just driven into the new ghost, by swapping the player's recording with the ghost's. |
| [GAME 8009EADC](../GAME/func_8009EADC.c) | `ai_mark_new_ghost` | Notes which player's run should become the new ghost. |
| [GAME 8009EAE8](../GAME/func_8009EAE8.c) | `ai_prepare_ghost_recording` | Gets the recording the ghost car will follow: keeps the one already in memory, or makes an empty one with 4500 entries. |
| [GAME 8009EB64](../GAME/func_8009EB64.c) | `ai_get_ghost_player` | Tells which player's car and setup the ghost should use, or none, in which case the ghost keeps the car it was given. |
| [GAME 8009EB74](../GAME/func_8009EB74.c) | `ai_is_ghost_running` | Tells whether the ghost car is currently driving its recorded run. |
| [GAME 8009EB9C](../GAME/func_8009EB9C.c) | `ai_hide_ghost_model_parts` | Goes through a branch of the ghost car's model and hides every piece of one special kind. |
| [GAME 800A2598](../GAME/func_800A2598.c) | `ai_slow_recorded_rival` | Makes a recorded rival beatable by freezing it for one tick every so often, up to a set number of times. |
| [GAME 800E57D4](../GAME/func_800E57D4.c) | `ai_init_rivals` | Gets the computer rivals ready when an arcade race with rivals is loaded. |
| [GAME 800E5804](../GAME/func_800E5804.c) | `ai_drive_rival_car` | Drives one rival car for one tick: looks at the road, lets a small trained neural network choose steering, throttle, brake and handbrake, then corrects for obstacles, spins and leaving the road. |
| [GAME 800E5D6C](../GAME/func_800E5D6C.c) | `ai_set_rival_start_revs` | Rolls the dice for each rival's engine speed on the start line: about six in ten get almost full revs, the others none; at the green light it also puts them in first gear. |
| [GAME 800E5F30](../GAME/func_800E5F30.c) | `ai_pick_recovery_move` | Decides if a rival is off the road, too close to the edge or facing the wrong way, and picks the rescue: steer either way with throttle or brake, or none. |
| [GAME 800E62C4](../GAME/func_800E62C4.c) | `ai_run_neural_net` | Runs one of the rivals' small neural networks: multiplies the inputs by trained weights, adds them up and squashes the result, layer after layer. |
| [GAME 800E64CC](../GAME/func_800E64CC.c) | `ai_avoid_slow_car` | Looks for a slow car just ahead in the rival's path and says which way to steer round it, also braking when the rival is going fast. |
| [GAME 800E6940](../GAME/func_800E6940.c) | `ai_find_car_to_ram` | With one of the bonus cheats on, looks for a car right alongside the rival, facing the same way, and says which side it is on so the rival steers into it. |
| [GAME 800E6D38](../GAME/func_800E6D38.c) | `ai_drive_finished_player_car` | In arcade races with rivals, takes over a player's car once the race is over and drives it gently along the route: steers, speeds up when slow, brakes when fast. |
| [GAME 800E6FC8](../GAME/func_800E6FC8.c) | `ai_reset_rival_state` | Resets everything the rivals need before a race: their network constants, who drives each car, their starting revs and the car count. |
| [GAME 800E7004](../GAME/func_800E7004.c) | `ai_launch_rivals` | Sets the rivals' starting revs again and, when the race really starts, sends them off in first gear; on a restart it only rolls new revs. |
| [GAME 800E7028](../GAME/func_800E7028.c) | `ai_unassign_rival_pads` | Marks every car that no player is driving as having no controller; in the demo that is all six cars. |
| [GAME 800E708C](../GAME/func_800E708C.c) | `ai_get_road_edge_distance` | Tells how much road a rival has left before the outer edge; the game uses it to skip the scenery collision work for rivals safely on the road. |
| [GAME 800E70A8](../GAME/func_800E70A8.c) | `ai_wants_to_shoot` | Tells whether a rival has decided to fire at the player this tick, when the shooting cheat is on. |
| [GAME 800E73B0](../GAME/func_800E73B0.c) | `ai_init_network_bias` | Sets the constant input, always 1, in each of the four layers of the rivals' neural network. |
| [GAME 800E73DC](../GAME/func_800E73DC.c) | `ai_compute_rival_controls` | Runs the neural networks chosen for this part of the road and hands back five values: steer one way, steer the other, throttle, brake, handbrake. |
| [GAME 800E7510](../GAME/func_800E7510.c) | `ai_pick_driving_style` | Looks up, for the kind of road at this point, which racing line and which set of neural networks this rival should use. |
| [GAME 800E75A8](../GAME/func_800E75A8.c) | `ai_store_car_count` | Notes how many cars are in the race, so the rivals know how many others to watch for. |
| [GAME 800E75DC](../GAME/func_800E75DC.c) | `ai_aim_at_player` | With the shooting cheat on, checks whether the first player's car is just ahead and in the rival's sights, and decides to fire. |
| [GAME 800E78E4](../GAME/func_800E78E4.c) | `ai_measure_road_ahead` | Measures everything a computer driver looks at: speed, sliding, distance from the middle of the road, and the angle and speed compared with the road ahead and the ideal racing line. |
| [GAME 800E8068](../GAME/func_800E8068.c) | `ai_load_racing_lines` | Sets up the rivals' racing lines after loading, moving each one so that it starts from the track's first route point. |
| [GAME 800E8130](../GAME/func_800E8130.c) | `ai_load_net_inputs` | Copies the measurements a neural network asks for (speed, angles, distance from the middle of the road) into its input slots. |
| [GAME 800E9D0C](../GAME/func_800E9D0C.c) | `ai_set_rival_tyre_limits` | Works out how much force each tyre of a rival car can take, gripping and sliding, from the car's weight and the road surface. |
| [GAME 800E9DEC](../GAME/func_800E9DEC.c) | `ai_turn_rival_car` | Turns a rival car's nose directly towards where it steers, faster with speed but up to a limit, and adds a sideways push at the front wheels, three times stronger with the handbrake. |
| [GAME 800EA2EC](../GAME/func_800EA2EC.c) | `ai_move_rival_car` | Adds up the forces on a rival car, takes off air drag, and moves and turns the car by one step. |
| [GAME 800EAD04](../GAME/func_800EAD04.c) | `ai_apply_rival_tyre_forces` | Works out wheel spin, braking and the push of each tyre of a rival car on the road; on expert, two arcade races secretly give rivals extra sideways grip. |
| [GAME 800EBCB8](../GAME/func_800EBCB8.c) | `ai_update_rival_wheel_slip` | Keeps a running memory of how much each wheel of a rival has been slipping on the same surface, used to change its grip on loose ground. |
| [GAME 800EBE4C](../GAME/func_800EBE4C.c) | `ai_compute_rival_drive_force` | Turns the engine's pull into turning force at a rival's wheels: engine damage, losses at high revs, the gear, and the split between front and rear. |
| [GAME 800EBF28](../GAME/func_800EBF28.c) | `ai_update_rival_engine_revs` | Updates a rival's engine speed: free-revving up to the limiter in neutral, otherwise following how fast the driven wheels turn in the current gear. |
| [GAME 800EC080](../GAME/func_800EC080.c) | `ai_lean_rival_body` | Leans a rival's body when it speeds up, brakes or corners, like a spring that settles back, up to about 5 degrees. |
| [GAME 800EC574](../GAME/func_800EC574.c) | `ai_settle_car_on_ground` | Keeps a rival car on the road with a single ground check under its middle: finds the ground height and slope, lines the car up with it, lifts it out if it sinks, or lets it fall and tip when airborne. |
| [GAME 800ECE9C](../GAME/func_800ECE9C.c) | `ai_place_car_body` | Puts the visible body of a rival car in its place: follows the car's direction, adds the body lean when it is on the ground, and lifts it to its ride height. |
| [GAME 800ED048](../GAME/func_800ED048.c) | `ai_compute_axle_velocities` | Works out how fast the front and the rear of a rival car are moving over the ground, adding the car's turning to its forward motion. |
| [GAME 800ED260](../GAME/func_800ED260.c) | `ai_run_rival_physics` | Moves the rival cars with a lighter version of the driving physics: grip, gears, engine, steering, tyre forces and body lean, one stage at a time for all of them. A rival that has been hit gets the full physics instead. |
| [GAME 800ED940](../GAME/func_800ED940.c) | `ai_finish_rival_step` | Last part of a rival car's movement each tick: turns the wheels, sets the car on the ground and places its body. |
| [GAME 800FCB88](../GAME/func_800FCB88.c) | `ai_set_tyre_grip` | Gives a rival car's tyres their grip for the surface under them, counting the tyre type fitted and how far spinning or sliding wheels have dug in. Unlike the player's version it does not blend in a second surface. |
| [GAME 800FCF78](../GAME/func_800FCF78.c) | `ai_choose_head_to_head_rivals` | Chooses who races against whom in the two-car stages: in a rally championship, usually the nearest free computer driver ahead in the standings; in one other mode the fastest computer drivers in order; in the knockout, the drawn pairs. |
| [GAME 800FD69C](../GAME/func_800FD69C.c) | `ai_set_rival_slowdown` | Works out how often and how many times a head-to-head rival must be held back so that its recorded run ends with the finish time planned for it. |
| [GAME 800FD7C8](../GAME/func_800FD7C8.c) | `ai_get_head_to_head_rival` | Gives the driver chosen as the opponent for a given turn of a two-car stage. |
| [GAME 800FD8FC](../GAME/func_800FD8FC.c) | `ai_get_rival_slowdown_interval` | Gives how many ticks pass between one hold-back of the head-to-head rival and the next. |
| [GAME 800FD950](../GAME/func_800FD950.c) | `ai_get_rival_slowdown_count` | Gives how many times in all the head-to-head rival is to be held back for one tick. |
| [SLUS 8001CF1C](../SLUS/func_8001CF1C.c) | `ai_get_computer_driver` | Tells which computer driver fills a starting place, or minus one if a human has it. |
