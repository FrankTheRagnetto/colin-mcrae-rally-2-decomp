# Maths

Small number helpers: angles, vectors, random numbers.

| piece | name | what it does |
|---|---|---|
| [FRONTEND 8006126C](../FRONTEND/func_8006126C.c) | `math_count_set_bits` | Counts how many switches are on in a packed set of 32 yes/no values. |
| [GAME 8007BD0C](../GAME/func_8007BD0C.c) | `math_blend_transforms` | Mixes two placements (direction and position) by given amounts, keeping the result a clean rotation; used to make cameras follow and glide smoothly. |
| [GAME 8007C0BC](../GAME/func_8007C0BC.c) | `math_pitch_transform` | Tips a placement up or down by an angle around its own sideways line, without moving it; used to tilt cameras. |
| [GAME 8007D020](../GAME/func_8007D020.c) | `math_level_transform` | Straightens a direction so that its up points straight up, keeping where it faces on the flat; used to keep the chase camera level. |
| [GAME 800A0E14](../GAME/func_800A0E14.c) | `math_rotate_axes` | Turns an object, such as a car, wheel or flying part, by three small angles about its own axes and keeps its shape true. |
| [GAME 800E823C](../GAME/func_800E823C.c) | `math_get_direction_angle` | Gives the compass-like direction, in degrees, of a line from its two ground distances. |
| [GAME 800E8304](../GAME/func_800E8304.c) | `math_wrap_degrees` | Brings an angle back into the range from -180 to +180 degrees. |
| [SETUP 80066888](../SETUP/func_80066888.c) | `math_turn_point_with_car` | Finds where a point fixed to a car would be if the car were turned to a given angle, and leaves the car as it was. |
| SLUS 80015140 | `math_mul_fixed` | Multiplies two numbers with fractions, the way the whole game does its sums. |
| SLUS 8001515C | `math_div_fixed` | Divides one number with fractions by another, by multiplying by one over the second; it does not guard against dividing by zero. |
| SLUS 80015190 | `math_reciprocal_fixed` | Works out one divided by a number with fractions; it does not guard against zero. |
| SLUS 800151A8 | `math_arcsine` | Looks up the angle whose sine is the given number. |
| SLUS 80015214 | `math_arccosine` | Finds the angle between two directions from how closely they line up; used for ground slopes, rollover and light beams. |
| SLUS 80015288 | `math_rotate_vector` | Turns a direction or point by a rotation, using the console's 3D chip. |
| SLUS 80015580 | `math_rotate_vector_inverse` | Turns a direction or point by the opposite of a rotation, for example from world directions back to the car's own. |
| SLUS 80015E78 | `math_set_identity_transform` | Resets a placement to neutral: no rotation, no movement, normal size. |
| SLUS 80015EB8 | `math_scale_transform_by_axis` | Stretches a placement by a different amount in each of the three directions; nothing found uses it. |
| SLUS 80015F00 | `math_scale_transform` | Makes a placement larger or smaller by the same amount in all directions; the game uses it to dim the lights on a model. |
| SLUS 80015F3C | `math_make_scale_transform` | Builds a placement that only stretches, by a separate amount in each direction. |
| SLUS 80015F84 | `math_combine_transforms` | Joins two placements (rotation plus position) into one, such as a part on a car on the track. |
| SLUS 80016578 | `math_cross_product` | Finds the direction at right angles to two given directions. |
| SLUS 80016640 | `math_scale_vector` | Makes a 3D direction longer or shorter by multiplying its three parts by one number. |
| SLUS 800166BC | `math_divide_vector` | Divides the three parts of a 3D direction by one number, giving zero if that number is zero; mostly used to bring a direction to length one. |
| SLUS 800166F8 | `math_dot_product` | Multiplies two 3D directions together into one number that tells how much they point the same way. |
| SLUS 80016768 | `math_vector_length` | Measures how long a 3D direction is, or how far apart two points are. |
| SLUS 800167F4 | `math_vector_length_2d` | Measures the length of a flat, two-number direction. The night headlights use it for the distance on the ground between the light and each corner of the road. |
| SLUS 8002CA10 | `math_rotate_far_vector` | Turns a direction or position by a rotation, splitting it into a big and a small part so that far-away points stay exact. |
| [SLUS 8002E0F8](../SLUS/func_8002E0F8.c) | `math_set_matrix` | Writes a whole placement (three directions and a position) into an object of the world. |
| [SLUS 8002E188](../SLUS/func_8002E188.c) | `math_get_matrix` | Reads the whole placement (three directions and a position) of an object of the world into a copy. |
| [SLUS 8002E218](../SLUS/func_8002E218.c) | `math_get_matrix_position` | Reads the position (x, y, z) out of an object's placement in the world. |
| [SLUS 8002E23C](../SLUS/func_8002E23C.c) | `math_get_matrix_x_axis` | Reads the sideways direction out of an object's placement in the world. |
| [SLUS 8002E260](../SLUS/func_8002E260.c) | `math_get_matrix_y_axis` | Reads the upward direction out of an object's placement in the world. |
| [SLUS 8002E284](../SLUS/func_8002E284.c) | `math_get_matrix_z_axis` | Reads the forward direction out of an object's placement in the world. |
| [SLUS 8002E2CC](../SLUS/func_8002E2CC.c) | `math_set_matrix_x_axis` | Writes the sideways direction into an object's placement in the world. |
| [SLUS 8002E2F0](../SLUS/func_8002E2F0.c) | `math_set_matrix_z_axis` | Writes the forward direction into an object's placement in the world. |
| [SLUS 8002E314](../SLUS/func_8002E314.c) | `math_set_matrix_y_axis` | Writes the upward direction into an object's placement in the world. |
| [SLUS 8003D9A4](../SLUS/func_8003D9A4.c) | `math_invert_matrix` | Works out the exact opposite of a position-and-rotation, for example to go from the world to the camera's point of view; if there is no opposite it gives the neutral one. |
| [SLUS 80047688](../SLUS/func_80047688.c) | `math_normalize_vector` | Turns an arrow of any length into one of length one with the same direction, shrinking very long ones first so the numbers do not overflow. |
| [SLUS 8004778C](../SLUS/func_8004778C.c) | `math_get_vector_length` | Measures the length of an arrow, even a very long one, by shrinking it first and scaling the answer back up; used for distances to the camera and to sounds. |
