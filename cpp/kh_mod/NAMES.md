# kh.mod: the C listing's functions and their C++ forms

| C name | C++ | address |
|---|---|---|
| `AEEMod_Load` | `AEEMod_Load` | 0x00100000 |
| `engine_memory_set_caching` | `engine_memory_set_caching` | 0x00100028 |
| `rt_div0` | dropped (the compiler's run-time) | 0x00100104 |
| `memset` | dropped (the compiler's run-time) | 0x00100110 |
| `memcpy` | dropped (the compiler's run-time) | 0x00100168 |
| `memcpy_word_aligned` | dropped (the compiler's run-time) | 0x0010021C |
| `rt_sdiv` | dropped (the compiler's run-time) | 0x00100288 |
| `rt_udiv` | dropped (the compiler's run-time) | 0x0010035C |
| `math_acos` | `Math::acos` | 0x0010041C |
| `math_cos` | `Math::cos` | 0x001007F4 |
| `math_sin` | `Math::sin` | 0x001008D0 |
| `math_sqrt` | `Math::sqrt` | 0x001009B8 |
| `set_errno` | dropped (the compiler's run-time) | 0x00100A38 |
| `rt_div0_raise` | dropped (the compiler's run-time) | 0x00100A4C |
| `math_kernel_cos` | `Math::kernelCos` | 0x00100A58 |
| `math_polynomial` | `Math::polynomial` | 0x00100C2C |
| `math_rem_pio2` | `Math::remPio2` | 0x00100D88 |
| `math_kernel_sin` | `Math::kernelSin` | 0x00101268 |
| `float_raise_exception` | dropped (the compiler's run-time) | 0x001013E0 |
| `raise_signal_and_exit` | dropped (the compiler's run-time) | 0x00101440 |
| `raise_signal` | dropped (the compiler's run-time) | 0x00101458 |
| `semihosting_exit` | dropped (the compiler's run-time) | 0x001014BC |
| `default_signal_handler` | dropped (the compiler's run-time) | 0x001014D4 |
| `debug_write_char` | dropped (the compiler's run-time) | 0x00101638 |
| `AEEApplet_AddRef` | `AEEApplet_AddRef` | 0x00101744 |
| `AEEApplet_HandleEvent` | `AEEApplet_HandleEvent` | 0x00101758 |
| `AEEApplet_New` | `AEEApplet_New` | 0x00101760 |
| `AEEApplet_Release` | `AEEApplet_Release` | 0x00101898 |
| `AEEClsCreateInstance` | `AEEClsCreateInstance` | 0x0010191C |
| `AEEMod_AddRef` | `AEEMod_AddRef` | 0x00101984 |
| `AEEMod_CreateInstance` | `AEEMod_CreateInstance` | 0x00101998 |
| `AEEMod_FreeResources` | `AEEMod_FreeResources` | 0x001019C8 |
| `AEEMod_Release` | `AEEMod_Release` | 0x001019CC |
| `AEEStaticMod_New` | `AEEStaticMod_New` | 0x00101A18 |
| `screen_stack_handle_event` | `ScreenStack::handleEvent` | 0x00101AD8 |
| `hud_resume` | `Hud::resume` | 0x001051D4 |
| `ui_element_set_focus` | `MenuItem::setFocus` | 0x00105224 |
| `screen_resume_nothing` | `Screen::resume` | 0x001052DC |
| `hud_show_text` | `Hud::showText` | 0x001052E0 |
| `menu_add_buttons` | `ScreenStack::menuAddButtons` | 0x001053A8 |
| `ui_element_add_child` | `UIElement::addChild` | 0x001054D8 |
| `hud_show_scrolling_text` | `Hud::showScrollingText` | 0x00105538 |
| `screen_add_heading` | `ScreenStack::screenAddHeading` | 0x001055C4 |
| `hud_show_loading` | `Hud::showLoading` | 0x001056D0 |
| `ui_element_set_key_target` | `MenuItem::setKeyTarget` | 0x001056EC |
| `key_picker_restore_original` | `MenuItem::keyPickerRestoreOriginal` | 0x001056F4 |
| `web_request_parse_reply` | `WebRequest::parseReply` | 0x00105734 |
| `hud_destroy` | `Hud::~Hud` | 0x00105C5C |
| `text_box_destroy` | `TextBox::~TextBox` | 0x00105C98 |
| `text_line_destroy` | `TextLine::~TextLine` | 0x00105D48 |
| `menu_item_destroy` | `MenuItem::~MenuItem` | 0x00105D7C |
| `screen_destroy` | `Screen::~Screen` | 0x00105DC8 |
| `ui_element_destroy` | `UIElement::~UIElement` | 0x00105DE4 |
| `web_request_read` | `WebRequest::read` | 0x00105E44 |
| `web_request_download` | `WebRequest::download` | 0x00106130 |
| `web_request_cancel` | `WebRequest::cancel` | 0x00106354 |
| `hud_draw` | `Hud::draw` | 0x00106398 |
| `text_box_draw` | `TextBox::draw` | 0x0010673C |
| `text_line_draw` | `TextLine::draw` | 0x00106A94 |
| `menu_item_draw` | `MenuItem::draw` | 0x00106BD4 |
| `screen_draw` | `Screen::draw` | 0x00106E44 |
| `ui_element_draw_nothing` | `UIElement::draw` | 0x00106FA8 |
| `ui_element_update_nothing` | `UIElement::update` | 0x00106FAC |
| `text_box_draw_scroll_bar` | `TextBox::drawOverChildren` | 0x00106FB0 |
| `menu_item_draw_over_children` | `MenuItem::drawOverChildren` | 0x00107230 |
| `ui_element_draw_over_children_nothing` | `UIElement::drawOverChildren` | 0x001077CC |
| `hud_draw_gauge` | `Hud::drawGauge` | 0x001077D0 |
| `ui_element_draw_box` | `UIElement::drawBox` | 0x00107ADC |
| `ui_element_draw` | `UIElement::render` | 0x00107D24 |
| `web_request_free_buffers` | `WebRequest::freeBuffers` | 0x00107E48 |
| `list_get_entry` | `UIList::getEntry` | 0x00107EA4 |
| `ui_element_find_child` | `UIElement::findChild` | 0x00107EC4 |
| `integer_to_wide` | `ScreenStack::integerToWide` | 0x00107ECC |
| `ui_element_get_border_color` | `UIElement::getBorderColor` | 0x00107F58 |
| `text_box_get_content_height` | `TextBox::getContentHeight` | 0x00107F88 |
| `screen_stack_scale` | `ScreenStack::scale` | 0x00107FD0 |
| `screen_stack_get_text` | `ScreenStack::getText` | 0x00107FEC |
| `ui_element_get_secondary_color` | `UIElement::getSecondaryColor` | 0x00108048 |
| `ui_element_get_primary_color` | `UIElement::getPrimaryColor` | 0x0010807C |
| `screen_stack_top` | `ScreenStack::topScreen` | 0x001080AC |
| `list_find_entry` | `UIList::findEntry` | 0x001080C8 |
| `web_request_post_rank_ex` | `WebRequest::postRankEx` | 0x0010810C |
| `web_request_post_rank` | `WebRequest::postRank` | 0x001082E0 |
| `screen_stack_handle_key` | `ScreenStack::handleKey` | 0x001083D8 |
| `hud_handle_key` | `Hud::handleKey` | 0x00108414 |
| `text_box_handle_key` | `TextBox::handleKey` | 0x001084E4 |
| `ui_element_handle_key` | `MenuItem::handleKey` | 0x00108524 |
| `screen_handle_key_nothing` | `Screen::handleKey` | 0x0010872C |
| `ui_element_handle_key_nothing` | `UIElement::handleKey` | 0x00108734 |
| `screen_handle_key` | `Screen::dispatchKey` | 0x0010873C |
| `ui_element_move_by` | `UIElement::moveBy` | 0x00108840 |
| `screen_stack_on_web_event` | `ScreenStack::onWebEvent` | 0x0010888C |
| `text_box_scroll_down` | `TextBox::scrollDown` | 0x00108E8C |
| `text_box_scroll_up` | `TextBox::scrollUp` | 0x00108ED8 |
| `sound_set_play` | `SoundSet::play` | 0x00108F28 |
| `screen_stack_close_all` | `ScreenStack::closeAll` | 0x00108FA0 |
| `screen_stack_close_top` | `ScreenStack::closeTop` | 0x00108FCC |
| `screen_stack_open` | `ScreenStack::open` | 0x001090B8 |
| `list_set_entry` | `UIList::setEntry` | 0x001090FC |
| `web_request_retry` | `WebRequest::retry` | 0x001091FC |
| `hud_remove_text` | `Hud::removeText` | 0x001092C0 |
| `ui_element_remove_child` | `UIElement::removeChild` | 0x00109308 |
| `hud_hide_loading` | `Hud::hideLoading` | 0x00109368 |
| `list_remove_entry` | `UIList::removeEntry` | 0x00109380 |
| `thunk_app_resume` | dropped (a thunk, calls go to the target) | 0x001093F4 |
| `download_write_file` | `WebRequest::downloadWriteFile` | 0x001093F8 |
| `web_request_notify` | `WebRequest::notify` | 0x00109534 |
| `text_box_set_tail` | `TextBox::setTail` | 0x0010955C |
| `ui_element_load_image` | `MenuItem::loadImage` | 0x00109750 |
| `sound_set_load_file` | `SoundSet::loadFile` | 0x00109780 |
| `key_picker_setup` | `MenuItem::keyPickerSetup` | 0x001098D8 |
| `hud_set_cinematic` | `Hud::setCinematic` | 0x00109940 |
| `screen_set_soft_key` | `Screen::setSoftKey` | 0x00109A10 |
| `text_box_set_text` | `TextBox::setText` | 0x00109B4C |
| `text_box_set_text_id` | `TextBox::setTextId` | 0x00109F00 |
| `text_line_set_text` | `TextLine::setText` | 0x00109F48 |
| `text_line_set_text_id` | `TextLine::setTextId` | 0x00109FF8 |
| `sound_set_set_volume` | `SoundSet::setVolume` | 0x0010A03C |
| `app_restart_timer` | `KHApp::restartTimer` | 0x0010A080 |
| `sound_set_stop` | `SoundSet::stop` | 0x0010A0D0 |
| `game_pause` | `KHApp::gamePause` | 0x0010A124 |
| `download_save_files` | `WebRequest::downloadSaveFiles` | 0x0010A12C |
| `text_box_layout` | `TextBox::layout` | 0x0010A214 |
| `graphics_set_color` | `ScreenStack::graphicsSetColor` | 0x0010A3E8 |
| `display_set_color` | `ScreenStack::displaySetColor` | 0x0010A46C |
| `key_picker_unbind_duplicates` | `ScreenStack::keyPickerUnbindDuplicates` | 0x0010A498 |
| `hitsphere_create` | `Hitsphere::Hitsphere` | 0x0010A528 |
| `game_create` | `Game::Game` | 0x0010A5D8 |
| `hud_create` | `Hud::Hud` | 0x0010AA8C |
| `screen_stack_create` | `ScreenStack::ScreenStack` | 0x0010AC6C |
| `web_request_create` | `WebRequest::WebRequest` | 0x0010AF3C |
| `script_command_create` | `ScriptCommand::ScriptCommand` | 0x0010AFC4 |
| `item_drops_create` | `ItemDrops::ItemDrops` | 0x0010B014 |
| `script_sequence_create` | `ScriptSequence::ScriptSequence` | 0x0010B080 |
| `enemy_create` | `Enemy::Enemy` | 0x0010B230 |
| `text_box_create` | `TextBox::TextBox` | 0x0010B2DC |
| `camera_create` | `Camera::Camera` | 0x0010B3E8 |
| `combat_region_create` | `CombatRegion::CombatRegion` | 0x0010B478 |
| `progress_create` | `Progress::Progress` | 0x0010B4E4 |
| `motion_entity_create` | `MotionEntity::MotionEntity` | 0x0010B5E8 |
| `text_line_create` | `TextLine::TextLine` | 0x0010B650 |
| `character_create` | `Character::Character` | 0x0010B70C |
| `animations_create` | `Animations::Animations` | 0x0010B804 |
| `boss_combat_region_create` | `BossCombatRegion::BossCombatRegion` | 0x0010B870 |
| `level_object_create` | `LevelObject::LevelObject` | 0x0010B8CC |
| `collision_shape_create` | `CollisionShape::CollisionShape` | 0x0010B9B4 |
| `text_style_create` | `TextStyle::TextStyle` | 0x0010BA08 |
| `intro_create` | `Intro::Intro` | 0x0010BB2C |
| `menu_item_create` | `MenuItem::MenuItem` | 0x0010BBA0 |
| `screen_create` | `Screen::Screen` | 0x0010BD7C |
| `text_table_create` | `TextTable::TextTable` | 0x0010BE14 |
| `list_create` | `UIList::UIList` | 0x0010BE6C |
| `sound_set_create` | `SoundSet::SoundSet` | 0x0010BEC4 |
| `ui_element_create` | `UIElement::UIElement` | 0x0010C168 |
| `app_context_create` | `AppContext::AppContext` | 0x0010C218 |
| `helper_free` | dropped (the compiler's run-time) | 0x0010C290 |
| `hitsphere_destroy` | `Hitsphere::~Hitsphere` | 0x0010C2A8 |
| `game_destroy` | `Game::~Game` | 0x0010C2C4 |
| `screen_stack_destroy` | `ScreenStack::~ScreenStack` | 0x0010C3F8 |
| `web_request_destroy` | `WebRequest::~WebRequest` | 0x0010C598 |
| `script_command_destroy` | `ScriptCommand::~ScriptCommand` | 0x0010C620 |
| `item_drops_destroy` | `ItemDrops::~ItemDrops` | 0x0010C66C |
| `script_sequence_destroy` | `ScriptSequence::~ScriptSequence` | 0x0010C6B4 |
| `enemy_destroy` | `Enemy::~Enemy` | 0x0010C720 |
| `camera_destroy` | `Camera::~Camera` | 0x0010C73C |
| `combat_region_destroy` | `CombatRegion::~CombatRegion` | 0x0010C790 |
| `progress_destroy` | `Progress::~Progress` | 0x0010C800 |
| `motion_entity_destroy` | `MotionEntity::~MotionEntity` | 0x0010C8B8 |
| `character_destroy` | `Character::~Character` | 0x0010C92C |
| `animations_destroy` | `Animations::~Animations` | 0x0010C9DC |
| `boss_combat_region_destroy` | `BossCombatRegion::~BossCombatRegion` | 0x0010CA1C |
| `level_object_destroy` | `LevelObject::~LevelObject` | 0x0010CAB0 |
| `collision_shape_destroy` | `CollisionShape::~CollisionShape` | 0x0010CC9C |
| `intro_destroy` | `Intro::~Intro` | 0x0010CD2C |
| `text_table_destroy` | `TextTable::~TextTable` | 0x0010CDA4 |
| `list_destroy` | `UIList::~UIList` | 0x0010CDD8 |
| `sound_set_destroy` | `SoundSet::~SoundSet` | 0x0010CE08 |
| `app_context_destroy` | `AppContext::~AppContext` | 0x0010CEE4 |
| `helper_malloc` | dropped (the compiler's run-time) | 0x0010CF4C |
| `helper_malloc_2` | dropped (the compiler's run-time) | 0x0010CF64 |
| `kh_GetErrnoPtr` | dropped (the compiler's run-time) | 0x0010CF7C |
| `kh_GetFpStatusPtr` | dropped (the compiler's run-time) | 0x0010CFA0 |
| `progress_add_experience` | `Progress::addExperience` | 0x0010CFC4 |
| `progress_add_health` | `Progress::addHealth` | 0x0010D074 |
| `progress_add_magic_points` | `Progress::addMagicPoints` | 0x0010D18C |
| `progress_add_munny` | `Progress::addMunny` | 0x0010D1E0 |
| `combat_region_all_enemies_defeated` | `CombatRegion::allEnemiesDefeated` | 0x0010D2FC |
| `combat_region_all_enemies_waiting` | `CombatRegion::allEnemiesWaiting` | 0x0010D354 |
| `kh_show_error` | `kh_show_error` | 0x0010D3A4 |
| `string_to_float` | `AppContext::stringToFloat` | 0x0010D4DC |
| `enemy_leap_attack` | `Enemy::leapAttack` | 0x0010D56C |
| `enemy_swing_attack` | `Enemy::swingAttack` | 0x0010D7C4 |
| `enemy_near_attack` | `Enemy::nearAttack` | 0x0010D95C |
| `character_attack` | `Character::attack` | 0x0010DB04 |
| `kh_HandleEvent` | `kh_HandleEvent` | 0x0010E060 |
| `progress_score` | `Progress::score` | 0x0010E1F8 |
| `string_to_wide` | `AppContext::stringToWide` | 0x0010E210 |
| `camera_avoid_walls` | `Camera::avoidWalls` | 0x0010E280 |
| `character_block_move` | `Character::blockMove` | 0x0010E448 |
| `thunk_animations_add_from_scene` | dropped (a thunk, calls go to the target) | 0x0010E948 |
| `animations_drop_missing` | `Animations::dropMissing` | 0x0010E94C |
| `animations_release_controllers` | `Animations::releaseControllers` | 0x0010E9BC |
| `screen_clear` | `Screen::clear` | 0x0010EA00 |
| `app_update` | `KHApp::update` | 0x0010EA64 |
| `enemy_end_attack` | `Enemy::endAttack` | 0x0010EB74 |
| `motion_entity_rotate_by_heading` | `MotionEntity::rotateByHeading` | 0x0010ECB8 |
| `float_cos` | `Math::cosf` | 0x0010ED40 |
| `game_start_sequence` | `Game::startSequence` | 0x0010ED54 |
| `app_load_level` | `KHApp::loadLevel` | 0x0010EDEC |
| `script_parse_lines` | `AppContext::scriptParseLines` | 0x0010EEFC |
| `string_remove_prefix` | `AppContext::stringRemovePrefix` | 0x0010EFD4 |
| `enemy_dying_step` | `Enemy::dyingStep` | 0x0010F058 |
| `item_drops_get_chances` | `ItemDrops::getChances` | 0x0010F244 |
| `combat_region_take_one` | `CombatRegion::takeOne` | 0x0010F2CC |
| `enemy_take_hit` | `Enemy::takeHit` | 0x0010F2E8 |
| `character_die` | `Character::die` | 0x0010F1FC |
| `hitsphere_take_hit` | `Hitsphere::takeHit` | 0x0010F4D0 |
| `progress_reset` | `Progress::reset` | 0x0010F880 |
| `progress_set_default_controls` | `Progress::setDefaultControls` | 0x0010F8E8 |
| `progress_new_game` | `Progress::newGame` | 0x0010F9A4 |
| `enemy_wait` | `Enemy::wait` | 0x0010FA50 |
| `files_remove_by_prefix` | `AppContext::filesRemoveByPrefix` | 0x0010FAA8 |
| `item_drops_spawn_around` | `ItemDrops::spawnAround` | 0x0010FB90 |
| `item_drops_spawn` | `ItemDrops::spawn` | 0x0010FBF4 |
| `planar_distance_squared` | `Hitsphere::planarDistanceSquared` | 0x0010FFDC |
| `planar_distance_squared_2` | `Enemy::planarDistanceSquared2` | 0x00110030 |
| `string_split` | `AppContext::stringSplit` | 0x00110084 |
| `character_fit_move` | `Character::fitMove` | 0x00110190 |
| `character_drop` | `Character::dropItem` | 0x00110564 |
| `script_run_if_block` | `AppContext::scriptRunIfBlock` | 0x001106A0 |
| `level_object_run_script` | `LevelObject::runScript` | 0x00110860 |
| `script_run` | `AppContext::scriptRun` | 0x001108AC |
| `script_command_run` | `ScriptCommand::run` | 0x00110924 |
| `kh_OnAppStop` | `kh_OnAppStop` | 0x001127E0 |
| `game_fade` | `Game::fade` | 0x0011295C |
| `progress_file_exists` | `Progress::fileExists` | 0x00112A98 |
| `intro_find_animations` | `Intro::findAnimations` | 0x00112B4C |
| `item_drops_find_free_slot` | `ItemDrops::findFreeSlot` | 0x00112C18 |
| `item_drops_find_balls` | `ItemDrops::findBalls` | 0x00112C44 |
| `boss_combat_region_find_hitsphere` | `BossCombatRegion::findHitsphere` | 0x00112C9C |
| `game_collect_collision_shapes` | `Game::collectCollisionShapes` | 0x00112CDC |
| `game_find_free_object_slot` | `Game::findFreeObjectSlot` | 0x00112CFC |
| `animations_find_free_slot` | `Animations::findFreeSlot` | 0x00112D28 |
| `progress_find_free_status` | `Progress::findFreeStatus` | 0x00112D54 |
| `game_find_object` | `Game::findObject` | 0x00112DBC |
| `script_command_find_object` | `ScriptCommand::findObject` | 0x00112E20 |
| `enemy_fit_walk` | `Enemy::fitWalk` | 0x00112E84 |
| `boss_combat_region_throw` | `BossCombatRegion::throwHitsphere` | 0x00113030 |
| `motion_entity_move_to` | `MotionEntity::beginMoveTo` | 0x0011316C |
| `app_context_bind_screen` | `AppContext::bindScreen` | 0x001132A8 |
| `animations_animate` | `Animations::animate` | 0x00113340 |
| `direction_to` | `AppContext::directionTo` | 0x00113374 |
| `game_extend_bounds` | `Game::extendBounds` | 0x00113474 |
| `hitsphere_get_player_point` | `Hitsphere::getPlayerPoint` | 0x00113490 |
| `enemy_get_player_point` | `Enemy::getPlayerPoint` | 0x00113524 |
| `animations_get_duration` | `Animations::getDuration` | 0x001135B8 |
| `camera_find_target` | `Camera::findTarget` | 0x001135DC |
| `string_hash` | `AppContext::stringHash` | 0x00113654 |
| `enemy_get_health` | `Enemy::getHealth` | 0x001136C0 |
| `level_object_get_surface` | `LevelObject::getSurface` | 0x001136C8 |
| `level_object_get_height` | `LevelObject::getHeight` | 0x00113784 |
| `animations_find` | `Animations::find` | 0x001137A4 |
| `vector_length` | `AppContext::vectorLength` | 0x001137D4 |
| `vector_length3` | `AppContext::vectorLength3` | 0x00113820 |
| `character_move_by_keys` | `Character::moveByKeys` | 0x0011386C |
| `level_object_get_position` | `LevelObject::getPosition` | 0x00113CC4 |
| `animations_get_priority` | `Animations::getPriority` | 0x00113CD4 |
| `random_floats` | `AppContext::randomFloats` | 0x00113CFC |
| `collision_shape_turn_direction` | `CollisionShape::turnDirection` | 0x00113DA4 |
| `progress_find_record` | `Progress::findRecord` | 0x00114120 |
| `progress_get_status` | `Progress::getStatus` | 0x00114198 |
| `animations_get_state` | `Animations::getState` | 0x001141F4 |
| `text_table_get_text` | `TextTable::getText` | 0x0011421C |
| `game_get_surface_height` | `Game::getSurfaceHeight` | 0x00114240 |
| `vector_normalize` | `AppContext::vectorNormalize` | 0x0011442C |
| `user_parameter_get_text` | `AppContext::userParameterGetText` | 0x0011448C |
| `user_parameter_get_text_2` | `AppContext::userParameterGetText2` | 0x00114520 |
| `user_parameter_get_float` | `AppContext::userParameterGetFloat` | 0x001145B4 |
| `user_parameter_get_int` | `AppContext::userParameterGetInt` | 0x00114610 |
| `boss_combat_region_pick_marker` | `BossCombatRegion::pickMarker` | 0x00114638 |
| `progress_find_variable` | `Progress::findVariable` | 0x001146F0 |
| `level_object_is_visible` | `LevelObject::isVisible` | 0x00114750 |
| `text_table_get_wide_text` | `TextTable::getWideText` | 0x00114774 |
| `node_get_world_position` | `AppContext::nodeGetWorldPosition` | 0x001147EC |
| `motion_entity_get_pitch` | `MotionEntity::getPitch` | 0x00114898 |
| `motion_entity_get_heading` | `MotionEntity::getHeading` | 0x001148A0 |
| `animations_rewind` | `Animations::rewind` | 0x001148A8 |
| `animations_finish` | `Animations::finish` | 0x001148C8 |
| `combat_region_take_attack_token` | `CombatRegion::takeAttackToken` | 0x00114910 |
| `character_stop_animations` | `Character::stopAnimations` | 0x0011492C |
| `character_take_hit` | `Character::takeHit` | 0x0011498C |
| `enemy_hit_player_if_near` | `Enemy::hitPlayerIfNear` | 0x00114A1C |
| `combat_region_hit_enemies` | `CombatRegion::hitEnemies` | 0x00114A94 |
| `boss_combat_region_hit_target` | `BossCombatRegion::hitTarget` | 0x00114B48 |
| `hitsphere_reset` | `Hitsphere::reset` | 0x00114C00 |
| `game_setup` | `Game::setup` | 0x001150D0 |
| `script_command_parse` | `ScriptCommand::parse` | 0x00115118 |
| `enemy_setup_type` | `Enemy::reset` | 0x001174AC |
| `camera_setup` | `Camera::setup` | 0x00117D30 |
| `combat_region_setup` | `CombatRegion::setup` | 0x00117DD8 |
| `motion_entity_setup` | `MotionEntity::setup` | 0x001180C4 |
| `character_setup` | `Character::setup` | 0x00118318 |
| `animations_set_scene` | `Animations::setScene` | 0x00118640 |
| `boss_combat_region_setup` | `BossCombatRegion::setup` | 0x0011868C |
| `level_object_setup` | `LevelObject::setup` | 0x00118910 |
| `collision_shape_setup` | `CollisionShape::setup` | 0x00118ED8 |
| `intro_start` | `Intro::start` | 0x001195F8 |
| `kh_OnAppStart` | `kh_OnAppStart` | 0x00119678 |
| `game_setup_objects` | `Game::setupObjects` | 0x00119A28 |
| `screen_stack_all_keys_bound` | `ScreenStack::allKeysBound` | 0x00119ABC |
| `enemy_is_waiting` | `Enemy::isWaiting` | 0x00119AF4 |
| `node_has_tag` | `AppContext::nodeHasTag` | 0x00119B0C |
| `level_object_allows` | `LevelObject::allows` | 0x00119C10 |
| `game_find_blocking_shape` | `Game::findBlockingShape` | 0x00119C60 |
| `level_object_find_blocking_shape` | `LevelObject::findBlockingShape` | 0x00119CE0 |
| `collision_shape_allows` | `CollisionShape::allows` | 0x00119D58 |
| `combat_region_update_turns` | `CombatRegion::updateTurns` | 0x0011A2F4 |
| `game_on_key` | `Game::onKey` | 0x0011A3EC |
| `camera_on_key` | `Camera::onKey` | 0x0011A4A0 |
| `character_on_key` | `Character::onKey` | 0x0011A4D8 |
| `intro_on_key` | `Intro::onKey` | 0x0011A7DC |
| `kh_OnKey` | `kh_OnKey` | 0x0011A804 |
| `kh_OnKeyRelease` | `kh_OnKeyRelease` | 0x0011AA6C |
| `character_on_key_release` | `Character::onKeyRelease` | 0x0011AAD0 |
| `character_freeze_held_keys` | `Character::freezeHeldKeys` | 0x0011AB60 |
| `enemy_lunge` | `Enemy::lunge` | 0x0011ABC4 |
| `character_lift` | `Character::lift` | 0x0011ADD0 |
| `app_context_add_object` | `AppContext::addObject` | 0x0011AE04 |
| `level_object_load_clipart` | `LevelObject::loadClipart` | 0x0011B044 |
| `progress_read_file` | `Progress::readFile` | 0x0011B0CC |
| `progress_load` | `Progress::load` | 0x0011B178 |
| `m3g_load_last_object` | `AppContext::m3gLoadLastObject` | 0x0011B518 |
| `records_load` | `Progress::recordsLoad` | 0x0011B5F0 |
| `settings_load` | `Progress::settingsLoad` | 0x0011B6F0 |
| `intro_load_scene` | `Intro::loadScene` | 0x0011B890 |
| `m3g_load_world` | `AppContext::m3gLoadWorld` | 0x0011BA0C |
| `sound_entry_on_notify` | `SoundEntry::onNotify` | 0x0011BB00 |
| `sound_set_loop` | `SoundSet::loop` | 0x0011BB58 |
| `character_update_animations` | `Character::updateAnimations` | 0x0011BB9C |
| `enemy_roam` | `Enemy::roam` | 0x0011C330 |
| `boss_combat_region_place_hitsphere` | `BossCombatRegion::placeHitsphere` | 0x0011C708 |
| `enemy_close_in` | `Enemy::closeIn` | 0x0011C860 |
| `motion_entity_move_by` | `MotionEntity::moveBy` | 0x0011CA70 |
| `motion_entity_translate_by` | `MotionEntity::translateBy` | 0x0011CA8C |
| `wrap_angle` | `AppContext::wrapAngle` | 0x0011CB34 |
| `hitsphere_play_animation` | `Hitsphere::playAnimation` | 0x0011CBC4 |
| `enemy_play_animation` | `Enemy::playAnimation` | 0x0011CC14 |
| `character_play_animation` | `Character::playAnimation` | 0x0011CC64 |
| `hitsphere_react` | `Hitsphere::react` | 0x0011CEAC |
| `app_context_play_music` | `AppContext::playMusic` | 0x0011CFDC |
| `app_context_run_object_script` | `AppContext::runObjectScript` | 0x0011D040 |
| `animations_play` | `Animations::play` | 0x0011D104 |
| `collision_shape_poly_contains` | `CollisionShape::polyContains` | 0x0011D168 |
| `enemy_hopper_turn` | `Enemy::hopperTurn` | 0x0011D28C |
| `enemy_turn` | `Enemy::turn` | 0x0011D3EC |
| `enemy_hop_away` | `Enemy::hopAway` | 0x0011D6CC |
| `enemy_between_turns` | `Enemy::betweenTurns` | 0x0011DAAC |
| `save_read_byte` | `Progress::saveReadByte` | 0x0011DC9C |
| `save_read_float` | `Progress::saveReadFloat` | 0x0011DCE8 |
| `save_read_int` | `Progress::saveReadInt` | 0x0011DD34 |
| `save_read_string` | `Progress::saveReadString` | 0x0011DD80 |
| `character_get_root_offset` | `Character::getRootOffset` | 0x0011DE04 |
| `combat_region_release_attack_token` | `CombatRegion::releaseAttackToken` | 0x0011DE64 |
| `enemy_reset_states` | `Enemy::resetStates` | 0x0011DE70 |
| `enemy_spawn` | `Enemy::spawn` | 0x0011DEDC |
| `game_clear` | `Game::clear` | 0x0011DF14 |
| `progress_clear_states` | `Progress::clearStates` | 0x0011E010 |
| `motion_entity_reset` | `MotionEntity::reset` | 0x0011E07C |
| `character_reset` | `Character::reset` | 0x0011E0B4 |
| `animations_reset` | `Animations::reset` | 0x0011E0FC |
| `app_resume` | `KHApp::resume` | 0x0011E154 |
| `enemy_lunge_attack` | `Enemy::lungeAttack` | 0x0011E250 |
| `enemy_attack` | `Enemy::attack` | 0x0011E300 |
| `motion_entity_pitch_by` | `MotionEntity::pitchBy` | 0x0011E36C |
| `motion_entity_turn` | `MotionEntity::turn` | 0x0011E3C0 |
| `motion_entity_start_turn` | `MotionEntity::startTurn` | 0x0011E530 |
| `progress_write_file` | `Progress::writeFile` | 0x0011E574 |
| `progress_save` | `Progress::save` | 0x0011E6B8 |
| `records_save` | `Progress::recordsSave` | 0x0011EA18 |
| `settings_save` | `Progress::settingsSave` | 0x0011EAD4 |
| `enemy_attack_step` | `Enemy::attackStep` | 0x0011EC28 |
| `text_expand_key_names` | `AppContext::textExpandKeyNames` | 0x0011ED3C |
| `enemy_enter_mode_3` | `Enemy::enterMode3` | 0x0011F260 |
| `enemy_enter_mode_2` | `Enemy::enterMode2` | 0x0011F26C |
| `combat_region_enemies_enter_mode_2` | `CombatRegion::enemiesEnterMode2` | 0x0011F280 |
| `item_drops_show_kind` | `ItemDrops::showKind` | 0x0011F2BC |
| `camera_set_focus` | `Camera::setFocus` | 0x0011F394 |
| `camera_set_perspective` | `AppContext::cameraSetPerspective` | 0x0011F540 |
| `enemy_enter_mode_1` | `Enemy::enterMode1` | 0x0011F624 |
| `combat_region_enemies_enter_mode_1` | `CombatRegion::enemiesEnterMode1` | 0x0011F630 |
| `character_set_control_direction` | `Character::setControlDirection` | 0x0011F66C |
| `camera_move_focus` | `Camera::moveFocus` | 0x0011F680 |
| `enemy_swap_model` | `Enemy::swapModel` | 0x0011F7D4 |
| `game_activate_camera` | `Game::activateCamera` | 0x0011F8AC |
| `character_set_state` | `Character::setState` | 0x0011F8E0 |
| `level_object_set_picking` | `LevelObject::setPicking` | 0x0011FC80 |
| `animations_set_position` | `Animations::setPosition` | 0x0011FCC4 |
| `thunk_level_object_set_position` | dropped (a thunk, calls go to the target) | 0x0011FD8C |
| `level_object_set_position` | `LevelObject::setPosition` | 0x0011FD90 |
| `animations_set_priority` | `Animations::setPriority` | 0x0011FDBC |
| `progress_set_record` | `Progress::setRecord` | 0x0011FDDC |
| `animations_set_speed` | `Animations::setSpeed` | 0x0011FED8 |
| `progress_set_status` | `Progress::setStatus` | 0x0011FEF4 |
| `game_set_static_camera` | `Game::setStaticCamera` | 0x0011FFC0 |
| `enemy_set_target` | `Enemy::setTarget` | 0x00120024 |
| `progress_set_user_id` | `Progress::setUserId` | 0x001200AC |
| `progress_set_variable` | `Progress::setVariable` | 0x00120120 |
| `level_object_set_visible` | `LevelObject::setVisible` | 0x001201CC |
| `motion_entity_set_pitch` | `MotionEntity::setPitch` | 0x00120244 |
| `motion_entity_set_heading` | `MotionEntity::setHeading` | 0x00120290 |
| `camera_set_yaw` | `Camera::setYaw` | 0x001202CC |
| `float_sin` | `Math::sinf` | 0x001202F4 |
| `float_sqrt` | `Math::sqrtf` | 0x00120308 |
| `app_context_set_music` | `AppContext::setMusic` | 0x0012031C |
| `app_context_stop_music` | `AppContext::stopMusic` | 0x00120450 |
| `animations_stop` | `Animations::stop` | 0x001204B0 |
| `string_replace` | `AppContext::stringReplace` | 0x001204F0 |
| `app_pause` | `KHApp::pause` | 0x0012056C |
| `enemy_hurt_step` | `Enemy::hurtStep` | 0x0012059C |
| `game_destroy_children` | `Game::destroyChildren` | 0x0012070C |
| `animations_add_from_scene` | `Animations::addFromScene` | 0x0012088C |
| `game_extend_bounds_by_children` | `Game::extendBoundsByChildren` | 0x00120BE8 |
| `game_add_collision_shapes` | `Game::addCollisionShapes` | 0x00120F8C |
| `game_create_objects` | `Game::createObjects` | 0x00121134 |
| `level_object_update_trigger` | `LevelObject::updateTrigger` | 0x001213FC |
| `app_context_remove_object` | `AppContext::removeObject` | 0x00121584 |
| `level_object_unload_clipart` | `LevelObject::unloadClipart` | 0x0012164C |
| `progress_add_play_time` | `Progress::addPlayTime` | 0x001216C4 |
| `game_update_carried_player` | `Game::updateCarriedPlayer` | 0x0012171C |
| `camera_pitch_over_ground` | `Camera::pitchOverGround` | 0x00121780 |
| `collision_shape_update_bounds` | `CollisionShape::updateBounds` | 0x00121AB0 |
| `camera_recenter_yaw` | `Camera::recenterYaw` | 0x00121B98 |
| `hitsphere_update` | `Hitsphere::update` | 0x00121C6C |
| `game_update_objects` | `Game::updateObjects` | 0x00122450 |
| `item_drops_update` | `ItemDrops::update` | 0x001226E8 |
| `script_sequence_update` | `ScriptSequence::update` | 0x0012289C |
| `enemy_update` | `Enemy::update` | 0x00122954 |
| `camera_update` | `Camera::update` | 0x00122B90 |
| `combat_region_update` | `CombatRegion::update` | 0x00122F98 |
| `motion_entity_update` | `MotionEntity::update` | 0x0012312C |
| `character_update` | `Character::update` | 0x00123588 |
| `animations_update` | `Animations::update` | 0x00123C24 |
| `boss_combat_region_update` | `BossCombatRegion::update` | 0x00123D7C |
| `level_object_update` | `LevelObject::update` | 0x0012407C |
| `intro_update` | `Intro::update` | 0x001241A8 |
| `app_tick` | `KHApp::tick` | 0x001242B4 |
| `save_write_byte` | `Progress::saveWriteByte` | 0x00124674 |
| `save_write_float` | `Progress::saveWriteFloat` | 0x001246B4 |
| `save_write_int` | `Progress::saveWriteInt` | 0x001246F4 |
| `save_write_string` | `Progress::saveWriteString` | 0x00124734 |
| `double_to_float` | dropped (the compiler's run-time) | 0x0012479C |
| `double_add` | dropped (the compiler's run-time) | 0x00124954 |
| `double_reverse_subtract` | dropped (the compiler's run-time) | 0x00124B40 |
| `double_subtract` | dropped (the compiler's run-time) | 0x00124B84 |
| `double_reverse_divide` | dropped (the compiler's run-time) | 0x00124F24 |
| `double_divide` | dropped (the compiler's run-time) | 0x00124F44 |
| `double_divide_mantissas` | dropped (the compiler's run-time) | 0x001251EC |
| `double_compare_equal` | dropped (the compiler's run-time) | 0x001254D4 |
| `double_to_int` | dropped (the compiler's run-time) | 0x00125554 |
| `int_to_double` | dropped (the compiler's run-time) | 0x00125604 |
| `double_compare_greater` | dropped (the compiler's run-time) | 0x00125634 |
| `double_compare_less` | dropped (the compiler's run-time) | 0x001256B4 |
| `double_multiply` | dropped (the compiler's run-time) | 0x00125734 |
| `double_remainder` | dropped (the compiler's run-time) | 0x001259E8 |
| `double_sqrt` | dropped (the compiler's run-time) | 0x00125CD0 |
| `float_to_double` | dropped (the compiler's run-time) | 0x00126248 |
| `float_add` | dropped (the compiler's run-time) | 0x001262B0 |
| `float_reverse_subtract` | dropped (the compiler's run-time) | 0x001263F8 |
| `float_subtract` | dropped (the compiler's run-time) | 0x0012642C |
| `float_reverse_divide` | dropped (the compiler's run-time) | 0x00126608 |
| `float_divide` | dropped (the compiler's run-time) | 0x00126618 |
| `float_compare_equal` | dropped (the compiler's run-time) | 0x001267F0 |
| `float_to_int` | dropped (the compiler's run-time) | 0x00126858 |
| `int_to_float` | dropped (the compiler's run-time) | 0x001268C8 |
| `float_compare_greater` | dropped (the compiler's run-time) | 0x001268FC |
| `float_compare_less` | dropped (the compiler's run-time) | 0x00126964 |
| `float_multiply` | dropped (the compiler's run-time) | 0x001269CC |
