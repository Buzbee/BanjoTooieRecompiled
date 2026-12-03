/* Host functions the patches call, at dummy addresses that N64Recomp turns
   into calls by name (patches.toml's use_absolute_symbols). The host defines
   each as void name(uint8_t* rdram, recomp_context* ctx) (src/game_patches.cpp). */
osWritebackDCache_recomp = 0x8F000000;   /* the runtime's (patches.h) */
tooie_option = 0x8F000004;               /* the Game tab's options (options.h) */
tooie_option_clear = 0x8F000008;
tooie_right_stick = 0x8F000020;          /* the right stick, for the analog camera (analog_camera.c) */
tooie_cstick_buttons = 0x8F000024;       /* whether the right stick presses C buttons (analog_camera.c) */
tooie_gyro = 0x8F000028;                 /* the controller's turn and tilt, for aiming (aim_controls.c) */
tooie_shooter_buttons = 0x8F00002C;      /* the Breegull Blaster's controls on (aim_controls.c) */
tooie_trot_active = 0x8F000030;          /* whether a toggled Talon Trot is running (talon_trot.c) */
tooie_camera_event = 0x8F000034;       /* a camera was reset, copied, born, freed or moved (camera_cuts.c) */
