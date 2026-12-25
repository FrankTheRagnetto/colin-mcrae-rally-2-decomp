# Sony's library

Ready-made code from Sony's PlayStation kit (drawing, sound, CD, pad, memory card). Not written by the game's team.

| piece | name | what it does |
|---|---|---|
| BOOT 8005C65C | `DecDCTvlc` | Sony library function (LIBPRESS). |
| [BOOT 8005C9AC](../BOOT/func_8005C9AC.c) | `DecDCTReset` | Sony library function (LIBPRESS). |
| [BOOT 8005C9E0](../BOOT/func_8005C9E0.c) | `DecDCTin` | Sony library function (LIBPRESS). |
| [BOOT 8005CA5C](../BOOT/func_8005CA5C.c) | `DecDCTout` | Sony library function (LIBPRESS): asks the film-unpacking chip to deliver the unpacked picture into memory. |
| [BOOT 8005CA7C](../BOOT/func_8005CA7C.c) | `DecDCToutCallback` | Sony library function (LIBPRESS). |
| [BOOT 8005CAA0](../BOOT/func_8005CAA0.c) | `sony_mdec_reset` | Sony library internals: resets the console's film-unpacking chip and, on a full reset, loads its standard tables again. |
| [BOOT 8005CB90](../BOOT/func_8005CB90.c) | `sony_mdec_send_data` | Sony library internals: sends packed film data to the film-unpacking chip. |
| [BOOT 8005CC20](../BOOT/func_8005CC20.c) | `sony_mdec_receive_data` | Sony library internals: collects unpacked picture data from the film-unpacking chip into memory. |
| [BOOT 8005CCAC](../BOOT/func_8005CCAC.c) | `sony_mdec_wait_input` | Sony library internals: waits until the film-unpacking chip has taken all its data, and resets it if that takes too long. |
| [BOOT 8005CD40](../BOOT/func_8005CD40.c) | `sony_mdec_wait_output` | Sony library internals: waits until the film-unpacking chip has delivered its picture data, and resets it if that takes too long. |
| [BOOT 8005CDD4](../BOOT/func_8005CDD4.c) | `sony_mdec_get_status` | Sony library internals: reads the film-unpacking chip's status; no caller was found. |
| [BOOT 8005CDEC](../BOOT/func_8005CDEC.c) | `sony_mdec_timeout_reset` | Sony library internals: when the film-unpacking chip stops answering, reports it to a message routine that is empty in this game and resets the chip. |
| BOOT 8006D9EC | `sony_film_table_word` | Not code: one number in the middle of a table of paired numbers that only the two film-playing programs carry; most likely part of the tables Sony's film unpacker uses. |
| FRONTEND CdMix_v2 | `CdMix` | Sony library function (LIBCD). |
| GAME GetVideoMode_v2 | `GetVideoMode` | Sony library function. |
| INTRO 8005B948 | `DecDCTvlc` | Sony library function (LIBPRESS). |
| [INTRO 8005BC98](../INTRO/func_8005BC98.c) | `DecDCTReset` | Sony library function (LIBPRESS). |
| [INTRO 8005BCCC](../INTRO/func_8005BCCC.c) | `DecDCTin` | Sony library function (LIBPRESS). |
| [INTRO 8005BD48](../INTRO/func_8005BD48.c) | `DecDCTout` | Sony library function (LIBPRESS): asks the film-unpacking chip to deliver the unpacked picture into memory. |
| [INTRO 8005BD68](../INTRO/func_8005BD68.c) | `DecDCToutCallback` | Sony library function (LIBPRESS). |
| [INTRO 8005BD8C](../INTRO/func_8005BD8C.c) | `sony_mdec_reset_intro` | Resets the console's video unpacking chip, and on a full reset also reloads its standard picture-quality and conversion tables. |
| [INTRO 8005BE7C](../INTRO/func_8005BE7C.c) | `sony_mdec_send_data_intro` | Sends a block of compressed picture data to the console's video unpacking chip. |
| [INTRO 8005BF0C](../INTRO/func_8005BF0C.c) | `sony_mdec_receive_data_intro` | Starts fetching unpacked picture data from the console's video unpacking chip into memory. |
| [INTRO 8005BF98](../INTRO/func_8005BF98.c) | `sony_mdec_wait_input_intro` | Waits until the video unpacking chip has taken all the compressed data, giving up and resetting it if it takes too long. |
| [INTRO 8005C02C](../INTRO/func_8005C02C.c) | `sony_mdec_wait_output_intro` | Waits until the unpacked picture data has all arrived in memory, giving up and resetting the chip if it takes too long. |
| [INTRO 8005C0C0](../INTRO/func_8005C0C0.c) | `sony_mdec_get_status_intro` | Reads the current state of the console's video unpacking chip; nothing in the game was found using it. |
| [INTRO 8005C0D8](../INTRO/func_8005C0D8.c) | `sony_mdec_timeout_reset_intro` | When the video unpacking chip stops answering, reports it (the report is switched off in this version) and resets the chip. |
| INTRO 8006CCB8 | `sony_film_table_word` | Not code: one number in the middle of a table of paired numbers that only the two film-playing programs carry; most likely part of the tables Sony's film unpacker uses. |
| [SLUS 8002549C](../SLUS/func_8002549C.c) | `PadInitDirect` | Sony library function (LIBPAD). |
| [SLUS 800264A0](../SLUS/func_800264A0.c) | `sprintf` | Sony library function (LIBC2). |
| SLUS ResetGraph_v5 | `ResetGraph` | Sony library function (LIBGPU). |
| SLUS SetDispMask_v3 | `SetDispMask` | Sony library function (LIBGPU). |
| SLUS DrawSync_v2 | `DrawSync` | Sony library function (LIBGPU). |
| SLUS ClearImage_v3 | `ClearImage` | Sony library function (LIBGPU). |
| SLUS ClearImage2_v3 | `ClearImage2` | Sony library function (LIBGPU). |
| [SLUS 800286F4](../SLUS/func_800286F4.c) | `LoadImage` | Sony library function (LIBGPU). |
| [SLUS 80028754](../SLUS/func_80028754.c) | `StoreImage` | Sony library function (LIBGPU). |
| SLUS ClearOTagR_v2 | `ClearOTagR` | Sony library function (LIBGPU). |
| SLUS DrawPrim_v2 | `DrawPrim` | Sony library function (LIBGPU). |
| SLUS DrawOTag_v2 | `DrawOTag` | Sony library function (LIBGPU). |
| SLUS PutDrawEnv_v3 | `PutDrawEnv` | Sony library function (LIBGPU). |
| SLUS PutDispEnv_v5 | `PutDispEnv` | Sony library function (LIBGPU). |
| SLUS SetDrawArea_v3 | `SetDrawArea` | Sony library function (LIBGPU). |
| SLUS SetDrawOffset_v3 | `SetDrawOffset` | Sony library function (LIBGPU). |
| SLUS SetDrawEnv_v5 | `SetDrawEnv` | Sony library function (LIBGPU). |
| SLUS _GPU_ResetCallback | `_GPU_ResetCallback` | Sony library function (LIBGPU). |
| SLUS ExitCriticalSection | `ExitCriticalSection` | Sony library function (LIBAPI). |
| [SLUS 8002A8D4](../SLUS/func_8002A8D4.c) | `puts` | Sony library function (LIBC2). |
| SLUS FlushCache | `FlushCache` | Sony library function (LIBAPI). |
| SLUS VSync_v3 | `VSync` | Sony library function (LIBETC). |
| SLUS EnterCriticalSection | `EnterCriticalSection` | Sony library function (LIBAPI). |
| SLUS copyVECTOR | `copyVECTOR` | Sony library function. |
| SLUS CatPrim | `CatPrim` | Sony library function. |
| [SLUS 800341D0](../SLUS/func_800341D0.c) | `strlen` | Sony library function (LIBC2). |
| [SLUS 80034210](../SLUS/func_80034210.c) | `strcmp` | Sony library function (LIBC2). |
| [SLUS 80034280](../SLUS/func_80034280.c) | `rand` | Sony library function (LIBC2). |
| [SLUS 800342B0](../SLUS/func_800342B0.c) | `srand` | Sony library function (LIBC2). |
| [SLUS 800342C0](../SLUS/func_800342C0.c) | `strcpy` | Sony library function (LIBC2). |
| SLUS SetRCnt_v3 | `SetRCnt` | Sony library function (LIBAPI). |
| SLUS GetRCnt | `GetRCnt` | Sony library function (LIBAPI). |
| [SLUS 80034A3C](../SLUS/func_80034A3C.c) | `AddPrim` | Sony library function (LIBGPU). |
| [SLUS 80034A7C](../SLUS/func_80034A7C.c) | `SetDefDrawEnv` | Sony library function (LIBGPU). |
| [SLUS 80034B3C](../SLUS/func_80034B3C.c) | `SetDefDispEnv` | Sony library function (LIBGPU). |
| [SLUS 80036724](../SLUS/func_80036724.c) | `_padIsVsync` | Sony library function (LIBPAD). |
| [SLUS 8003678C](../SLUS/func_8003678C.c) | `_padIntPad` | Sony library function (LIBPAD). |
| [SLUS 8003691C](../SLUS/func_8003691C.c) | `_padInitSioMode` | Sony library function (LIBPAD). |
| [SLUS 80036C50](../SLUS/func_80036C50.c) |  |  |
| [SLUS 80036D40](../SLUS/func_80036D40.c) | `_padSioRW` | Sony library function (LIBPAD). |
| [SLUS 80036F64](../SLUS/func_80036F64.c) | `_padSioRW2` | Sony library function (LIBPAD). |
| [SLUS 800371E0](../SLUS/func_800371E0.c) | `_padClrIntSio0` | Sony library function (LIBPAD). |
| [SLUS 80037270](../SLUS/func_80037270.c) | `_padWaitRXready` | Sony library function (LIBPAD). |
| [SLUS 80037298](../SLUS/func_80037298.c) | `_padSetCmd` | Sony library function (LIBPAD). |
| [SLUS 800372A8](../SLUS/func_800372A8.c) | `_padSendAtLoadInfo` | Sony library function (LIBPAD). |
| [SLUS 8003732C](../SLUS/func_8003732C.c) | `_padRecvAtLoadInfo` | Sony library function (LIBPAD). |
| [SLUS 8003759C](../SLUS/func_8003759C.c) | `_padGetActSize` | Sony library function (LIBPAD). |
| [SLUS 800375D4](../SLUS/func_800375D4.c) | `_padLoadActInfo` | Sony library function (LIBPAD). |
| [SLUS 800376A8](../SLUS/func_800376A8.c) |  |  |
| [SLUS 80037750](../SLUS/func_80037750.c) |  |  |
| [SLUS 80037B48](../SLUS/func_80037B48.c) | `_padCmdParaMode` | Sony library function (LIBPAD). |
| [SLUS 80037B68](../SLUS/func_80037B68.c) |  |  |
| [SLUS 80037B7C](../SLUS/func_80037B7C.c) |  |  |
| [SLUS 80037B9C](../SLUS/func_80037B9C.c) |  |  |
| [SLUS 80037BBC](../SLUS/func_80037BBC.c) |  |  |
| [SLUS 80037BDC](../SLUS/func_80037BDC.c) |  |  |
| [SLUS 80037BF0](../SLUS/func_80037BF0.c) | `_padSetRC2wait` | Sony library function (LIBPAD). |
| [SLUS 80037C10](../SLUS/func_80037C10.c) | `_padChkRC2wait` | Sony library function (LIBPAD). |
| [SLUS 80037CB0](../SLUS/func_80037CB0.c) |  |  |
| [SLUS 80037CF8](../SLUS/func_80037CF8.c) |  |  |
| [SLUS 80037DD0](../SLUS/func_80037DD0.c) |  |  |
| [SLUS 80037E7C](../SLUS/func_80037E7C.c) |  |  |
| [SLUS 80037F98](../SLUS/func_80037F98.c) |  |  |
| [SLUS 80038594](../SLUS/func_80038594.c) | `_padInitDirPort` | Sony library function (LIBPAD). |
| [SLUS 80038684](../SLUS/func_80038684.c) |  |  |
| [SLUS 800386EC](../SLUS/func_800386EC.c) |  |  |
| [SLUS 800387E0](../SLUS/func_800387E0.c) |  |  |
| [SLUS 800387F0](../SLUS/func_800387F0.c) |  |  |
| [SLUS 800388AC](../SLUS/func_800388AC.c) |  |  |
| [SLUS 80038B28](../SLUS/func_80038B28.c) |  |  |
| [SLUS 80038B48](../SLUS/func_80038B48.c) |  |  |
| [SLUS 80038C58](../SLUS/func_80038C58.c) |  |  |
| [SLUS 80038EC4](../SLUS/func_80038EC4.c) | `_dirFailAuto` | Sony library function (LIBPAD). |
| [SLUS 80038FA4](../SLUS/func_80038FA4.c) |  |  |
| [SLUS 80038FD4](../SLUS/func_80038FD4.c) |  |  |
| [SLUS 80039008](../SLUS/func_80039008.c) |  |  |
| [SLUS 8003927C](../SLUS/func_8003927C.c) |  |  |
| [SLUS 8003934C](../SLUS/func_8003934C.c) |  |  |
| SLUS CdRead_v6 | `CdRead` | Sony library function (LIBCD). |
| SLUS CdReadSync_v5 | `CdReadSync` | Sony library function (LIBCD). |
| [SLUS 800397D4](../SLUS/func_800397D4.c) | `CdReadCallback` | Sony library function: sets which routine is called when a disc read has finished, and returns the previous one. |
| SLUS CdInit_v4 | `CdInit` | Sony library function (LIBCD). |
| [SLUS 80039944](../SLUS/func_80039944.c) | `CdSync` | Sony library function: checks, or waits for, the end of the last order given to the disc drive. |
| [SLUS 80039964](../SLUS/func_80039964.c) | `CdSyncCallback` | Sony library function: sets which routine is called when the disc drive has carried out an order, and returns the previous one. |
| [SLUS 80039984](../SLUS/func_80039984.c) |  |  |
| [SLUS 80039EC0](../SLUS/func_80039EC0.c) | `strcat` | Sony library function (LIBC2). |
| [SLUS 80039F70](../SLUS/func_80039F70.c) | `strchr` | Sony library function (LIBC2). |
| SLUS CdPosToInt | `CdPosToInt` | Sony library function (LIBCD). |
| [SLUS 8003A030](../SLUS/func_8003A030.c) | `CdIntToPos` | Sony library function (LIBCD). |
| SLUS CdControl_v4 | `CdControl` | Sony library function (LIBCD). |
| SLUS CdControlF_v4 | `CdControlF` | Sony library function (LIBCD). |
| [SLUS 8003A3B0](../SLUS/func_8003A3B0.c) | `CdControlB` | Sony library function (LIBCD). |
| [SLUS 8003A500](../SLUS/func_8003A500.c) | `memchr` | Sony library function (LIBC2). |
| [SLUS 8003A550](../SLUS/func_8003A550.c) | `memmove` | Sony library function (LIBC). |
| [SLUS 8003A5C0](../SLUS/func_8003A5C0.c) | `SpuGetKeyStatus` | Sony library function (LIBSPU). |
| [SLUS 8003A650](../SLUS/func_8003A650.c) | `SpuInitMalloc` | Sony library function (LIBSPU). |
| [SLUS 8003A6B0](../SLUS/func_8003A6B0.c) | `SpuSetTransferMode` | Sony library function (LIBSPU). |
| [SLUS 8003A6E0](../SLUS/func_8003A6E0.c) | `SpuSetTransferStartAddr` | Sony library function (LIBSPU). |
| [SLUS 8003A740](../SLUS/func_8003A740.c) | `SpuWrite` | Sony library function (LIBSPU): sends sound samples from memory to the sound chip. |
| [SLUS 8003A7A0](../SLUS/func_8003A7A0.c) | `_SpuInit` | Sony library function (LIBSPU). |
| [SLUS 8003A888](../SLUS/func_8003A888.c) | `SpuStart` | Sony library function (LIBSPU). |
| [SLUS 8003A900](../SLUS/func_8003A900.c) | `SpuSetCommonAttr` | Sony library function (LIBSPU). |
| [SLUS 8003AC80](../SLUS/func_8003AC80.c) | `SpuSetKey` | Sony library function (LIBSPU). |
| [SLUS 8003AE40](../SLUS/func_8003AE40.c) | `SpuMalloc` | Sony library function (LIBSPU). |
| [SLUS 8003B110](../SLUS/func_8003B110.c) | `SpuFree` | Sony library function (LIBSPU). |
| [SLUS 8003B190](../SLUS/func_8003B190.c) | `SpuInit` | Sony library function (LIBSPU): starts the sound chip from cold. |
| [SLUS 8003B1B0](../SLUS/func_8003B1B0.c) | `SpuIsTransferCompleted` | Sony library function (LIBSPU). |
| [SLUS 8003B260](../SLUS/func_8003B260.c) | `SpuQuit` | Sony library function (LIBSPU). |
| [SLUS 8003B2E0](../SLUS/func_8003B2E0.c) | `SpuSetVoiceAttr` | Sony library function (LIBSPU). |
| [SLUS 8003B8E0](../SLUS/func_8003B8E0.c) | `ResetCallback` | Sony library function (LIBETC). |
| [SLUS 8003B910](../SLUS/func_8003B910.c) | `InterruptCallback` | Sony library function (LIBETC). |
| [SLUS 8003B940](../SLUS/func_8003B940.c) | `DMACallback` | Sony library function (LIBETC). |
| [SLUS 8003B970](../SLUS/func_8003B970.c) | `VSyncCallbacks` | Sony library function (LIBETC). |
| [SLUS 8003B9A0](../SLUS/func_8003B9A0.c) |  |  |
| SLUS SetIntrMask_v2 | `SetIntrMask` | Sony library function (LIBETC). |
| SLUS GPU_cw | `GPU_cw` | Sony library function (LIBAPI). |
| [SLUS 8003BF04](../SLUS/func_8003BF04.c) | `SetVideoMode` | Sony library function (LIBETC). |
| SLUS GetVideoMode_v2 | `GetVideoMode` | Sony library function (LIBETC). |
| [SLUS 8003BF34](../SLUS/func_8003BF34.c) | `_putchar` | Sony library function (LIBC2). |
| [SLUS 8003C030](../SLUS/func_8003C030.c) | `_putchar_flash` | Sony library function (LIBC2). |
| [SLUS 8003C06C](../SLUS/func_8003C06C.c) | `startIntrVSync` | Sony library function (LIBETC). |
| [SLUS 8003C0C4](../SLUS/func_8003C0C4.c) |  |  |
| SLUS setIntrVSync | `setIntrVSync` | Sony library function. |
| [SLUS 8003C15C](../SLUS/func_8003C15C.c) |  |  |
| SLUS ChangeClearPAD | `ChangeClearPAD` | Sony library function (LIBAPI). |
| SLUS ChangeClearRCnt | `ChangeClearRCnt` | Sony library function (LIBAPI). |
| SLUS 8003C748 | `SetGeomScreen` | Sony library function (LIBGTE). |
| SLUS SquareRoot12_v3 | `SquareRoot12` | Sony library function (LIBGTE). |
| SLUS SetColorMatrix | `SetColorMatrix` | Sony library function (LIBGTE). |
| [SLUS 8003E46C](../SLUS/func_8003E46C.c) | `PadInfoMode` | Sony library function (LIBPAD). |
| [SLUS 8003E56C](../SLUS/func_8003E56C.c) | `PadGetState` | Sony library function (LIBPAD). |
| [SLUS 8003E63C](../SLUS/func_8003E63C.c) | `PadStartCom` | Sony library function (LIBPAD). |
| [SLUS 8003E708](../SLUS/func_8003E708.c) | `PadSetActAlign` | Sony library function (LIBPAD). |
| [SLUS 8003E784](../SLUS/func_8003E784.c) |  |  |
| [SLUS 8003E7AC](../SLUS/func_8003E7AC.c) |  |  |
| [SLUS 8003E878](../SLUS/func_8003E878.c) | `PadSetAct` | Sony library function (LIBPAD). |
| [SLUS 8003E8B8](../SLUS/func_8003E8B8.c) | `PadInfoAct` | Sony library function (LIBPAD). |
| [SLUS 8003E998](../SLUS/func_8003E998.c) | `strncmp` | Sony library function (LIBC2). |
| SLUS SetSp | `SetSp` | Sony library function (LIBAPI). |
| [SLUS 8003EA28](../SLUS/func_8003EA28.c) | `strncat` | Sony library function (LIBC2). |
| SLUS SetMem | `SetMem` | Sony library function (LIBAPI). |
| SLUS 8003EAD0 | `InitGeom` | Sony library function (LIBGTE). |
| SLUS EnableEvent | `EnableEvent` | Sony library function (LIBAPI). |
| SLUS OpenEvent | `OpenEvent` | Sony library function (LIBAPI). |
| SLUS SetDrawMode_v4 | `SetDrawMode` | Sony library function (LIBGPU). |
| [SLUS 8003F8BC](../SLUS/func_8003F8BC.c) | `bzero` | Sony library function (LIBC2). |
| [SLUS 8003F8EC](../SLUS/func_8003F8EC.c) | `CdDataCallback` | Sony library function (LIBCD). |
| [SLUS 8003F91C](../SLUS/func_8003F91C.c) |  |  |
| [SLUS 8003F93C](../SLUS/func_8003F93C.c) |  |  |
| [SLUS 8003F95C](../SLUS/func_8003F95C.c) |  |  |
| [SLUS 8003F97C](../SLUS/func_8003F97C.c) | `CdReadyCallback` | Sony library function that chooses which routine is called each time the disc drive has a piece of data ready, and gives back the old one. |
| [SLUS 8003F99C](../SLUS/func_8003F99C.c) |  |  |
| [SLUS 8003F9AC](../SLUS/func_8003F9AC.c) |  |  |
| [SLUS 8003F9BC](../SLUS/func_8003F9BC.c) |  |  |
| [SLUS 8003F9DC](../SLUS/func_8003F9DC.c) |  |  |
| [SLUS 8003F9EC](../SLUS/func_8003F9EC.c) |  |  |
| [SLUS 8003FA0C](../SLUS/func_8003FA0C.c) |  |  |
| SLUS CD_sync_v4 | `CD_sync` | Sony library function (LIBCD). |
| SLUS CD_ready_v4 | `CD_ready` | Sony library function (LIBCD). |
| SLUS CD_cw_v5 | `CD_cw` | Sony library function (LIBCD). |
| SLUS CD_flush_v3 | `CD_flush` | Sony library function (LIBCD). |
| SLUS CD_initvol_v3 | `CD_initvol` | Sony library function (LIBCD). |
| SLUS CD_init_v4 | `CD_init` | Sony library function (LIBCD). |
| SLUS CD_datasync_v4 | `CD_datasync` | Sony library function (LIBCD). |
| [SLUS 80040DD0](../SLUS/func_80040DD0.c) | `CD_set_test_parmnum` | Sony library function (LIBCD). |
| [SLUS 80040DDC](../SLUS/func_80040DDC.c) |  |  |
| SLUS DeliverEvent | `DeliverEvent` | Sony library function (LIBAPI). |
| [SLUS 80040EC8](../SLUS/func_80040EC8.c) | `_spu_init` | Sony library function (LIBSPU). |
| [SLUS 80041148](../SLUS/func_80041148.c) |  |  |
| [SLUS 80041308](../SLUS/func_80041308.c) | `_spu_FiDMA` | Sony library function (LIBSPU). |
| [SLUS 800413C4](../SLUS/func_800413C4.c) | `_spu_t` | Sony library function (LIBSPU). |
| [SLUS 80041644](../SLUS/func_80041644.c) | `_spu_Fw` | Sony library function (LIBSPU). |
| [SLUS 800416C8](../SLUS/func_800416C8.c) | `_spu_FsetRXX` | Sony library function (LIBSPU). |
| [SLUS 8004170C](../SLUS/func_8004170C.c) | `_spu_FsetRXXa` | Sony library function (LIBSPU). |
| [SLUS 800417B0](../SLUS/func_800417B0.c) | `_spu_FsetPCR` | Sony library function (LIBSPU). |
| [SLUS 80041808](../SLUS/func_80041808.c) |  |  |
| [SLUS 80041830](../SLUS/func_80041830.c) |  |  |
| [SLUS 80041858](../SLUS/func_80041858.c) | `_spu_Fw1ts` | Sony library function (LIBSPU). |
| [SLUS 800418C0](../SLUS/func_800418C0.c) | `_SpuDataCallback` | Sony library function (LIBSPU). |
| [SLUS 800418F0](../SLUS/func_800418F0.c) | `_spu_gcSPU` | Sony library function (LIBSPU). |
| SLUS TestEvent | `TestEvent` | Sony library function (LIBAPI). |
| SLUS CloseEvent | `CloseEvent` | Sony library function (LIBAPI). |
| SLUS DisableEvent | `DisableEvent` | Sony library function (LIBAPI). |
| [SLUS 80041C20](../SLUS/func_80041C20.c) | `_spu_note2pitch` | Sony library function (LIBSPU). |
| SLUS 80041CF0 | `setjmp` | Sony library function (LIBC2). |
| SLUS HookEntryInt | `HookEntryInt` | Sony library function (LIBAPI). |
| SLUS startIntrDMA_v3 | `startIntrDMA` | Sony library function (LIBETC). |
| SLUS 80041FE4 | `_96_remove` | Sony library function (LIBAPI). |
| SLUS ReturnFromException | `ReturnFromException` | Sony library function (LIBAPI). |
| SLUS ResetEntryInt | `ResetEntryInt` | Sony library function (LIBAPI). |
| SLUS write | `write` | Sony library function (LIBAPI). |
| SLUS SysDeqIntRP | `SysDeqIntRP` | Sony library function (LIBAPI). |
| SLUS SysEnqIntRP | `SysEnqIntRP` | Sony library function (LIBAPI). |
| SLUS _patch_gte_v2 | `_patch_gte` | Sony library function (LIBGTE). |
| [SLUS 8004212C](../SLUS/func_8004212C.c) | `MemCardStart` | Sony library function (LIBMCRD). |
| [SLUS 8004219C](../SLUS/func_8004219C.c) | `MemCardExist` | Sony library function (LIBMCRD). |
| [SLUS 80042204](../SLUS/func_80042204.c) |  |  |
| [SLUS 80042520](../SLUS/func_80042520.c) | `MemCardAccept` | Sony library function (LIBMCRD). |
| [SLUS 80042588](../SLUS/func_80042588.c) |  |  |
| [SLUS 80042830](../SLUS/func_80042830.c) | `MemCardOpen` | Sony library function (LIBMCRD). |
| [SLUS 800429B8](../SLUS/func_800429B8.c) | `MemCardClose` | Sony library function (LIBMCRD). |
| [SLUS 800429FC](../SLUS/func_800429FC.c) | `MemCardReadData` | Sony library function (LIBMCRD). |
| [SLUS 80042AB4](../SLUS/func_80042AB4.c) |  |  |
| [SLUS 80042C64](../SLUS/func_80042C64.c) | `MemCardWriteData` | Sony library function (LIBMCRD). |
| [SLUS 80042D1C](../SLUS/func_80042D1C.c) |  |  |
| [SLUS 80042EC8](../SLUS/func_80042EC8.c) | `MemCardGetDirentry` | Sony library function (LIBMCRD). |
| [SLUS 80043124](../SLUS/func_80043124.c) |  |  |
| [SLUS 80043138](../SLUS/func_80043138.c) | `MemCardSync` | Sony library function (LIBMCRD). |
| [SLUS 80043254](../SLUS/func_80043254.c) | `MemCardCreateFile` | Sony library function (LIBMCRD). |
| [SLUS 80043350](../SLUS/func_80043350.c) | `MemCardFormat` | Sony library function (LIBMCRD). |
| [SLUS 800433C4](../SLUS/func_800433C4.c) |  |  |
| [SLUS 80043418](../SLUS/func_80043418.c) |  |  |
| [SLUS 800434C4](../SLUS/func_800434C4.c) |  |  |
| [SLUS 80043520](../SLUS/func_80043520.c) | `strncpy` | Sony library function (LIBC2). |
| [SLUS 80043590](../SLUS/func_80043590.c) | `MemCardInit` | Sony library function (LIBMCRD): starts the memory card system. |
| [SLUS 800435C0](../SLUS/func_800435C0.c) | `CD_getsector2` | Sony library function (LIBCD). |
| SLUS CD_getsector_v3 | `CD_getsector` | Sony library function (LIBCD). |
| [SLUS 800437B0](../SLUS/func_800437B0.c) | `UserFuncInit` | Sony library function (LIBMCRD). |
| [SLUS 800437C0](../SLUS/func_800437C0.c) | `UserFuncOpen` | Sony library function (LIBMCRD). |
| [SLUS 8004383C](../SLUS/func_8004383C.c) | `UserFuncExecute` | Sony library function (LIBMCRD). |
| [SLUS 800438A8](../SLUS/func_800438A8.c) | `UserFuncComplete` | Sony library function (LIBMCRD). |
| [SLUS 800438C0](../SLUS/func_800438C0.c) |  |  |
| [SLUS 800438D4](../SLUS/func_800438D4.c) |  |  |
| [SLUS 800438E8](../SLUS/func_800438E8.c) |  |  |
| [SLUS 800438FC](../SLUS/func_800438FC.c) |  |  |
| [SLUS 80043910](../SLUS/func_80043910.c) |  |  |
| [SLUS 80043924](../SLUS/func_80043924.c) |  |  |
| [SLUS 80043938](../SLUS/func_80043938.c) |  |  |
| [SLUS 8004394C](../SLUS/func_8004394C.c) |  |  |
| [SLUS 80043960](../SLUS/func_80043960.c) | `_card_start` | Sony library function (LIBMCRD). |
| [SLUS 80043B3C](../SLUS/func_80043B3C.c) | `_clr_card_event` | Sony library function (LIBMCRD). |
| [SLUS 80043C44](../SLUS/func_80043C44.c) |  |  |
| [SLUS 80043D1C](../SLUS/func_80043D1C.c) |  |  |
| [SLUS 80043DF4](../SLUS/func_80043DF4.c) |  |  |
| [SLUS 80043E30](../SLUS/func_80043E30.c) |  |  |
| SLUS 80043E6C | `_card_info` | Sony library function (LIBCARD). |
| [SLUS 80043E7C](../SLUS/func_80043E7C.c) | `_card_clear` | Sony library function (LIBCARD). |
| SLUS 80043EBC | `_card_load` | Sony library function (LIBCARD). |
| SLUS open | `open` | Sony library function (LIBAPI). |
| SLUS close | `close` | Sony library function (LIBAPI). |
| SLUS lseek | `lseek` | Sony library function (LIBAPI). |
| SLUS read | `read` | Sony library function (LIBAPI). |
| SLUS firstfile_v2 | `firstfile` | Sony library function (LIBAPI). |
| SLUS nextfile | `nextfile` | Sony library function (LIBAPI). |
| [SLUS 800441BC](../SLUS/func_800441BC.c) | `_card_format2` | Sony library function (LIBMCRD). |
| [SLUS 8004458C](../SLUS/func_8004458C.c) | `_card_create2` | Sony library function (LIBMCRD). |
| [SLUS 80044C4C](../SLUS/func_80044C4C.c) | `InitCARD` | Sony library function (LIBCARD). |
| [SLUS 80044CDC](../SLUS/func_80044CDC.c) | `StartCARD` | Sony library function (LIBCARD). |
| SLUS _bu_init | `_bu_init` | Sony library function (LIBAPI). |
| SLUS 80044D34 | `_new_card` | Sony library function (LIBCARD). |
| SLUS 80044D44 | `_card_write` | Sony library function (LIBCARD). |
| SLUS 80044D54 | `firstfile2` | Sony library function (LIBAPI). |
| SLUS 80044D64 | `_card_read` | Sony library function (LIBCARD). |
| [SLUS 80044D74](../SLUS/func_80044D74.c) |  |  |
| SLUS 80044D84 | `InitCARD2` | Sony library function (LIBCARD). |
| SLUS 80044D94 | `_patch_card_info` | Sony library function (LIBCARD). |
| SLUS 80044DD8 |  |  |
| SLUS 80044E04 |  |  |
| SLUS 80044E48 |  |  |
| SLUS 80044E70 | `_patch_card` | Sony library function (LIBCARD). |
| SLUS 80044F04 | `_patch_card2` | Sony library function (LIBCARD). |
| SLUS 80044F74 | `_copy_memcard_patch` | Sony library function (LIBCARD). |
| SLUS 80044FB4 | `StartCARD2` | Sony library function (LIBCARD). |
| SLUS StCdInterrupt_v4 | `StCdInterrupt` | Sony library function (LIBCD). |
| SLUS CdRead2_v4 | `CdRead2` | Sony library function (LIBCD). |
| SLUS StSetStream_v3 | `StSetStream` | Sony library function (LIBCD). |
| SLUS BreakDraw_v5 | `BreakDraw` | Sony library function (LIBGPU). |
| SLUS StSetRing_v2 | `StSetRing` | Sony library function (LIBCD). |
| SLUS StGetNext_v3 | `StGetNext` | Sony library function (LIBCD). |
| SLUS StFreeRing_v3 | `StFreeRing` | Sony library function (LIBCD). |
| SLUS SetDrawMove_v3 | `SetDrawMove` | Sony library function (LIBGPU). |
| SLUS 80047678 | `exit` | Sony library function (LIBC). |
| SLUS ratan2_v4 | `ratan2` | Sony library function (LIBGTE). |
| SLUS init_ring_status_v3 | `init_ring_status` | Sony library function (LIBCD). |
| SLUS data_ready_callback_v4 | `data_ready_callback` | Sony library function (LIBCD). |
| SLUS StSetMask_v2 | `StSetMask` | Sony library function (LIBCD). |
| SLUS StClearRing | `StClearRing` | Sony library function (LIBCD). |
