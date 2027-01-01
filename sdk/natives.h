// src/natives.h — Verified GTA VI (1.0.2.1 / VODKA) native IDs, typed wrappers,
// hashing helpers (JOAAT + MurmurHash3_x64_128), and strict adult-only safety checks.
#pragma once

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

#include "main.h"
#include "nativecaller.h"

namespace ostim {

using Cam = int;

namespace nid {

// ---- Core & Entity ----
constexpr uint64_t PLAYER_PED_ID                         = 0x6471F11FF69D8A77ull;
constexpr uint64_t DOES_ENTITY_EXIST                     = 0xD1F0E9882BD42914ull;
constexpr uint64_t IS_ENTITY_A_PED                       = 0xD225B15A307E896Eull;
constexpr uint64_t IS_PED_A_PLAYER                       = 0x73934974EDACB3CBull;
constexpr uint64_t IS_PED_HUMAN                          = 0x566D8862467FF9E2ull;
constexpr uint64_t IS_PED_MALE                           = 0x8B7745B99260A055ull;
constexpr uint64_t IS_PED_DEAD_OR_DYING                  = 0x7736AFC7CCE82124ull;
constexpr uint64_t GET_PED_NEARBY_PEDS                   = 0x8173B594DC070A03ull;
constexpr uint64_t GET_ENTITY_MODEL                      = 0x6DEF2C9A2589560Cull;
constexpr uint64_t SET_ENTITY_VISIBLE                    = 0x37B27ED0E86B4B03ull;
constexpr uint64_t IS_ENTITY_VISIBLE                     = 0x805BFB3500369134ull;
constexpr uint64_t IS_MODEL_A_PED                        = 0x292E82253C0F6216ull;
constexpr uint64_t REQUEST_MODEL                         = 0x9DB903CF05D701C5ull;
constexpr uint64_t HAS_MODEL_LOADED                      = 0x622A2E49ED7C4747ull;
constexpr uint64_t SET_MODEL_AS_NO_LONGER_NEEDED         = 0xD742B065B5269106ull;
constexpr uint64_t DELETE_PED                            = 0x066C9A3A33F10EBFull;
constexpr uint64_t SET_PED_AS_NO_LONGER_NEEDED           = 0xC9AB631CDA6A22BDull;
constexpr uint64_t SET_ENTITY_AS_MISSION_ENTITY          = 0xF7D1A79123E63D77ull;
constexpr uint64_t IS_ENTITY_A_MISSION_ENTITY            = 0xB24B442EEC7E6F09ull;
constexpr uint64_t SET_ENTITY_AS_NO_LONGER_NEEDED        = 0xE9D4698BB68E2D07ull;

// ---- Companion Groups, Following & Vehicles (verified GTA VI 1.0.2.1) ----
constexpr uint64_t GET_PED_GROUP_INDEX                   = 0x4B18598A0E9D1ECCull;
constexpr uint64_t CREATE_GROUP                          = 0xF011E5C26FC8F141ull;
constexpr uint64_t DOES_GROUP_EXIST                      = 0x060BF4418394F3DDull;
constexpr uint64_t REMOVE_GROUP                          = 0x89508FAC714D096Full;
constexpr uint64_t SET_PED_AS_GROUP_LEADER               = 0xAB9A0431D587E69Full;
constexpr uint64_t SET_PED_AS_GROUP_MEMBER               = 0x9A24CE4A60CB7F01ull;
constexpr uint64_t IS_PED_GROUP_MEMBER                   = 0xCB98EE6E644FE1C7ull;
constexpr uint64_t IS_PED_IN_GROUP                       = 0x2B53008BA76E353Aull;
constexpr uint64_t REMOVE_PED_FROM_GROUP                 = 0x04EB943D128BFF80ull;
constexpr uint64_t SET_GROUP_FORMATION                   = 0x508173E131D0A03Cull;
constexpr uint64_t SET_GROUP_FORMATION_SPACING           = 0xB3D736E9E262BAFFull;
constexpr uint64_t SET_GROUP_SEPARATION_RANGE            = 0x73011B1BBEFD387Aull;
constexpr uint64_t SET_PED_CAN_TELEPORT_TO_GROUP_LEADER  = 0x4C0DB9B8D1D0BDBFull;
constexpr uint64_t SET_PED_CONFIG_FLAG                   = 0x40BE3B9CE6EC01B3ull;
constexpr uint64_t SET_PED_FLEE_ATTRIBUTES               = 0x837128368F5D2EECull;
constexpr uint64_t SET_PED_COMBAT_ATTRIBUTES             = 0xF86A1FE660886B8Cull;
constexpr uint64_t IS_PED_IN_ANY_VEHICLE                 = 0xE2DA35F466854298ull;
constexpr uint64_t GET_VEHICLE_PED_IS_USING              = 0xE5D157829F6B52FEull;
constexpr uint64_t IS_PED_SITTING_IN_ANY_VEHICLE         = 0x124601077D955A79ull;
constexpr uint64_t IS_PED_GETTING_INTO_A_VEHICLE         = 0xA8DDB87144F9D4D4ull;
constexpr uint64_t SET_PED_INTO_VEHICLE                  = 0x61E3F9C208A4F29Dull;
constexpr uint64_t IS_VEHICLE_SEAT_FREE                  = 0x355B131B1FAD3E4Eull;
constexpr uint64_t GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS  = 0xEA19D1F9563AA0E3ull;
constexpr uint64_t TASK_FOLLOW_TO_OFFSET_OF_ENTITY       = 0xCA847381CFB51BD1ull;
constexpr uint64_t TASK_ENTER_VEHICLE                    = 0xB92F63573DF1AF55ull;
constexpr uint64_t TASK_LEAVE_VEHICLE                    = 0x5B6F41FD2C24319Eull;
constexpr uint64_t TASK_TURN_PED_TO_FACE_ENTITY          = 0xEEACAC53A52DC2BFull;
constexpr uint64_t TASK_GO_TO_ENTITY                     = 0x14F2E77D95F8EDBAull;

// ---- Positioning & Locking ----
constexpr uint64_t GET_ENTITY_COORDS                     = 0x6C660BB25792A0F9ull;
constexpr uint64_t SET_ENTITY_COORDS                     = 0xF9F5FD94F97BC258ull;
constexpr uint64_t GET_ENTITY_HEADING                    = 0x91D0AAF83DCF226Aull;
constexpr uint64_t SET_ENTITY_HEADING                    = 0xBA3B9AE430D463F9ull;
constexpr uint64_t GET_ENTITY_ROTATION                   = 0x3CD34B701F635079ull;
constexpr uint64_t SET_ENTITY_ROTATION                   = 0x0121BBE16337CEB2ull;
constexpr uint64_t FREEZE_ENTITY_POSITION                = 0x294E68AB82610485ull;
constexpr uint64_t SET_ENTITY_COLLISION                  = 0xF6BAC47309907DF6ull;
constexpr uint64_t SET_ENTITY_INVINCIBLE                 = 0x3BD903475A3C78C9ull;
constexpr uint64_t SET_ENTITY_VELOCITY                   = 0x91692E90E3664484ull;
constexpr uint64_t SET_PED_CAN_RAGDOLL                   = 0xA95AB1D54ED7C88Full;
constexpr uint64_t SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT = 0x16F545DA2066C11Aull;
constexpr uint64_t SET_BLOCKING_OF_NON_TEMPORARY_EVENTS  = 0x9268240B607556B2ull;
constexpr uint64_t SET_PED_KEEP_TASK                     = 0xF043FD1068E2C789ull;
constexpr uint64_t CLEAR_PED_TASKS                       = 0xE9500D321E10C3EDull;
constexpr uint64_t CLEAR_PED_TASKS_IMMEDIATELY           = 0x834CDF67555CB075ull;
constexpr uint64_t TASK_STAND_STILL                      = 0x126CE6A66E641EC1ull;
constexpr uint64_t SET_PED_DESIRED_HEADING               = 0xD557018F55A58131ull;
constexpr uint64_t FORCE_ALL_HEADING_VALUES_TO_ALIGN     = 0x4E2FDF60E29312C1ull;
constexpr uint64_t SET_PED_CAN_USE_AUTO_CONVERSATION_LOOKAT = 0xF9BCB98713B97913ull;
constexpr uint64_t TASK_CLEAR_LOOK_AT                    = 0x4E646976F07FB0E2ull;

// ---- Camera & Focus ----
constexpr uint64_t CREATE_CAMERA                         = 0x15B993B9A8320786ull;
constexpr uint64_t SET_CAM_ACTIVE                        = 0x9EC7FF3778D6A435ull;
constexpr uint64_t SET_CAM_COORD                         = 0x611B6219061182BEull;
constexpr uint64_t SET_CAM_ROT                           = 0xF52878E69C20597Eull;
constexpr uint64_t SET_CAM_FOV                           = 0x77262BD6D89991A6ull;
constexpr uint64_t SET_CAM_NEAR_CLIP                     = 0x8D59EC9B56DBFD7Dull;
constexpr uint64_t RENDER_SCRIPT_CAMS                    = 0x1B6BD1B0CCD7EE98ull;
constexpr uint64_t DESTROY_CAM                           = 0x2802AEBAB1981F49ull;
constexpr uint64_t DOES_CAM_EXIST                        = 0x89B028FBEAC52BA8ull;
constexpr uint64_t IS_CAM_RENDERING                      = 0x3AC92C60BBEA0759ull;
constexpr uint64_t GET_GAMEPLAY_CAM_COORD                = 0xF467A691A6ACDFDFull;
constexpr uint64_t GET_GAMEPLAY_CAM_ROT                  = 0xA7D6A859FDAD2D4Aull;
constexpr uint64_t GET_GAMEPLAY_CAM_FOV                  = 0x311391AF095691A5ull;
constexpr uint64_t GET_FINAL_RENDERED_CAM_COORD          = 0x13D4BE90ACAD1FDAull;
constexpr uint64_t GET_FINAL_RENDERED_CAM_ROT            = 0x7A22D9359FD97A42ull;
constexpr uint64_t GET_FINAL_RENDERED_CAM_FOV            = 0xE1AF7095FB508868ull;
constexpr uint64_t GET_FINAL_RENDERED_CAM_NEAR_CLIP      = 0x5C1AA3DF0CD60C71ull;
constexpr uint64_t GET_FINAL_RENDERED_CAM_FAR_CLIP       = 0x8F2AF5909D142522ull;
constexpr uint64_t GET_SCREEN_ASPECT_RATIO               = 0xF9F0FE6C20641BA6ull;
constexpr uint64_t SET_FOCUS_POS_AND_VEL                 = 0x99BABF1DDA091077ull;
constexpr uint64_t CLEAR_FOCUS                           = 0x1B6C104179335083ull;
constexpr uint64_t IS_CINEMATIC_CAM_RENDERING            = 0xCE552407408387F8ull;
constexpr uint64_t IS_CINEMATIC_IDLE_CAM_RENDERING       = 0x7A1B32DF74B52D9Aull;
constexpr uint64_t _TRIGGER_CINEMATIC_CAM_EXIT           = 0x2C3F3E766539A5C9ull;
constexpr uint64_t _CAM_SET_SCRIPTED_SCENE_MODE          = 0xB1C4929E3F0CECF8ull;
constexpr uint64_t SET_CAM_MOTION_BLUR_STRENGTH          = 0x9BE7E061BA0276ECull;
constexpr uint64_t _SET_CAM_FOCUS_DISTANCE               = 0xE48A98CDEE0CD449ull;
constexpr uint64_t _SET_CAM_DOF_PARAMS                   = 0x0B0E404D1B486BA1ull;  // CAMERA::_SET_CUSTOM_CAM_DOF_PARAMS (allocates/sets cam +0x280)
constexpr uint64_t _CLEAR_CAM_DOF_PARAMS                 = 0x2CF00221E03938D8ull;  // CAMERA::_CLEAR_CAM_DOF_PARAMS (deletes & nulls cam +0x280)

// ---- Studio Lighting, Clock & Interior Detection (verified vi-natives) ----
constexpr uint64_t DRAW_LIGHT_WITH_RANGE                 = 0xF206D80B2D261FB3ull;
constexpr uint64_t GET_CLOCK_HOURS                       = 0x3D4E6E6637D30DF7ull;
constexpr uint64_t GET_CLOCK_MINUTES                     = 0x47DC2440B1E9DDCEull;
constexpr uint64_t GET_INTERIOR_FROM_ENTITY              = 0xA89B909E4BE89767ull;
constexpr uint64_t GET_INTERIOR_AT_COORDS                = 0xA3B96F8F322C9361ull;
constexpr uint64_t IS_COLLISION_MARKED_OUTSIDE           = 0xAE81DA4D0D6EC694ull;

// ---- Screen Fade, Raycast, Ground, MetaPed & Facial Mood ----
constexpr uint64_t _INITIATE_SCREEN_FADE_OUT             = 0xF9D89F596FC8A650ull;
constexpr uint64_t _REVOKE_SCREEN_FADE_OUT               = 0x4CEEDCC24AA10604ull;
constexpr uint64_t IS_SCREEN_FADED_OUT                   = 0x20D007B80AB8D37Full;
constexpr uint64_t IS_SCREEN_FADING_IN                   = 0x005D10DBF313339Cull;
constexpr uint64_t IS_SCREEN_FADING_OUT                  = 0x184772FFFD0C6410ull;
constexpr uint64_t START_EXPENSIVE_SYNCHRONOUS_SHAPE_TEST_LOS_PROBE = 0x5CE1AA79C886F927ull;
constexpr uint64_t GET_SHAPE_TEST_RESULT                 = 0xAEF704E212175383ull;
constexpr uint64_t GET_MODEL_DIMENSIONS                  = 0x2FAB58182347222Aull;
constexpr uint64_t GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD  = 0x9CE61954D5D63565ull;
constexpr uint64_t WEAR_METAPED_PIECE                    = 0x33E80177B03DA5B6ull;
constexpr uint64_t TAKE_OFF_METAPED_ITEM                 = 0xD91AA37E72B91618ull;
constexpr uint64_t _GET_ITEMSLOT_KIT_FOR_PED             = 0x8822848B713C385Eull;  // (Ped, Hash kit) -> Hash wearable state (0 if not worn)
constexpr uint64_t IS_PED_READY_TO_RENDER                = 0x273014C35F437051ull;
constexpr uint64_t _SET_PLAYER_FACIAL_MOOD               = 0x59791CA11BEAE9E6ull;
constexpr uint64_t _CLEAR_PLAYER_FACIAL_MOOD             = 0xCFD4D778F92C407Cull;
constexpr uint64_t CLEAR_FACIAL_IDLE_ANIM_OVERRIDE       = 0xE114E7D08D9DA933ull;
constexpr uint64_t PLAY_FACIAL_ANIM                      = 0x5363FF121E19A357ull;

// ---- Ped dirt / blood ("noDirt" option & manual Clean/Wash Actors) ----
// Source: _ref/vi-natives (PED/* & PERSCHAR/*, GTA VI 1.0.2.1 verified hashes).
// Every call is guarded by nativeExists.
constexpr uint64_t CLEAR_PED_ENV_DIRT                    = 0x597BAD5A9A7A26AAull;  // GTA V 0x6585D955A68452A5
constexpr uint64_t CLEAR_PED_BLOOD_DAMAGE                = 0x5A5BA7E8701DD98Aull;  // GTA V 0x8FE22675A5A45817
constexpr uint64_t _GET_PED_DIRT_LEVEL                   = 0xE9FD50E9639E69CCull;  // float 0 (clean) .. 2, read-only
constexpr uint64_t CLEAR_PED_BLOOD_DAMAGE_BY_ZONE        = 0xABF7260BA91C4873ull;  // (Ped, zone=17 WholeBody)
constexpr uint64_t CLEAR_PED_DAMAGE_DECAL_BY_ZONE_ALL    = 0x1033B5D5ADC38651ull;  // (Ped, zone=17, joaat("All")=0x45835226)
constexpr uint64_t _CLEAR_PED_WEAR_DECALS_BY_ZONE        = 0xFDF5C2281251A7ECull;  // (Ped, zone=17 WholeBody)
constexpr uint64_t _CLEAR_PED_OVERLAY_DAMAGE_BY_ZONE     = 0x778EAF02CB3EEEEBull;  // (Ped, zone=17 WholeBody)
constexpr uint64_t _SET_OUTFIT_DIRT_LEVEL                = 0x93CA7214A2F6FBF2ull;  // (Ped, float 0..1)
constexpr uint64_t _GET_PERSCHAR_INDEX_FROM_PED_INDEX    = 0xC2AFEF69CD5E1C47ull;  // (Ped) -> Entity (perschar)
constexpr uint64_t _IS_PERSISTENT_CHARACTER_VALID        = 0x6ECCAA0C7FF20C03ull;  // (Entity) -> BOOL
constexpr uint64_t _GET_PERSCHAR_INFO_HASH               = 0xE14D40F7F7B2B95Dull;  // (Entity) -> Hash (player_jason/player_lucia)
constexpr uint64_t _SET_PERSCHAR_DIRT_INTENSITY          = 0x8F569CB89CA9B778ull;  // (Hash, float 0..1)
constexpr uint64_t _RESET_PERSCHAR_DIRT                  = 0xB97DFBC724BFCF47ull;  // (Hash) -> removes peddirt zones/items only

// ---- Localization ----
constexpr uint64_t GET_CURRENT_LANGUAGE                  = 0x397CA033246E825Aull;

// ---- Weapon Holster / Reticle Suppression ----
constexpr uint64_t GET_CURRENT_PED_WEAPON                = 0x465FE2ABC5781BB4ull;
constexpr uint64_t SET_CURRENT_PED_WEAPON                = 0xAB6883F352096D4Dull;
constexpr uint64_t HIDE_PED_WEAPON_FOR_SCRIPTED_CUTSCENE = 0x68F53F867A8BBED0ull;
constexpr uint32_t kUnarmedWeaponHash                    = 0x5595784Fu;

// ---- Physiology: Sweat, Wetness, Water, PTFX, Decals & Blush ----
// Helper: converts a GTA V 64-bit native hash to its GTA VI 1.0.2.1 swap32+invert form
// (matching verified CLEAR_PED_ENV_DIRT / CLEAR_PED_BLOOD_DAMAGE above).
constexpr uint64_t swapInvertHash(uint64_t gtavHash) {
    return ~(((gtavHash & 0xFFFFFFFFull) << 32) | (gtavHash >> 32));
}

// Sweat & Wetness (OSweat / Wet Function)
// Verified vi-natives GTA VI 1.0.2.1: SET_PED_SWEAT takes 0.0..1.0 (NOT GTA V's 0..100!)
// and _CLEAR_PED_SWEAT (0xEBD9415696ACCF5C) zeroes the ped sweat component (+0x374) cleanly.
constexpr uint64_t SET_PED_SWEAT_VI                      = swapInvertHash(0x27B0405F59637D1Full);
constexpr uint64_t SET_PED_SWEAT_V                       = 0x27B0405F59637D1Full;
constexpr uint64_t CLEAR_PED_SWEAT_VI                    = 0xEBD9415696ACCF5Cull;
constexpr uint64_t SET_PED_WETNESS_HEIGHT_VI             = swapInvertHash(0x44CB6447D2571AA0ull);
constexpr uint64_t SET_PED_WETNESS_HEIGHT_V              = 0x44CB6447D2571AA0ull;
constexpr uint64_t SET_PED_WETNESS_THIS_FRAME_VI         = swapInvertHash(0xB5485E4907B53019ull);
constexpr uint64_t SET_PED_WETNESS_THIS_FRAME_V          = 0xB5485E4907B53019ull;
constexpr uint64_t CLEAR_PED_WETNESS_VI                  = swapInvertHash(0x9C720776DAA43E7Eull);
constexpr uint64_t CLEAR_PED_WETNESS_V                   = 0x9C720776DAA43E7Eull;
constexpr uint64_t IS_ENTITY_IN_WATER_VI                 = 0x53BB98DC221A3EDAull;  // verified vi-natives (corroborated, swapInvert(rdr3))
constexpr uint64_t IS_ENTITY_IN_WATER_RDR                = swapInvertHash(0xCFB0A0D8EDD145A3ull);

// Particles (OCum PTFX bursts — verified vi-natives GTA VI 1.0.2.1; asset & fx names take JOAAT Hash!)
constexpr uint64_t REQUEST_NAMED_PTFX_ASSET_VI           = 0x43F2B1700D4DCAC4ull;  // corroborated (Hash)
constexpr uint64_t REQUEST_NAMED_PTFX_ASSET_RDR          = swapInvertHash(0xB80D8756B4668AB6ull);
constexpr uint64_t HAS_NAMED_PTFX_ASSET_LOADED_VI        = 0x6EC70A299A448D0Dull;  // inferred-medium (Hash)
constexpr uint64_t USE_PARTICLE_FX_ASSET_VI              = 0x3DCB22ED5EF24F80ull;  // corroborated (Hash)
constexpr uint64_t SET_PTFX_NON_LOOPED_COLOUR_VI         = 0x9A885CA49F47A412ull;  // corroborated (float, float, float)
constexpr uint64_t SET_PTFX_NON_LOOPED_ALPHA_VI          = 0x58FD9315175CA6C7ull;  // corroborated (float)
constexpr uint64_t START_PTFX_NON_LOOPED_AT_COORD_VI     = 0xAEF262DAD70A4BA1ull;  // _TRIGGER_PARTICLE_FX_NON_LOOPED_AT_COORD (11 cells)
constexpr uint64_t START_PTFX_NON_LOOPED_AT_COORD_RDR    = swapInvertHash(0x25129531F77B9ED3ull);
constexpr uint64_t START_PTFX_LOOPED_AT_COORD_VI         = 0x98DF1D7AC33CD18Cull;  // _START_PTFX_LOOPED_AT_COORD (11 cells -> handle)
constexpr uint64_t STOP_PTFX_LOOPED_VI                   = 0xF774ECC4DD68F0C5ull;  // STOP_PARTICLE_FX_LOOPED (corroborated)
constexpr uint64_t SET_PTFX_LOOPED_COLOUR_VI             = 0x9E39EF33DC678603ull;  // SET_PARTICLE_FX_LOOPED_COLOUR (corroborated)
constexpr uint64_t SET_PTFX_LOOPED_ALPHA_VI              = 0xDCB08FAB77879189ull;  // SET_PARTICLE_FX_LOOPED_ALPHA (corroborated)
constexpr uint64_t GET_ENTITY_BONE_INDEX_BY_NAME_VI      = 0x3893EDB145357016ull;  // corroborated (Entity, int boneNameHash -> int)
constexpr uint64_t START_PTFX_LOOPED_ON_ENTITY_BONE_VI   = 0x4F8D9BFB6F7973B3ull;  // _START_PTFX_LOOPED_ON_ENTITY_BONE (14 cells -> handle)
constexpr uint64_t START_PTFX_NON_LOOPED_ON_BONE_VI      = 0x57CE79C1E5D77DA6ull;  // _START_PARTICLE_FX_NON_LOOPED_ON_ENTITY_BONE (14 cells -> BOOL)
constexpr uint64_t SET_PED_WETNESS_AMOUNT_VI             = 0x8F175D3406300A44ull;  // _SET_PED_WETNESS_AMOUNT (3 cells)
constexpr uint64_t START_PED_WETNESS_EFFECT_VI           = 0x44AA727631184CF8ull;  // _START_PED_WETNESS_EFFECT (2 cells)

// Verified GTA VI 1.0.2.1 hygiene, target-lock & UI prompt natives (_ref/vi-natives)
constexpr uint64_t GET_PED_WETNESS_LEVEL_VI              = 0x0D0B08D30A857C71ull;  // float _GET_PED_WETNESS_LEVEL(Ped)
constexpr uint64_t GET_PED_WETNESS_AMOUNT_VI             = 0x4C68AA237855126Aull;  // float _GET_PED_WETNESS_AMOUNT(Ped)
constexpr uint64_t GET_RAIN_LEVEL_VI                     = 0x3ECFDDB46CE4A0B3ull;  // float GET_RAIN_LEVEL()
constexpr uint64_t IS_PED_USING_ANY_SCENARIO_VI          = 0x7F07AEBCA854B5CFull;  // BOOL IS_PED_USING_ANY_SCENARIO(Ped, BOOL)
constexpr uint64_t GET_SCENARIO_TYPE_OF_POINT_PED_IS_USING_VI = 0xAA78625DD2FA8E44ull; // int _GET_SCENARIO_TYPE_OF_POINT_PED_IS_USING(Ped)
constexpr uint64_t IS_ENTITY_PLAYING_ANIM_SCENE_VI       = 0x44F20B4EC549384Full;  // BOOL IS_ENTITY_PLAYING_ANIM_SCENE(Entity, int kinds, Entity scene)
constexpr uint64_t ENTITY_IS_IN_ANY_SCRIPTED_SCENE_VI    = 0x81BB2A5FADF18311ull;  // BOOL _ENTITY_IS_IN_ANY_SCRIPTED_SCENE(Entity)
constexpr uint64_t IS_IN_SCRIPTED_ACTION_VI              = 0x28F0B909D4C23165ull;  // BOOL _IS_IN_SCRIPTED_ACTION(Ped)
constexpr uint64_t GET_PED_DAMAGE_CLEANLINESS_VI         = 0x0174F4B57710012Aull;  // int _GET_PED_DAMAGE_CLEANLINESS(Ped)
constexpr uint64_t UI_PROMPT_GET_ACTIVE_PROMPT_TEXT_VI   = 0x3F87DCBC45A6BB22ull;  // const char* _UI_PROMPT_GET_ACTIVE_PROMPT_TEXT()
constexpr uint64_t UI_PROMPT_REGISTER_BEGIN_VI           = 0xA5AE6BE6FB06821Bull;  // Prompt _UI_PROMPT_REGISTER_BEGIN()
constexpr uint64_t UI_PROMPT_SET_CONTROL_ACTION_VI       = 0x6B5F7DA74ACAD48Bull;  // int _UI_PROMPT_SET_CONTROL_ACTION(Prompt, Hash)
constexpr uint64_t UI_PROMPT_SET_TEXT_VI                 = 0x62CFE87AB90C8339ull;  // void UI_PROMPT_SET_TEXT(Prompt, Hash)
constexpr uint64_t UI_PROMPT_SET_STANDARD_MODE_VI        = 0x66888BE43399A986ull;  // void _UI_PROMPT_SET_STANDARD_MODE(Prompt, BOOL)
constexpr uint64_t UI_PROMPT_SET_PRIORITY_VI             = 0x2F2E9D7635DB0AD7ull;  // void _UI_PROMPT_SET_PRIORITY(Prompt, int)
constexpr uint64_t UI_PROMPT_SET_TYPE_VI                 = 0x6406DC4E0B5A3BAFull;  // void _UI_PROMPT_SET_TYPE(Prompt, int)
constexpr uint64_t UI_PROMPT_CONTEXT_SET_ENTITY_VI       = 0x998BDC41B2EF8BF9ull;  // void _UI_PROMPT_CONTEXT_SET_ENTITY(Prompt, EntityRef)
constexpr uint64_t UI_PROMPT_SET_ATTRIBUTE_VI            = 0x1D1E7FC0A9F1892Aull;  // void _UI_PROMPT_SET_ATTRIBUTE(Prompt, int, BOOL)
constexpr uint64_t UI_PROMPT_END_REGISTRATION_VI         = 0x5DD527460855D969ull;  // void _UI_PROMPT_END_REGISTRATION(Prompt)
constexpr uint64_t UI_PROMPT_SET_ENABLED_VI              = 0xC59CF2DE75F04B2Full;  // void _UI_PROMPT_SET_ENABLED(Prompt, BOOL)
constexpr uint64_t UI_PROMPT_SET_VISIBLE_VI              = 0x021F8A118EDEA533ull;  // void _UI_PROMPT_SET_VISIBLE(Prompt, BOOL)
constexpr uint64_t UI_PROMPT_IS_JUST_PRESSED_VI          = 0xE2C0533AD878339Eull;  // BOOL _UI_PROMPT_IS_JUST_PRESSED(Prompt)
constexpr uint64_t UI_PROMPT_IS_PRESSED_VI               = 0xFF799680DE19F1DCull;  // BOOL _UI_PROMPT_IS_PRESSED(Prompt)
constexpr uint64_t UI_PROMPT_IS_VALID_VI                 = 0x22EA7656CB8B9604ull;  // BOOL _UI_PROMPT_IS_VALID(Prompt)
constexpr uint64_t UI_PROMPT_DELETE_VI                   = 0xB2EC30A6FF121772ull;  // void _UI_PROMPT_DELETE(Prompt)
constexpr uint64_t GET_PLAYER_INTERACTION_TARGET_ENTITY_VI = 0x3CD0DB1EC11E0857ull; // BOOL GET_PLAYER_INTERACTION_TARGET_ENTITY(int, Any*, BOOL, BOOL)
constexpr uint64_t GET_PLAYER_TARGET_ENTITY_VI           = 0x6637598F5199C222ull;  // BOOL GET_PLAYER_TARGET_ENTITY(int, Any*)

// Decals & Blush Overlay (OCum decals + OBlush — verified vi-natives where present)
constexpr uint64_t ADD_DECAL_VI                          = 0xDB107A3FA834D989ull;  // hash-proven (20 cells: int, Vec3, Entity, Vec3, 8 floats, 5 BOOLs)
constexpr uint64_t REMOVE_DECAL_VI                       = 0xD14F4477B658DFAAull;  // corroborated (int)
constexpr uint64_t APPLY_PED_DAMAGE_DECAL_VI             = swapInvertHash(0x397C38AA7B4A5F83ull);
constexpr uint64_t CLEAR_PED_DAMAGE_DECAL_BY_ZONE_VI     = 0x1033B5D5ADC38651ull;  // corroborated (Entity, int, Hash)
constexpr uint64_t SET_PED_HEAD_OVERLAY_VI               = swapInvertHash(0x48F44967FA05CC1Eull);
constexpr uint64_t SET_PED_HEAD_OVERLAY_COLOR_VI         = swapInvertHash(0x497BF74A7B9CB952ull);
constexpr uint64_t GET_PED_BONE_INDEX                    = 0x41A551CEC0BD72F7ull;  // GTA V 0x3F428D08BE5AAE31

// ---- PAD / Control Suppression (used when OStim UI or FreeCam is active with gamepad) ----
constexpr uint64_t DISABLE_ALL_CONTROL_ACTIONS_VI        = swapInvertHash(0x5F4B6931816E599Bull);
constexpr uint64_t DISABLE_ALL_CONTROL_ACTIONS_V         = 0x5F4B6931816E599Bull;
constexpr uint64_t DISABLE_CONTROL_ACTION_VI             = swapInvertHash(0xFE99B66D079CF6BCull);
constexpr uint64_t DISABLE_CONTROL_ACTION_V              = 0xFE99B66D079CF6BCull;
constexpr uint64_t ENABLE_CONTROL_ACTION_VI              = 0xA29B3EAACAEDDFDAull;  // PAD::ENABLE_CONTROL_ACTION (verified 1.0.2.1)
constexpr uint64_t IS_CONTROL_JUST_PRESSED_VI            = 0xE224B6D0A7FBE8EFull;  // PAD::IS_CONTROL_JUST_PRESSED (verified 1.0.2.1)
constexpr uint64_t IS_CONTROL_PRESSED_VI                 = 0x6A8DA5B50C5DE432ull;  // PAD::IS_CONTROL_PRESSED (verified 1.0.2.1)
constexpr uint64_t GET_CONTROL_UNBOUND_NORMAL_VI         = 0x13ADF63AA47B2F63ull;  // PAD::GET_CONTROL_UNBOUND_NORMAL (verified 1.0.2.1)
constexpr uint64_t SET_INPUT_EXCLUSIVE_VI                = 0x11D6124E121B891Aull;  // PAD::SET_INPUT_EXCLUSIVE (verified 1.0.2.1)

// ---- HUD / Waypoint & 3D World Blip Suppression During Scenes (GTA VI 1.0.2.1 verified) ----
constexpr uint64_t IS_WAYPOINT_ACTIVE                    = 0x3954A11BDFD4E440ull;  // HUD::IS_WAYPOINT_ACTIVE
constexpr uint64_t GET_ACTIVE_WAYPOINT_COORDS            = 0x3C0878C4D64CF2F8ull;  // MAP::_GET_ACTIVE_WAYPOINT_COORDS
constexpr uint64_t SET_WAYPOINT_OFF                      = 0xFDF2CBC60573BE17ull;  // MAP::SET_WAYPOINT_OFF
constexpr uint64_t CLEAR_GPS_PLAYER_WAYPOINT             = 0xACE77ABDA781F87Aull;  // MAP::CLEAR_GPS_PLAYER_WAYPOINT
constexpr uint64_t SET_NEW_WAYPOINT_AT_COORD             = 0x43D5F41AED047FF0ull;  // HUD::_SET_NEW_WAYPOINT_AT_COORD
constexpr uint64_t BLIP_ADD_MODIFIER                     = 0x40E921D099D2C9B5ull;  // MAP::BLIP_ADD_MODIFIER
constexpr uint64_t BLIP_REMOVE_MODIFIER                  = 0xC2873E904FA62842ull;  // MAP::BLIP_REMOVE_MODIFIER
constexpr uint32_t kBlipModifierHiddenHash               = 0xB946AEF0u;            // joaat("blip_modifier_hidden")

// ---- Wanted Level Suppression During Scenes (GTA VI 1.0.2.1 verified) ----
constexpr uint64_t GET_PLAYER_INDEX                      = 0x26A8372BB81C7A4Full;  // PLAYER::GET_PLAYER_INDEX
constexpr uint64_t GET_MAX_WANTED_LEVEL                  = 0x1D4867B52FB3052Eull;  // PLAYER::GET_MAX_WANTED_LEVEL
constexpr uint64_t SET_MAX_WANTED_LEVEL                  = 0x11DC91E6D75B42D3ull;  // PLAYER::SET_MAX_WANTED_LEVEL
constexpr uint64_t CLEAR_PLAYER_WANTED_LEVEL             = 0x6D738559B1B46693ull;  // PLAYER::CLEAR_PLAYER_WANTED_LEVEL
constexpr uint64_t GET_PLAYER_WANTED_LEVEL               = 0xF6740262543ACD06ull;  // PLAYER::GET_PLAYER_WANTED_LEVEL
constexpr uint64_t SET_DISABLE_PLAYER_WANTED_LEVEL       = 0xC6E004E4798B2EC7ull;  // PLAYER::_SET_DISABLE_PLAYER_WANTED_LEVEL
constexpr uint64_t SET_POLICE_IGNORE_PLAYER              = 0x3CDC5451252F7504ull;  // PLAYER::SET_POLICE_IGNORE_PLAYER

// ---- Player Target / Interactive Focus (GTA VI 1.0.2.1 verified) ----
constexpr uint64_t IS_PLAYER_INTERACTIVE_FOCUSING_VI     = 0xF8F71B7DE5AE4019ull;  // PLAYER::_IS_PLAYER_INTERACTIVE_FOCUSING (RVA 0x045032B0)

}  // namespace nid

// ============================================================================
//  Hashing Helpers (JOAAT + MurmurHash3_x64_128 lower 64 bits)
// ============================================================================
inline uint32_t joaat(const char* s) {
    if (!s) return 0;
    uint32_t h = 0;
    for (; *s; ++s) {
        unsigned char c = static_cast<unsigned char>(*s);
        if (c >= 'A' && c <= 'Z') c = static_cast<unsigned char>(c - 'A' + 'a');
        h += c;
        h += (h << 10);
        h ^= (h >> 6);
    }
    h += (h << 3);
    h ^= (h >> 11);
    h += (h << 15);
    return h;
}

namespace hash_detail {
inline uint64_t rotl64(uint64_t x, int r) { return (x << r) | (x >> (64 - r)); }
inline uint64_t fmix64(uint64_t k) {
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDULL;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ULL;
    k ^= k >> 33;
    return k;
}
}  // namespace hash_detail

// MurmurHash3_x64_128 lower 64 bits on lowercased ASCII string (matches GTA VI model keys)
inline uint64_t modelKey64(const char* raw) {
    if (!raw) return 0;
    std::string s(raw);
    for (char& ch : s) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    const uint8_t* data = reinterpret_cast<const uint8_t*>(s.data());
    const size_t len = s.size();
    const size_t nblocks = len / 16;
    uint64_t h1 = 0, h2 = 0;
    constexpr uint64_t c1 = 0x87C37B91114253D5ULL;
    constexpr uint64_t c2 = 0x4CF5AD432745937FULL;

    for (size_t i = 0; i < nblocks; ++i) {
        uint64_t k1 = 0, k2 = 0;
        std::memcpy(&k1, data + i * 16, 8);
        std::memcpy(&k2, data + i * 16 + 8, 8);
        k1 *= c1;
        k1 = hash_detail::rotl64(k1, 31);
        k1 *= c2;
        h1 ^= k1;
        h1 = hash_detail::rotl64(h1, 27);
        h1 += h2;
        h1 = h1 * 5 + 0x52DCE729ULL;
        k2 *= c2;
        k2 = hash_detail::rotl64(k2, 33);
        k2 *= c1;
        h2 ^= k2;
        h2 = hash_detail::rotl64(h2, 31);
        h2 += h1;
        h2 = h2 * 5 + 0x38495AB5ULL;
    }

    const uint8_t* tail = data + nblocks * 16;
    uint64_t k1 = 0, k2 = 0;
    switch (len & 15) {
    case 15: k2 ^= uint64_t(tail[14]) << 48; [[fallthrough]];
    case 14: k2 ^= uint64_t(tail[13]) << 40; [[fallthrough]];
    case 13: k2 ^= uint64_t(tail[12]) << 32; [[fallthrough]];
    case 12: k2 ^= uint64_t(tail[11]) << 24; [[fallthrough]];
    case 11: k2 ^= uint64_t(tail[10]) << 16; [[fallthrough]];
    case 10: k2 ^= uint64_t(tail[9]) << 8;   [[fallthrough]];
    case 9:
        k2 ^= uint64_t(tail[8]);
        k2 *= c2;
        k2 = hash_detail::rotl64(k2, 33);
        k2 *= c1;
        h2 ^= k2;
        [[fallthrough]];
    case 8: k1 ^= uint64_t(tail[7]) << 56; [[fallthrough]];
    case 7: k1 ^= uint64_t(tail[6]) << 48; [[fallthrough]];
    case 6: k1 ^= uint64_t(tail[5]) << 40; [[fallthrough]];
    case 5: k1 ^= uint64_t(tail[4]) << 32; [[fallthrough]];
    case 4: k1 ^= uint64_t(tail[3]) << 24; [[fallthrough]];
    case 3: k1 ^= uint64_t(tail[2]) << 16; [[fallthrough]];
    case 2: k1 ^= uint64_t(tail[1]) << 8;  [[fallthrough]];
    case 1:
        k1 ^= uint64_t(tail[0]);
        k1 *= c1;
        k1 = hash_detail::rotl64(k1, 31);
        k1 *= c2;
        h1 ^= k1;
        break;
    default:
        break;
    }
    h1 ^= len;
    h2 ^= len;
    h1 += h2;
    h2 += h1;
    h1 = hash_detail::fmix64(h1);
    h2 = hash_detail::fmix64(h2);
    h1 += h2;
    return h1;
}

// ============================================================================
//  Typed Native Wrappers (only call from ViceHook script fibers!)
// ============================================================================
namespace nat {

// ---- Core & Entity ----
inline Ped playerPedId() {
    return vh::invoke<Ped>(nid::PLAYER_PED_ID);
}
inline bool doesEntityExist(Entity e) {
    return e.valid() && vh::invoke<BOOL>(nid::DOES_ENTITY_EXIST, e) != FALSE;
}
inline bool isEntityAPed(Entity e) {
    return e.valid() && vh::invoke<BOOL>(nid::IS_ENTITY_A_PED, e) != FALSE;
}
inline bool isPedAPlayer(Ped p) {
    return p.valid() && vh::invoke<BOOL>(nid::IS_PED_A_PLAYER, p) != FALSE;
}
inline bool isPedHuman(Ped p) {
    return p.valid() && vh::invoke<BOOL>(nid::IS_PED_HUMAN, p) != FALSE;
}
inline bool isPedMale(Ped p) {
    return p.valid() && vh::invoke<BOOL>(nid::IS_PED_MALE, p) != FALSE;
}
inline bool isPedDeadOrDying(Ped p, BOOL checkInc = TRUE) {
    return !p.valid() || vh::invoke<BOOL>(nid::IS_PED_DEAD_OR_DYING, p, checkInc) != FALSE;
}
inline uint64_t getEntityModel(Entity e) {
    return e.valid() ? vh::invoke<uint64_t>(nid::GET_ENTITY_MODEL, e) : 0ull;
}
inline void setEntityVisible(Entity e, bool toggle) {
    if (e.valid()) vh::invoke<void>(nid::SET_ENTITY_VISIBLE, e, toggle ? TRUE : FALSE);
}
inline bool isEntityVisible(Entity e) {
    if (!e.valid()) return false;
    return nativeExists(nid::IS_ENTITY_VISIBLE) ? (vh::invoke<BOOL>(nid::IS_ENTITY_VISIBLE, e) != FALSE) : true;
}
inline bool isModelAPed(uint64_t model) {
    if (!model) return false;
    if (!nativeExists(nid::IS_MODEL_A_PED)) return true;
    return vh::invoke<BOOL>(nid::IS_MODEL_A_PED, model) != FALSE;
}
inline void requestModel(uint64_t model, bool p1 = false) {
    if (model && nativeExists(nid::REQUEST_MODEL)) {
        vh::invoke<void>(nid::REQUEST_MODEL, model, p1 ? TRUE : FALSE);
    }
}
inline bool hasModelLoaded(uint64_t model) {
    if (!model) return false;
    if (!nativeExists(nid::HAS_MODEL_LOADED)) return true;
    return vh::invoke<BOOL>(nid::HAS_MODEL_LOADED, model) != FALSE;
}
inline void setModelAsNoLongerNeeded(uint64_t model) {
    if (model && nativeExists(nid::SET_MODEL_AS_NO_LONGER_NEEDED)) {
        vh::invoke<void>(nid::SET_MODEL_AS_NO_LONGER_NEEDED, model);
    }
}
inline void deletePed(Ped* ped) {
    if (ped && ped->valid() && nativeExists(nid::DELETE_PED)) {
        vh::invoke<void>(nid::DELETE_PED, reinterpret_cast<Any>(ped));
    }
}
inline void setPedAsNoLongerNeeded(Ped* ped) {
    if (ped && ped->valid() && nativeExists(nid::SET_PED_AS_NO_LONGER_NEEDED)) {
        vh::invoke<void>(nid::SET_PED_AS_NO_LONGER_NEEDED, reinterpret_cast<Any>(ped));
    }
}
inline int getPlayerIndex() {
    if (!nativeExists(nid::GET_PLAYER_INDEX)) return 0;
    return vh::invoke<int>(nid::GET_PLAYER_INDEX);
}
inline int getMaxWantedLevel() {
    if (!nativeExists(nid::GET_MAX_WANTED_LEVEL)) return 5;
    return vh::invoke<int>(nid::GET_MAX_WANTED_LEVEL);
}
inline void setMaxWantedLevel(int maxLevel) {
    if (nativeExists(nid::SET_MAX_WANTED_LEVEL)) {
        vh::invoke<void>(nid::SET_MAX_WANTED_LEVEL, maxLevel);
    }
}
inline void clearPlayerWantedLevel(Ped playerPed) {
    if (!nativeExists(nid::CLEAR_PLAYER_WANTED_LEVEL)) return;
    if (playerPed.valid()) {
        vh::invoke<void>(nid::CLEAR_PLAYER_WANTED_LEVEL, playerPed);
    }
    // Dual-form safety: some 1.0.2.1 builds/hooks also accept player index
    vh::invoke<void>(nid::CLEAR_PLAYER_WANTED_LEVEL, getPlayerIndex());
}
inline void setDisablePlayerWantedLevel(Ped playerPed, bool disable) {
    if (!nativeExists(nid::SET_DISABLE_PLAYER_WANTED_LEVEL)) return;
    const BOOL flag = disable ? TRUE : FALSE;
    if (playerPed.valid()) {
        vh::invoke<void>(nid::SET_DISABLE_PLAYER_WANTED_LEVEL, playerPed, flag);
    }
    vh::invoke<void>(nid::SET_DISABLE_PLAYER_WANTED_LEVEL, getPlayerIndex(), flag);
}
inline void setPoliceIgnorePlayer(Ped playerPed, bool ignore) {
    if (!nativeExists(nid::SET_POLICE_IGNORE_PLAYER)) return;
    const BOOL flag = ignore ? TRUE : FALSE;
    if (playerPed.valid()) {
        vh::invoke<void>(nid::SET_POLICE_IGNORE_PLAYER, playerPed, flag);
    }
    vh::invoke<void>(nid::SET_POLICE_IGNORE_PLAYER, getPlayerIndex(), flag);
}
inline void setEntityAsMissionEntity(Ped ent, bool p1, bool p2) {
    if (ent.valid() && nativeExists(nid::SET_ENTITY_AS_MISSION_ENTITY)) {
        vh::invoke<void>(nid::SET_ENTITY_AS_MISSION_ENTITY, ent,
                         p1 ? TRUE : FALSE, p2 ? TRUE : FALSE);
    }
}
inline void setEntityAsNoLongerNeeded(Ped* ent) {
    if (ent && ent->valid() && nativeExists(nid::SET_ENTITY_AS_NO_LONGER_NEEDED)) {
        vh::invoke<void>(nid::SET_ENTITY_AS_NO_LONGER_NEEDED, reinterpret_cast<Any>(ent));
    }
}

// Safe helper for GET_PED_NEARBY_PEDS (0x8173B594DC070A03)
namespace detail {
inline bool memReadable(uintptr_t a, size_t n) {
    if (a < 0x10000 || n == 0 || a + n < a) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(reinterpret_cast<const void*>(a), &mbi, sizeof(mbi)) ||
        mbi.State != MEM_COMMIT || (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS))) {
        return false;
    }
    return a + n <= reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
}
}  // namespace detail

template <class Fn>
inline bool forEachNearbyPed(Ped centerPed, Fn&& callback, int ignoreType = -1) {
    if (!centerPed.valid()) return false;
    alignas(16) uint64_t buf[8] = {};
    vh::invoke<void>(nid::GET_PED_NEARBY_PEDS, centerPed, reinterpret_cast<Any>(buf), ignoreType);
    const uintptr_t arr = static_cast<uintptr_t>(buf[0]);
    if (!detail::memReadable(arr, 0x30)) return false;
    const uint64_t* q = reinterpret_cast<const uint64_t*>(arr);
    const uint64_t count = q[2];
    if (count > 512) return false;
    if (count == 0) return true;
    if (!detail::memReadable(arr + 0x28, static_cast<size_t>(count) * 16)) return false;
    for (uint64_t i = 0; i < count; ++i) {
        Entity e{q[5 + i * 2], q[6 + i * 2]};
        if (e.valid()) callback(e);
    }
    return true;
}

// ---- Positioning & Locking ----
inline Vector3 getEntityCoords(Entity e, bool ignoreVehicle = true) {
    return e.valid() ? vh::invoke<Vector3>(nid::GET_ENTITY_COORDS, e, ignoreVehicle ? TRUE : FALSE) : Vector3{};
}
inline void setEntityCoords(Entity e, Vector3 pos, bool p2 = false, bool p3 = false,
                            bool p4 = false, bool p5 = false, float p6 = -1.0f) {
    if (!e.valid()) return;
    vh::invoke<void>(nid::SET_ENTITY_COORDS, e, pos,
                     p2 ? TRUE : FALSE, p3 ? TRUE : FALSE,
                     p4 ? TRUE : FALSE, p5 ? TRUE : FALSE, p6);
}
inline float getEntityHeading(Entity e) {
    return e.valid() ? vh::invoke<float>(nid::GET_ENTITY_HEADING, e) : 0.0f;
}
inline void setEntityHeading(Entity e, float heading) {
    if (e.valid()) vh::invoke<void>(nid::SET_ENTITY_HEADING, e, heading);
}
inline Vector3 getEntityRotation(Entity e, int rotOrder = 2) {
    return e.valid() ? vh::invoke<Vector3>(nid::GET_ENTITY_ROTATION, e, rotOrder) : Vector3{};
}
inline void setEntityRotation(Entity e, Vector3 rot, int rotOrder = 2, bool p3 = true) {
    if (e.valid()) vh::invoke<void>(nid::SET_ENTITY_ROTATION, e, rot, rotOrder, p3 ? TRUE : FALSE);
}
inline void freezeEntityPosition(Entity e, bool toggle) {
    if (e.valid()) vh::invoke<void>(nid::FREEZE_ENTITY_POSITION, e, toggle ? TRUE : FALSE);
}
inline void setEntityCollision(Entity e, bool toggle, bool keepPhysics = false, bool p3 = false) {
    if (e.valid()) {
        vh::invoke<void>(nid::SET_ENTITY_COLLISION, e,
                         toggle ? TRUE : FALSE, keepPhysics ? TRUE : FALSE, p3 ? TRUE : FALSE);
    }
}
inline void setEntityInvincible(Entity e, bool toggle) {
    if (e.valid()) vh::invoke<void>(nid::SET_ENTITY_INVINCIBLE, e, toggle ? TRUE : FALSE);
}
inline void setEntityVelocity(Entity e, Vector3 vel) {
    if (e.valid()) vh::invoke<void>(nid::SET_ENTITY_VELOCITY, e, vel);
}
inline void setPedCanRagdoll(Ped p, bool toggle) {
    if (p.valid()) vh::invoke<void>(nid::SET_PED_CAN_RAGDOLL, p, toggle ? TRUE : FALSE);
}
inline void setPedCanRagdollFromPlayerImpact(Ped p, bool toggle) {
    if (p.valid()) vh::invoke<void>(nid::SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT, p, toggle ? TRUE : FALSE);
}
inline void setBlockingOfNonTemporaryEvents(Ped p, bool toggle) {
    if (p.valid()) vh::invoke<void>(nid::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, p, toggle ? TRUE : FALSE);
}
inline void setPedKeepTask(Ped p, bool toggle) {
    if (p.valid()) vh::invoke<void>(nid::SET_PED_KEEP_TASK, p, toggle ? TRUE : FALSE);
}
inline void clearPedTasks(Ped p, bool p1 = true, bool p2 = true) {
    if (p.valid()) vh::invoke<void>(nid::CLEAR_PED_TASKS, p, p1 ? TRUE : FALSE, p2 ? TRUE : FALSE);
}
inline void clearPedTasksImmediately(Ped p, bool p1 = false, bool p2 = true) {
    if (p.valid()) vh::invoke<void>(nid::CLEAR_PED_TASKS_IMMEDIATELY, p, p1 ? TRUE : FALSE, p2 ? TRUE : FALSE);
}
inline void taskStandStill(Ped p, int durationMs = -1) {
    if (p.valid()) vh::invoke<void>(nid::TASK_STAND_STILL, p, durationMs);
}
inline void setPedDesiredHeading(Ped ped, float headingRad) {
    if (ped.valid() && nativeExists(nid::SET_PED_DESIRED_HEADING)) {
        vh::invoke<void>(nid::SET_PED_DESIRED_HEADING, ped, headingRad);
    }
}
inline void forceAllHeadingValuesToAlign(Ped ped) {
    if (ped.valid() && nativeExists(nid::FORCE_ALL_HEADING_VALUES_TO_ALIGN)) {
        vh::invoke<void>(nid::FORCE_ALL_HEADING_VALUES_TO_ALIGN, ped);
    }
}
inline void setPedCanUseAutoConversationLookat(Ped ped, bool toggle) {
    if (ped.valid() && nativeExists(nid::SET_PED_CAN_USE_AUTO_CONVERSATION_LOOKAT)) {
        vh::invoke<void>(nid::SET_PED_CAN_USE_AUTO_CONVERSATION_LOOKAT, ped, toggle ? TRUE : FALSE);
    }
}
inline void taskClearLookAt(Ped ped) {
    if (ped.valid() && nativeExists(nid::TASK_CLEAR_LOOK_AT)) {
        vh::invoke<void>(nid::TASK_CLEAR_LOOK_AT, ped);
    }
}

// ---- Camera & Focus ----
inline Cam createCamera(Hash camHash, bool active = true) {
    return vh::invoke<Cam>(nid::CREATE_CAMERA, camHash, active ? TRUE : FALSE);
}
inline void setCamActive(Cam cam, bool active) {
    vh::invoke<void>(nid::SET_CAM_ACTIVE, cam, active ? TRUE : FALSE);
}
inline void setCamCoord(Cam cam, Vector3 pos, bool p2 = false) {
    vh::invoke<void>(nid::SET_CAM_COORD, cam, pos, p2 ? TRUE : FALSE);
}
inline void setCamRot(Cam cam, Vector3 rot, int rotOrder = 2, bool p3 = false) {
    vh::invoke<void>(nid::SET_CAM_ROT, cam, rot, rotOrder, p3 ? TRUE : FALSE);
}
inline void setCamFov(Cam cam, float fov) {
    vh::invoke<void>(nid::SET_CAM_FOV, cam, fov);
}
inline void setCamNearClip(Cam cam, float nearClip) {
    vh::invoke<void>(nid::SET_CAM_NEAR_CLIP, cam, nearClip);
}
inline void renderScriptCams(bool render, bool ease = false, int easeTime = 0,
                             bool p3 = true, bool p4 = false, int p5 = 0) {
    vh::invoke<void>(nid::RENDER_SCRIPT_CAMS,
                     render ? TRUE : FALSE, ease ? TRUE : FALSE, easeTime,
                     p3 ? TRUE : FALSE, p4 ? TRUE : FALSE, p5);
}
inline void destroyCam(Cam cam, bool thisScriptCheck = false) {
    vh::invoke<void>(nid::DESTROY_CAM, cam, thisScriptCheck ? TRUE : FALSE);
}
inline bool doesCamExist(Cam cam) {
    return vh::invoke<BOOL>(nid::DOES_CAM_EXIST, cam) != FALSE;
}
inline bool isCamRendering(Cam cam) {
    return vh::invoke<BOOL>(nid::IS_CAM_RENDERING, cam) != FALSE;
}
inline Vector3 getGameplayCamCoord() {
    return vh::invoke<Vector3>(nid::GET_GAMEPLAY_CAM_COORD);
}
inline Vector3 getGameplayCamRot(int rotOrder = 2) {
    return vh::invoke<Vector3>(nid::GET_GAMEPLAY_CAM_ROT, rotOrder);
}
inline float getGameplayCamFov() {
    return vh::invoke<float>(nid::GET_GAMEPLAY_CAM_FOV);
}
inline Vector3 getFinalRenderedCamCoord() {
    return vh::invoke<Vector3>(nid::GET_FINAL_RENDERED_CAM_COORD);
}
inline Vector3 getFinalRenderedCamRot(int rotOrder = 2) {
    return vh::invoke<Vector3>(nid::GET_FINAL_RENDERED_CAM_ROT, rotOrder);
}
inline float getFinalRenderedCamFov() {
    return vh::invoke<float>(nid::GET_FINAL_RENDERED_CAM_FOV);
}
inline float getFinalRenderedCamNearClip(float fallback = 0.15f) {
    static bool s_faulted = false;
    if (s_faulted || !nativeExists(nid::GET_FINAL_RENDERED_CAM_NEAR_CLIP)) return fallback;
    __try {
        const float v = vh::invoke<float>(nid::GET_FINAL_RENDERED_CAM_NEAR_CLIP);
        return (std::isfinite(v) && v >= 0.005f && v <= 5.0f) ? v : fallback;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        s_faulted = true;
        return fallback;
    }
}
inline float getFinalRenderedCamFarClip(float fallback = 10000.0f) {
    static bool s_faulted = false;
    if (s_faulted || !nativeExists(nid::GET_FINAL_RENDERED_CAM_FAR_CLIP)) return fallback;
    __try {
        const float v = vh::invoke<float>(nid::GET_FINAL_RENDERED_CAM_FAR_CLIP);
        return (std::isfinite(v) && v >= 50.0f && v <= 100000.0f) ? v : fallback;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        s_faulted = true;
        return fallback;
    }
}
inline float getScreenAspectRatio(float fallback = 16.0f / 9.0f) {
    static bool s_faulted = false;
    if (s_faulted || !nativeExists(nid::GET_SCREEN_ASPECT_RATIO)) return fallback;
    __try {
        const float v = vh::invoke<float>(nid::GET_SCREEN_ASPECT_RATIO);
        return (std::isfinite(v) && v >= 0.5f && v <= 5.0f) ? v : fallback;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        s_faulted = true;
        return fallback;
    }
}
inline void setFocusPosAndVel(Vector3 pos, Vector3 vel = {}) {
    vh::invoke<void>(nid::SET_FOCUS_POS_AND_VEL, pos, vel);
}
inline void clearFocus() {
    vh::invoke<void>(nid::CLEAR_FOCUS);
}
inline bool isCinematicCamRendering() {
    return nativeExists(nid::IS_CINEMATIC_CAM_RENDERING) &&
           vh::invoke<BOOL>(nid::IS_CINEMATIC_CAM_RENDERING) != FALSE;
}
inline bool isCinematicIdleCamRendering() {
    return nativeExists(nid::IS_CINEMATIC_IDLE_CAM_RENDERING) &&
           vh::invoke<BOOL>(nid::IS_CINEMATIC_IDLE_CAM_RENDERING) != FALSE;
}
inline void triggerCinematicCamExit() {
    if (nativeExists(nid::_TRIGGER_CINEMATIC_CAM_EXIT)) {
        vh::invoke<void>(nid::_TRIGGER_CINEMATIC_CAM_EXIT);
    }
}
inline void setScriptedSceneMode(bool enable) {
    if (nativeExists(nid::_CAM_SET_SCRIPTED_SCENE_MODE)) {
        vh::invoke<void>(nid::_CAM_SET_SCRIPTED_SCENE_MODE, enable ? TRUE : FALSE);
    }
}
inline void setCamMotionBlurStrength(Cam cam, float strength) {
    if (cam <= 0 || !std::isfinite(strength) || !nativeExists(nid::SET_CAM_MOTION_BLUR_STRENGTH)) return;
    vh::invoke<void>(nid::SET_CAM_MOTION_BLUR_STRENGTH, cam, std::clamp(strength, 0.0f, 1.0f));
}
inline bool setCamFocusDistanceSafe(Cam cam, float distMeters) {
    static bool s_faulted = false;
    if (s_faulted || cam <= 0 || !std::isfinite(distMeters) || !nativeExists(nid::_SET_CAM_FOCUS_DISTANCE)) {
        return false;
    }
    __try {
        vh::invoke<void>(nid::_SET_CAM_FOCUS_DISTANCE, cam, std::clamp(distMeters, 0.15f, 100.0f));
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        s_faulted = true;
        return false;
    }
}
// Standard RAGE DoF parameter block passed by aligned pointer to CAM::_SET_CAM_DOF_PARAMS.
// Guarded with nativeExists + SEH + one-shot fault latch so unknown builds stay 100% crash-free.
struct alignas(16) CamDofParamsBlock {
    uint64_t nearInFocusPlane   = 0;  // float bit-packed in low 32 bits (RAGE script struct slot = 8 bytes)
    uint64_t farInFocusPlane    = 0;
    uint64_t nearOutOfFocus     = 0;
    uint64_t farOutOfFocus      = 0;
    uint64_t dofStrength        = 0;
    uint64_t shallowMode        = 0;
    uint64_t reserved[6]        = {};
};
inline uint64_t packScriptFloat(float v) {
    uint32_t bits = 0;
    std::memcpy(&bits, &v, sizeof(bits));
    return static_cast<uint64_t>(bits);
}
inline bool setCamDofParamsSafe(Cam cam,
                                float nearOutOfFocus,
                                float nearInFocus,
                                float farInFocus,
                                float farOutOfFocus,
                                float strength,
                                bool shallowMode) {
    static bool s_faulted = false;
    if (s_faulted || cam <= 0 || !nativeExists(nid::_SET_CAM_DOF_PARAMS)) return false;
    if (!std::isfinite(nearOutOfFocus + nearInFocus + farInFocus + farOutOfFocus + strength)) return false;
    alignas(16) CamDofParamsBlock blk{};
    blk.nearInFocusPlane = packScriptFloat(std::max(0.05f, nearInFocus));
    blk.farInFocusPlane  = packScriptFloat(std::max(nearInFocus + 0.05f, farInFocus));
    blk.nearOutOfFocus   = packScriptFloat(std::max(0.01f, nearOutOfFocus));
    blk.farOutOfFocus    = packScriptFloat(std::max(farInFocus + 0.10f, farOutOfFocus));
    blk.dofStrength      = packScriptFloat(std::clamp(strength, 0.0f, 1.0f));
    blk.shallowMode      = shallowMode ? 1ull : 0ull;
    __try {
        vh::invoke<void>(nid::_SET_CAM_DOF_PARAMS, cam, reinterpret_cast<Any>(&blk));
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        s_faulted = true;
        return false;
    }
}
// Deletes & nulls the custom DoF block at cam +0x280 (verified GTA VI 1.0.2.1 CAMERA::_CLEAR_CAM_DOF_PARAMS).
inline bool clearCamDofParamsSafe(Cam cam) {
    static bool s_faulted = false;
    if (s_faulted || cam <= 0 || !nativeExists(nid::_CLEAR_CAM_DOF_PARAMS)) return false;
    __try {
        vh::invoke<void>(nid::_CLEAR_CAM_DOF_PARAMS, cam);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        s_faulted = true;
        return false;
    }
}

// ---- Studio Lighting, Clock & Interior Detection ----
inline bool drawLightWithRange(Vector3 pos, int r, int g, int b, float range, float intensity) {
    if (!nativeExists(nid::DRAW_LIGHT_WITH_RANGE)) return false;
    if (!std::isfinite(pos.x + pos.y + pos.z + range + intensity)) return false;
    if (intensity <= 0.001f || range <= 0.05f) return false;
    vh::invoke<void>(nid::DRAW_LIGHT_WITH_RANGE,
                     pos,
                     std::clamp(r, 0, 255),
                     std::clamp(g, 0, 255),
                     std::clamp(b, 0, 255),
                     std::clamp(range, 0.1f, 35.0f),
                     std::clamp(intensity, 0.0f, 25.0f));
    return true;
}
inline bool getClockTimeSafe(int& outHour, int& outMinute) {
    outHour   = 12;
    outMinute = 0;
    if (!nativeExists(nid::GET_CLOCK_HOURS)) return false;
    __try {
        outHour = std::clamp(vh::invoke<int>(nid::GET_CLOCK_HOURS), 0, 23);
        if (nativeExists(nid::GET_CLOCK_MINUTES)) {
            outMinute = std::clamp(vh::invoke<int>(nid::GET_CLOCK_MINUTES), 0, 59);
        }
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
inline bool isEntityOrCoordsInterior(Entity e, Vector3 pos, bool& outOutsideCollision) {
    outOutsideCollision = true;
    bool inInterior = false;
    __try {
        if (e.valid() && nativeExists(nid::GET_INTERIOR_FROM_ENTITY)) {
            if (vh::invoke<int>(nid::GET_INTERIOR_FROM_ENTITY, e) != 0) {
                inInterior = true;
            }
        }
        if (!inInterior && nativeExists(nid::GET_INTERIOR_AT_COORDS)) {
            if (vh::invoke<int>(nid::GET_INTERIOR_AT_COORDS, pos) != 0) {
                inInterior = true;
            }
        }
        if (nativeExists(nid::IS_COLLISION_MARKED_OUTSIDE)) {
            outOutsideCollision = (vh::invoke<BOOL>(nid::IS_COLLISION_MARKED_OUTSIDE, pos) != FALSE);
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return inInterior;
    }
    return inInterior;
}

inline void forcePedUnarmed(Ped ped) {
    if (!ped.valid() || !nativeExists(nid::SET_CURRENT_PED_WEAPON)) return;
    bool needSwitch = true;
    if (nativeExists(nid::GET_CURRENT_PED_WEAPON)) {
        alignas(16) Hash curWeapon = 0;
        const BOOL ok = vh::invoke<BOOL>(nid::GET_CURRENT_PED_WEAPON, ped,
                                         reinterpret_cast<Any>(&curWeapon), 0, FALSE);
        if (ok != FALSE && curWeapon == nid::kUnarmedWeaponHash) {
            needSwitch = false;
        }
    }
    if (needSwitch) {
        vh::invoke<void>(nid::SET_CURRENT_PED_WEAPON, ped,
                         static_cast<Hash>(nid::kUnarmedWeaponHash),
                         TRUE, 0, FALSE, FALSE, 4);
    }
}

inline void hidePedWeaponForCutscene(Ped ped, bool hide) {
    if (!ped.valid() || !nativeExists(nid::HIDE_PED_WEAPON_FOR_SCRIPTED_CUTSCENE)) return;
    vh::invoke<void>(nid::HIDE_PED_WEAPON_FOR_SCRIPTED_CUTSCENE, ped, hide ? 1 : 0);
}

// ---- Screen Fade ----
inline void initiateScreenFadeOut(int fadeId, int durationMs, int r = 0, int g = 0, int b = 0,
                                  bool flagA = false, int flagB = 0, int fadeType = 21) {
    vh::invoke<void>(nid::_INITIATE_SCREEN_FADE_OUT, fadeId, durationMs, r, g, b,
                     flagA ? TRUE : FALSE, flagB, fadeType);
}
inline void revokeScreenFadeOut(Hash fadeId, int durationMs, int fadeType = 21) {
    vh::invoke<void>(nid::_REVOKE_SCREEN_FADE_OUT, fadeId, durationMs, fadeType);
}
inline bool isScreenFadedOut()  { return vh::invoke<BOOL>(nid::IS_SCREEN_FADED_OUT) != FALSE; }
inline bool isScreenFadingIn()  { return vh::invoke<BOOL>(nid::IS_SCREEN_FADING_IN) != FALSE; }
inline bool isScreenFadingOut() { return vh::invoke<BOOL>(nid::IS_SCREEN_FADING_OUT) != FALSE; }

// ---- Raycast, Model Bounds & Ground ----
inline int startSyncLosProbe(Vector3 from, Vector3 to, int flags, Entity ignore = {}, int p4 = 7) {
    return vh::invoke<int>(nid::START_EXPENSIVE_SYNCHRONOUS_SHAPE_TEST_LOS_PROBE, from, to, flags, ignore, p4);
}
inline Hash getShapeTestResult(int handle, bool& hitOut, Vector3& endCoordsOut,
                               Vector3& surfaceNormalOut, Entity& hitEntityOut, bool p5 = false) {
    alignas(16) BOOL hit = FALSE;
    alignas(16) Vector3 endPos{};
    alignas(16) Vector3 normal{};
    alignas(16) Entity ent{};
    const Hash status = vh::invoke<Hash>(nid::GET_SHAPE_TEST_RESULT, handle,
                                         reinterpret_cast<Any>(&hit),
                                         reinterpret_cast<Any>(&endPos),
                                         reinterpret_cast<Any>(&normal),
                                         reinterpret_cast<Any>(&ent),
                                         p5 ? TRUE : FALSE);
    hitOut = (hit != FALSE);
    endCoordsOut = endPos;
    surfaceNormalOut = normal;
    hitEntityOut = ent;
    return status;
}

// CRITICAL: GET_MODEL_DIMENSIONS uses vmovaps inside a game lock — buffers MUST be 16-byte aligned!
inline bool getModelDimensions(uint64_t modelKey, Vector3& minOut, Vector3& maxOut) {
    if (!modelKey || !nativeExists(nid::GET_MODEL_DIMENSIONS)) return false;
    alignas(16) Vector3 lo{};
    alignas(16) Vector3 hi{};
    vh::invoke<void>(nid::GET_MODEL_DIMENSIONS, modelKey,
                     reinterpret_cast<Any>(&lo), reinterpret_cast<Any>(&hi));
    minOut = lo;
    maxOut = hi;
    return std::isfinite(lo.x + lo.y + lo.z + hi.x + hi.y + hi.z);
}

inline bool getGroundZAndNormal(Vector3 probe, float& outZ, Vector3* outNormal = nullptr) {
    if (!nativeExists(nid::GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD)) return false;
    alignas(16) float zBuf[4] = {};
    alignas(16) Vector3 norm{};
    const BOOL ok = vh::invoke<BOOL>(nid::GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD, probe,
                                     reinterpret_cast<Any>(zBuf), reinterpret_cast<Any>(&norm));
    if (ok == FALSE || !std::isfinite(zBuf[0])) return false;
    outZ = zBuf[0];
    if (outNormal) *outNormal = norm;
    return true;
}

// ---- MetaPed & Facial Mood ----
inline bool wearMetaPedPiece(Ped ped, uint64_t itemKeyLo, uint32_t itemKeyHi, bool modeFlag = false) {
    if (!ped.valid()) return false;
    return vh::invoke<BOOL>(nid::WEAR_METAPED_PIECE, ped, itemKeyLo,
                            static_cast<int>(itemKeyHi), modeFlag ? TRUE : FALSE) != FALSE;
}
inline bool takeOffMetaPedItem(Ped ped, uint32_t hash) {
    if (!ped.valid() || !hash || !nativeExists(nid::TAKE_OFF_METAPED_ITEM)) return false;
    vh::invoke<void>(nid::TAKE_OFF_METAPED_ITEM, ped, hash);
    return true;
}
inline uint32_t getItemSlotKitForPed(Ped ped, uint32_t kitHash) {
    if (!ped.valid() || !kitHash || !nativeExists(nid::_GET_ITEMSLOT_KIT_FOR_PED)) return 0u;
    return static_cast<uint32_t>(vh::invoke<int>(nid::_GET_ITEMSLOT_KIT_FOR_PED, ped, static_cast<int>(kitHash)));
}
inline bool isPedReadyToRender(Ped ped) {
    if (!ped.valid()) return false;
    if (!nativeExists(nid::IS_PED_READY_TO_RENDER)) return true;
    return vh::invoke<BOOL>(nid::IS_PED_READY_TO_RENDER, ped) != FALSE;
}
inline void setPlayerFacialMood(Ped ped, uint32_t moodHash, int priority = 5) {
    if (ped.valid() && nativeExists(nid::_SET_PLAYER_FACIAL_MOOD)) {
        vh::invoke<void>(nid::_SET_PLAYER_FACIAL_MOOD, ped, static_cast<int>(moodHash), priority);
    }
}
inline void clearPlayerFacialMood(Ped ped) {
    if (ped.valid() && nativeExists(nid::_CLEAR_PLAYER_FACIAL_MOOD)) {
        vh::invoke<void>(nid::_CLEAR_PLAYER_FACIAL_MOOD, ped);
    }
}
inline void clearFacialIdleAnimOverride(Ped ped) {
    if (ped.valid() && nativeExists(nid::CLEAR_FACIAL_IDLE_ANIM_OVERRIDE)) {
        vh::invoke<void>(nid::CLEAR_FACIAL_IDLE_ANIM_OVERRIDE, ped);
    }
}
inline void playFacialAnim(Ped ped, uint32_t clipHash, uint32_t dictHash = 0) {
    if (ped.valid() && nativeExists(nid::PLAY_FACIAL_ANIM)) {
        vh::invoke<void>(nid::PLAY_FACIAL_ANIM, ped, static_cast<int>(clipHash), static_cast<int>(dictHash));
    }
}

// ---- Ped dirt / blood ("noDirt" option & manual Clean/Wash Actors; script fiber only) ----
// Deliberately NOT used: CLEAR_PED_DECORATIONS (would strip tattoos/makeup).
// `_RESET_PERSCHAR_DIRT` only removes `peddirt` zone decals and `peddirt` collection items (verified via
// _ref/vi-natives: never touches clothing, anatomy, or `slotid_tattoo` MetaPed items).
inline bool clearPedEnvDirt(Ped ped) {
    if (!ped.valid() || !nativeExists(nid::CLEAR_PED_ENV_DIRT)) return false;
    vh::invoke<void>(nid::CLEAR_PED_ENV_DIRT, ped);
    return true;
}
inline bool clearPedBloodDamage(Ped ped) {
    if (!ped.valid() || !nativeExists(nid::CLEAR_PED_BLOOD_DAMAGE)) return false;
    vh::invoke<void>(nid::CLEAR_PED_BLOOD_DAMAGE, ped);
    return true;
}
inline bool hasPerscharDirtNatives() {
    return nativeExists(nid::_GET_PERSCHAR_INDEX_FROM_PED_INDEX) &&
           nativeExists(nid::_IS_PERSISTENT_CHARACTER_VALID) &&
           nativeExists(nid::_GET_PERSCHAR_INFO_HASH) &&
           (nativeExists(nid::_RESET_PERSCHAR_DIRT) || nativeExists(nid::_SET_PERSCHAR_DIRT_INTENSITY));
}
inline bool washPedDirtAndDecals(Ped ped, bool resetPerschar) {
    if (!ped.valid()) return false;
    bool any = false;
    any |= clearPedEnvDirt(ped);
    any |= clearPedBloodDamage(ped);
    constexpr int kZoneWholeBody = 17;
    constexpr int kDecalHashAll  = 0x45835226;  // joaat("All")
    if (nativeExists(nid::CLEAR_PED_BLOOD_DAMAGE_BY_ZONE)) {
        vh::invoke<void>(nid::CLEAR_PED_BLOOD_DAMAGE_BY_ZONE, ped, kZoneWholeBody);
        any = true;
    }
    if (nativeExists(nid::CLEAR_PED_DAMAGE_DECAL_BY_ZONE_ALL)) {
        vh::invoke<void>(nid::CLEAR_PED_DAMAGE_DECAL_BY_ZONE_ALL, ped, kZoneWholeBody, kDecalHashAll);
        any = true;
    }
    if (nativeExists(nid::_CLEAR_PED_WEAR_DECALS_BY_ZONE)) {
        vh::invoke<void>(nid::_CLEAR_PED_WEAR_DECALS_BY_ZONE, ped, kZoneWholeBody);
        any = true;
    }
    if (nativeExists(nid::_CLEAR_PED_OVERLAY_DAMAGE_BY_ZONE)) {
        vh::invoke<void>(nid::_CLEAR_PED_OVERLAY_DAMAGE_BY_ZONE, ped, kZoneWholeBody);
        any = true;
    }
    if (nativeExists(nid::_SET_OUTFIT_DIRT_LEVEL)) {
        vh::invoke<void>(nid::_SET_OUTFIT_DIRT_LEVEL, ped, 0.0f);
        any = true;
    }
    if (resetPerschar &&
        nativeExists(nid::_GET_PERSCHAR_INDEX_FROM_PED_INDEX) &&
        nativeExists(nid::_IS_PERSISTENT_CHARACTER_VALID) &&
        nativeExists(nid::_GET_PERSCHAR_INFO_HASH)) {
        const Entity pc = vh::invoke<Entity>(nid::_GET_PERSCHAR_INDEX_FROM_PED_INDEX, ped);
        if (pc.valid() && vh::invoke<int>(nid::_IS_PERSISTENT_CHARACTER_VALID, pc) != 0) {
            const int infoHash = vh::invoke<int>(nid::_GET_PERSCHAR_INFO_HASH, pc);
            if (infoHash != 0) {
                if (nativeExists(nid::_SET_PERSCHAR_DIRT_INTENSITY)) {
                    vh::invoke<void>(nid::_SET_PERSCHAR_DIRT_INTENSITY, infoHash, 0.0f);
                    any = true;
                }
                if (nativeExists(nid::_RESET_PERSCHAR_DIRT)) {
                    vh::invoke<void>(nid::_RESET_PERSCHAR_DIRT, infoHash);
                    any = true;
                }
            }
        }
    }
    return any;
}
// Returns -1.0f when the native is missing or the value is not finite.
inline float getPedDirtLevel(Ped ped) {
    if (!ped.valid() || !nativeExists(nid::_GET_PED_DIRT_LEVEL)) return -1.0f;
    const float v = vh::invoke<float>(nid::_GET_PED_DIRT_LEVEL, ped);
    return std::isfinite(v) ? v : -1.0f;
}

// ---- Physiology: Sweat, Wetness, Water, PTFX, Decals & Blush (script fiber only) ----
// Each wrapper probes verified candidate hashes lazily once and is 100% no-op when absent.
namespace phys_nat_detail {
inline uint64_t resolveOne(uint64_t primary, uint64_t fallback = 0ull) {
    if (primary && nativeExists(primary)) return primary;
    if (fallback && nativeExists(fallback)) return fallback;
    return 0ull;
}
}  // namespace phys_nat_detail

struct PhysiologyNativeSupport {
    bool sweat     = false;
    bool wetness   = false;
    bool water     = false;
    bool ptfx      = false;
    bool pedDecal  = false;
    bool worldDecal = false;
    bool blush     = false;
};

inline PhysiologyNativeSupport queryPhysiologyNativeSupport() {
    PhysiologyNativeSupport s{};
    s.sweat      = phys_nat_detail::resolveOne(nid::SET_PED_SWEAT_VI, nid::SET_PED_SWEAT_V) != 0ull;
    s.wetness    = phys_nat_detail::resolveOne(nid::SET_PED_WETNESS_HEIGHT_VI, nid::SET_PED_WETNESS_HEIGHT_V) != 0ull;
    s.water      = phys_nat_detail::resolveOne(nid::IS_ENTITY_IN_WATER_VI, nid::IS_ENTITY_IN_WATER_RDR) != 0ull;
    s.ptfx       = phys_nat_detail::resolveOne(nid::START_PTFX_NON_LOOPED_AT_COORD_VI, nid::START_PTFX_NON_LOOPED_AT_COORD_RDR) != 0ull;
    s.pedDecal   = phys_nat_detail::resolveOne(nid::APPLY_PED_DAMAGE_DECAL_VI) != 0ull;
    s.worldDecal = phys_nat_detail::resolveOne(nid::ADD_DECAL_VI) != 0ull;
    s.blush      = phys_nat_detail::resolveOne(nid::SET_PED_HEAD_OVERLAY_VI) != 0ull;
    return s;
}

// GTA VI 1.0.2.1 SET_PED_SWEAT uses 0.0..1.0 (NOT GTA V's 0..100; values >1 overdrive RAGE9's water-drip sheet!).
inline bool setPedSweat(Ped ped, float sweat0to1) {
    if (!ped.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::SET_PED_SWEAT_VI, nid::SET_PED_SWEAT_V);
    if (!h) return false;
    vh::invoke<void>(h, ped, std::clamp(sweat0to1, 0.0f, 1.0f));
    return true;
}

inline bool clearPedSweat(Ped ped) {
    if (!ped.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::CLEAR_PED_SWEAT_VI);
    if (h) {
        vh::invoke<void>(h, ped);
        return true;
    }
    return setPedSweat(ped, 0.0f);
}

inline bool setPedWetnessHeight(Ped ped, float height) {
    if (!ped.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::SET_PED_WETNESS_HEIGHT_VI, nid::SET_PED_WETNESS_HEIGHT_V);
    if (!h) return false;
    vh::invoke<void>(h, ped, std::clamp(height, -2.0f, 2.0f));
    return true;
}

inline bool setPedWetnessEnabledThisFrame(Ped ped) {
    if (!ped.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::SET_PED_WETNESS_THIS_FRAME_VI, nid::SET_PED_WETNESS_THIS_FRAME_V);
    if (!h) return false;
    vh::invoke<void>(h, ped);
    return true;
}

inline bool clearPedWetness(Ped ped) {
    if (!ped.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::CLEAR_PED_WETNESS_VI, nid::CLEAR_PED_WETNESS_V);
    if (!h) return false;
    vh::invoke<void>(h, ped);
    return true;
}

inline bool isEntityInWater(Entity e) {
    if (!e.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::IS_ENTITY_IN_WATER_VI, nid::IS_ENTITY_IN_WATER_RDR);
    if (!h) return false;
    return vh::invoke<BOOL>(h, e) != FALSE;
}

inline bool requestNamedPtfxAssetHash(uint32_t assetHash) {
    if (!assetHash) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::REQUEST_NAMED_PTFX_ASSET_VI, nid::REQUEST_NAMED_PTFX_ASSET_RDR);
    if (!h) return false;
    vh::invoke<void>(h, static_cast<Hash>(assetHash));
    return true;
}

inline bool requestNamedPtfxAsset(const char* asset) {
    if (!asset || !*asset) return false;
    return requestNamedPtfxAssetHash(joaat(asset));
}

inline bool hasNamedPtfxAssetLoadedHash(uint32_t assetHash) {
    if (!assetHash) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::HAS_NAMED_PTFX_ASSET_LOADED_VI);
    if (!h) return false;
    return vh::invoke<BOOL>(h, static_cast<Hash>(assetHash)) != FALSE;
}

inline bool hasNamedPtfxAssetLoaded(const char* asset) {
    if (!asset || !*asset) return false;
    return hasNamedPtfxAssetLoadedHash(joaat(asset));
}

inline bool useParticleFxAssetHash(uint32_t assetHash) {
    if (!assetHash) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::USE_PARTICLE_FX_ASSET_VI);
    if (!h) return false;
    vh::invoke<void>(h, static_cast<int>(assetHash));
    return true;
}

inline bool useParticleFxAsset(const char* asset) {
    if (!asset || !*asset) return false;
    return useParticleFxAssetHash(joaat(asset));
}

inline bool setPedWetnessAmount(Ped ped, float amount) {
    if (!ped.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::SET_PED_WETNESS_AMOUNT_VI);
    if (!h) return false;
    vh::invoke<void>(h, ped, std::clamp(amount, 0.0f, 1.5f));
    return true;
}

inline bool startPedWetnessEffect(Ped ped) {
    if (!ped.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::START_PED_WETNESS_EFFECT_VI);
    if (!h) return false;
    vh::invoke<void>(h, ped);
    return true;
}

inline float getPedWetnessLevel(Ped ped) {
    if (!ped.valid()) return 0.0f;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::GET_PED_WETNESS_LEVEL_VI);
    if (!h) return 0.0f;
    const float v = vh::invoke<float>(h, ped);
    return (v >= 0.0f && v <= 5.0f) ? v : 0.0f;
}

inline float getPedWetnessAmount(Ped ped) {
    if (!ped.valid()) return 0.0f;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::GET_PED_WETNESS_AMOUNT_VI);
    if (!h) return 0.0f;
    const float v = vh::invoke<float>(h, ped);
    return (v >= 0.0f && v <= 5.0f) ? v : 0.0f;
}

inline float getRainLevel() {
    static const uint64_t h = phys_nat_detail::resolveOne(nid::GET_RAIN_LEVEL_VI);
    if (!h) return 0.0f;
    const float v = vh::invoke<float>(h);
    return (v >= 0.0f && v <= 5.0f) ? v : 0.0f;
}

inline bool isPedUsingAnyScenario(Ped ped, bool includePropScenarios = false) {
    if (!ped.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::IS_PED_USING_ANY_SCENARIO_VI);
    if (!h) return false;
    return vh::invoke<BOOL>(h, ped, includePropScenarios ? TRUE : FALSE) != FALSE;
}

inline uint32_t getPedScenarioTypeHash(Ped ped) {
    if (!ped.valid()) return 0u;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::GET_SCENARIO_TYPE_OF_POINT_PED_IS_USING_VI);
    if (!h) return 0u;
    const uint32_t v = static_cast<uint32_t>(vh::invoke<int>(h, ped));
    return (v == 0x6C8555B7u) ? 0u : v;  // ignore INVALID sentinel hash
}

inline bool isEntityPlayingAnimScene(Entity e, int kinds = 31) {
    if (!e.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::IS_ENTITY_PLAYING_ANIM_SCENE_VI);
    if (!h) return false;
    const Entity emptyScene{};
    return vh::invoke<BOOL>(h, e, kinds, emptyScene) != FALSE;
}

inline bool isEntityInAnyScriptedScene(Entity e) {
    if (!e.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::ENTITY_IS_IN_ANY_SCRIPTED_SCENE_VI);
    if (!h) return false;
    return vh::invoke<BOOL>(h, e) != FALSE;
}

inline bool isPedInScriptedAction(Ped ped) {
    if (!ped.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::IS_IN_SCRIPTED_ACTION_VI);
    if (!h) return false;
    return vh::invoke<BOOL>(h, ped) != FALSE;
}

inline int getPedDamageCleanliness(Ped ped) {
    if (!ped.valid()) return -1;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::GET_PED_DAMAGE_CLEANLINESS_VI);
    if (!h) return -1;
    const int v = vh::invoke<int>(h, ped);
    return (v >= 0 && v <= 16) ? v : -1;
}

inline const char* safeInvokePromptTextSeh(uint64_t h) {
#if defined(_MSC_VER)
    __try {
        const char* s = vh::invoke<const char*>(h);
        if (!s || !*s) return nullptr;
        return s;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
#else
    (void)h;
    return nullptr;
#endif
}

inline const char* getActiveUiPromptText() {
    static const uint64_t h = phys_nat_detail::resolveOne(nid::UI_PROMPT_GET_ACTIVE_PROMPT_TEXT_VI);
    if (!h) return nullptr;
    return safeInvokePromptTextSeh(h);
}

// ---- Native GTA VI HUD::_UI_PROMPT_* Wrappers (scriptMain fiber only) ----
inline bool uiPromptSupported() {
    return nativeExists(nid::UI_PROMPT_REGISTER_BEGIN_VI) &&
           nativeExists(nid::UI_PROMPT_SET_CONTROL_ACTION_VI) &&
           nativeExists(nid::UI_PROMPT_SET_TEXT_VI) &&
           nativeExists(nid::UI_PROMPT_END_REGISTRATION_VI) &&
           nativeExists(nid::UI_PROMPT_SET_ENABLED_VI) &&
           nativeExists(nid::UI_PROMPT_SET_VISIBLE_VI) &&
           nativeExists(nid::UI_PROMPT_IS_JUST_PRESSED_VI) &&
           nativeExists(nid::UI_PROMPT_IS_VALID_VI) &&
           nativeExists(nid::UI_PROMPT_DELETE_VI);
}

inline int uiPromptRegisterBegin() {
    if (!nativeExists(nid::UI_PROMPT_REGISTER_BEGIN_VI)) return 0;
    __try {
        return vh::invoke<int>(nid::UI_PROMPT_REGISTER_BEGIN_VI);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
}

inline int uiPromptSetControlAction(int prompt, uint32_t controlHash) {
    if (prompt == 0 || !nativeExists(nid::UI_PROMPT_SET_CONTROL_ACTION_VI)) return 4;
    __try {
        return vh::invoke<int>(nid::UI_PROMPT_SET_CONTROL_ACTION_VI, prompt, static_cast<Hash>(controlHash));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 4;
    }
}

inline void uiPromptSetText(int prompt, uint32_t textHash) {
    if (prompt == 0 || !nativeExists(nid::UI_PROMPT_SET_TEXT_VI)) return;
    __try {
        vh::invoke<void>(nid::UI_PROMPT_SET_TEXT_VI, prompt, static_cast<Hash>(textHash));
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

inline void uiPromptSetStandardMode(int prompt, bool releaseMode) {
    if (prompt == 0 || !nativeExists(nid::UI_PROMPT_SET_STANDARD_MODE_VI)) return;
    __try {
        vh::invoke<void>(nid::UI_PROMPT_SET_STANDARD_MODE_VI, prompt, releaseMode ? 1 : 0);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

inline void uiPromptSetPriority(int prompt, int priorityIdx) {
    if (prompt == 0 || !nativeExists(nid::UI_PROMPT_SET_PRIORITY_VI)) return;
    __try {
        vh::invoke<void>(nid::UI_PROMPT_SET_PRIORITY_VI, prompt, priorityIdx);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

inline void uiPromptSetType(int prompt, int promptType) {
    if (prompt == 0 || !nativeExists(nid::UI_PROMPT_SET_TYPE_VI)) return;
    __try {
        vh::invoke<void>(nid::UI_PROMPT_SET_TYPE_VI, prompt, promptType);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

inline void uiPromptSetAttribute(int prompt, int attr, bool value) {
    if (prompt == 0 || !nativeExists(nid::UI_PROMPT_SET_ATTRIBUTE_VI)) return;
    __try {
        vh::invoke<void>(nid::UI_PROMPT_SET_ATTRIBUTE_VI, prompt, attr, value ? TRUE : FALSE);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

inline void uiPromptEndRegistration(int prompt) {
    if (prompt == 0 || !nativeExists(nid::UI_PROMPT_END_REGISTRATION_VI)) return;
    __try {
        vh::invoke<void>(nid::UI_PROMPT_END_REGISTRATION_VI, prompt);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

inline void uiPromptSetEnabled(int prompt, bool enabled) {
    if (prompt == 0 || !nativeExists(nid::UI_PROMPT_SET_ENABLED_VI)) return;
    __try {
        vh::invoke<void>(nid::UI_PROMPT_SET_ENABLED_VI, prompt, enabled ? TRUE : FALSE);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

inline void uiPromptSetVisible(int prompt, bool visible) {
    if (prompt == 0 || !nativeExists(nid::UI_PROMPT_SET_VISIBLE_VI)) return;
    __try {
        vh::invoke<void>(nid::UI_PROMPT_SET_VISIBLE_VI, prompt, visible ? TRUE : FALSE);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

inline bool uiPromptIsJustPressed(int prompt) {
    if (prompt == 0 || !nativeExists(nid::UI_PROMPT_IS_JUST_PRESSED_VI)) return false;
    __try {
        return vh::invoke<BOOL>(nid::UI_PROMPT_IS_JUST_PRESSED_VI, prompt) != FALSE;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

inline bool uiPromptIsPressed(int prompt) {
    if (prompt == 0 || !nativeExists(nid::UI_PROMPT_IS_PRESSED_VI)) return false;
    __try {
        return vh::invoke<BOOL>(nid::UI_PROMPT_IS_PRESSED_VI, prompt) != FALSE;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

inline bool uiPromptIsValid(int prompt) {
    if (prompt == 0 || !nativeExists(nid::UI_PROMPT_IS_VALID_VI)) return false;
    __try {
        return vh::invoke<BOOL>(nid::UI_PROMPT_IS_VALID_VI, prompt) != FALSE;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

inline void enableControlActionHash(int padIndex, uint32_t controlHash, bool enableRelated = true) {
    if (!nativeExists(nid::ENABLE_CONTROL_ACTION_VI)) return;
    __try {
        vh::invoke<void>(nid::ENABLE_CONTROL_ACTION_VI, padIndex, static_cast<Hash>(controlHash), enableRelated ? TRUE : FALSE);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

inline bool isControlJustPressedHash(int padIndex, uint32_t controlHash) {
    if (!nativeExists(nid::IS_CONTROL_JUST_PRESSED_VI)) return false;
    __try {
        return vh::invoke<BOOL>(nid::IS_CONTROL_JUST_PRESSED_VI, padIndex, static_cast<Hash>(controlHash)) != FALSE;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

inline bool isControlPressedHash(int padIndex, uint32_t controlHash) {
    if (!nativeExists(nid::IS_CONTROL_PRESSED_VI)) return false;
    __try {
        return vh::invoke<BOOL>(nid::IS_CONTROL_PRESSED_VI, padIndex, static_cast<Hash>(controlHash)) != FALSE;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

inline float getControlUnboundNormalHash(int padIndex, uint32_t controlHash) {
    if (!nativeExists(nid::GET_CONTROL_UNBOUND_NORMAL_VI)) return 0.0f;
    __try {
        return vh::invoke<float>(nid::GET_CONTROL_UNBOUND_NORMAL_VI, padIndex, static_cast<Hash>(controlHash));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0.0f;
    }
}

inline void uiPromptDelete(int prompt) {
    if (prompt == 0 || !nativeExists(nid::UI_PROMPT_DELETE_VI)) return;
    __try {
        vh::invoke<void>(nid::UI_PROMPT_DELETE_VI, prompt);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

inline bool isPlayerInteractiveFocusing() {
    if (!nativeExists(nid::IS_PLAYER_INTERACTIVE_FOCUSING_VI)) return false;
    __try {
        return vh::invoke<BOOL>(nid::IS_PLAYER_INTERACTIVE_FOCUSING_VI, 0) != FALSE;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

inline bool getPlayerInteractionTargetEntity(Entity& outEnt, bool p2 = false, bool p3 = false) {
    outEnt = Entity{};
    static const uint64_t h = phys_nat_detail::resolveOne(nid::GET_PLAYER_INTERACTION_TARGET_ENTITY_VI);
    if (!h) return false;
    Entity tmp{};
    const BOOL ok = vh::invoke<BOOL>(h, 0, &tmp, p2 ? TRUE : FALSE, p3 ? TRUE : FALSE);
    if (ok && tmp.valid()) {
        outEnt = tmp;
        return true;
    }
    return false;
}

inline bool getPlayerTargetEntity(Entity& outEnt) {
    outEnt = Entity{};
    static const uint64_t h = phys_nat_detail::resolveOne(nid::GET_PLAYER_TARGET_ENTITY_VI);
    if (!h) return false;
    Entity tmp{};
    const BOOL ok = vh::invoke<BOOL>(h, 0, &tmp);
    if (ok && tmp.valid()) {
        outEnt = tmp;
        return true;
    }
    return false;
}

inline void setParticleFxNonLoopedColour(float r, float g, float b) {
    static const uint64_t h = phys_nat_detail::resolveOne(nid::SET_PTFX_NON_LOOPED_COLOUR_VI);
    if (!h) return;
    vh::invoke<void>(h, std::clamp(r, 0.0f, 1.0f), std::clamp(g, 0.0f, 1.0f), std::clamp(b, 0.0f, 1.0f));
}

inline void setParticleFxNonLoopedAlpha(float alpha) {
    static const uint64_t h = phys_nat_detail::resolveOne(nid::SET_PTFX_NON_LOOPED_ALPHA_VI);
    if (!h) return;
    vh::invoke<void>(h, std::clamp(alpha, 0.0f, 1.0f));
}

inline int startParticleFxLoopedAtCoord(const char* fxName, Vector3 pos, Vector3 rotDeg, float scale,
                                        bool xAxis = false, bool yAxis = false, bool zAxis = false) {
    if (!fxName || !*fxName) return 0;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::START_PTFX_LOOPED_AT_COORD_VI);
    if (!h) return 0;
    return vh::invoke<int>(h, static_cast<int>(joaat(fxName)), pos, rotDeg,
                           std::clamp(scale, 0.02f, 4.0f),
                           xAxis ? TRUE : FALSE, yAxis ? TRUE : FALSE, zAxis ? TRUE : FALSE,
                           FALSE, 0);
}

inline void stopParticleFxLooped(int handle) {
    if (handle <= 0) return;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::STOP_PTFX_LOOPED_VI);
    if (!h) return;
    vh::invoke<void>(h, handle, FALSE);
}

inline void setParticleFxLoopedColour(int handle, float r, float g, float b) {
    if (handle <= 0) return;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::SET_PTFX_LOOPED_COLOUR_VI);
    if (!h) return;
    vh::invoke<void>(h, handle, std::clamp(r, 0.0f, 1.0f), std::clamp(g, 0.0f, 1.0f), std::clamp(b, 0.0f, 1.0f), FALSE);
}

inline void setParticleFxLoopedAlpha(int handle, float alpha) {
    if (handle <= 0) return;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::SET_PTFX_LOOPED_ALPHA_VI);
    if (!h) return;
    vh::invoke<void>(h, handle, std::clamp(alpha, 0.0f, 1.0f));
}

inline int getEntityBoneIndexByName(Entity e, const char* boneName) {
    if (!e.valid() || !boneName || !*boneName) return -1;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::GET_ENTITY_BONE_INDEX_BY_NAME_VI);
    if (!h) return -1;
    return vh::invoke<int>(h, e, static_cast<int>(joaat(boneName)));
}

inline int startParticleFxLoopedOnEntityBone(const char* fxName, Entity entity, int boneIndex,
                                             Vector3 offset, Vector3 rotDeg, float scale,
                                             bool xAxis = false, bool yAxis = false, bool zAxis = false) {
    if (!fxName || !*fxName || !entity.valid() || boneIndex < 0) return 0;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::START_PTFX_LOOPED_ON_ENTITY_BONE_VI);
    if (!h) return 0;
    // GTA VI _START_PTFX_LOOPED_ON_ENTITY_BONE (14 cells -> handle):
    // (int effectHash, Entity entity, int boneIdx, Vector3 offset, Vector3 rot, float scale, BOOL x, BOOL y, BOOL z, BOOL p9, int p10)
    return vh::invoke<int>(h, static_cast<int>(joaat(fxName)), entity, boneIndex, offset, rotDeg,
                           std::clamp(scale, 0.02f, 4.0f),
                           xAxis ? TRUE : FALSE, yAxis ? TRUE : FALSE, zAxis ? TRUE : FALSE,
                           FALSE, 0);
}

inline bool startParticleFxNonLoopedOnEntityBone(const char* fxName, Entity entity, int boneIndex,
                                                 Vector3 offset, Vector3 rotDeg, float scale,
                                                 bool xAxis = false, bool yAxis = false, bool zAxis = false) {
    if (!fxName || !*fxName || !entity.valid() || boneIndex < 0) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::START_PTFX_NON_LOOPED_ON_BONE_VI);
    if (!h) return false;
    return vh::invoke<BOOL>(h, static_cast<Hash>(joaat(fxName)), entity, boneIndex, offset, rotDeg,
                            std::clamp(scale, 0.02f, 4.0f),
                            xAxis ? TRUE : FALSE, yAxis ? TRUE : FALSE, zAxis ? TRUE : FALSE,
                            FALSE, 0) != FALSE;
}

inline bool startParticleFxNonLoopedAtCoord(const char* fxName, Vector3 pos, Vector3 rotDeg, float scale,
                                            bool xAxis = false, bool yAxis = false, bool zAxis = false) {
    if (!fxName || !*fxName) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::START_PTFX_NON_LOOPED_AT_COORD_VI,
                                                          nid::START_PTFX_NON_LOOPED_AT_COORD_RDR);
    if (!h) return false;
    // GTA VI _TRIGGER_PARTICLE_FX_NON_LOOPED_AT_COORD (11 cells):
    // (int effectNameHash, Vector3 coords, Vector3 rot, float scale, BOOL xAxis, BOOL yAxis, BOOL zAxis, BOOL p7, int p8)
    vh::invoke<int>(h, static_cast<int>(joaat(fxName)), pos, rotDeg,
                    std::clamp(scale, 0.02f, 3.0f),
                    xAxis ? TRUE : FALSE, yAxis ? TRUE : FALSE, zAxis ? TRUE : FALSE,
                    FALSE, 0);
    return true;
}

inline int addWorldDecal(int decalType, Vector3 pos, Vector3 dir, Vector3 /*side*/,
                         float width, float height, float r, float g, float b, float alpha,
                         float timeoutSec) {
    static const uint64_t h = phys_nat_detail::resolveOne(nid::ADD_DECAL_VI);
    if (!h) return 0;
    // GTA VI ADD_DECAL (20 cells):
    // (int p0, Vector3 p1, Entity p2, Vector3 p3, float p4..p11, BOOL p12..p16)
    const Entity noEnt{};
    return vh::invoke<int>(h, decalType, pos, noEnt, dir,
                           width, height, r, g, b, alpha, timeoutSec, 0.0f,
                           FALSE, FALSE, TRUE, FALSE, FALSE);
}

inline void removeWorldDecal(int decalHandle) {
    if (decalHandle <= 0) return;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::REMOVE_DECAL_VI);
    if (!h) return;
    vh::invoke<void>(h, decalHandle);
}

inline bool applyPedDamageDecal(Ped ped, int zone, float xOff, float yOff, float rotDeg,
                                float scale, float alpha, int variation, bool fadeIn,
                                const char* decalName) {
    if (!ped.valid() || !decalName || !*decalName) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::APPLY_PED_DAMAGE_DECAL_VI);
    if (!h) return false;
    vh::invoke<void>(h, ped, zone, xOff, yOff, rotDeg, scale, alpha, variation,
                     fadeIn ? TRUE : FALSE, decalName);
    return true;
}

inline bool clearPedDamageDecalByZone(Ped ped, int zone, const char* decalName) {
    if (!ped.valid() || !decalName || !*decalName) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::CLEAR_PED_DAMAGE_DECAL_BY_ZONE_VI);
    if (!h) return false;
    vh::invoke<void>(h, ped, zone, static_cast<int>(joaat(decalName)));
    return true;
}

inline bool setPedHeadOverlay(Ped ped, int overlayId, int index, float opacity) {
    if (!ped.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::SET_PED_HEAD_OVERLAY_VI);
    if (!h) return false;
    vh::invoke<void>(h, ped, overlayId, index, std::clamp(opacity, 0.0f, 1.0f));
    return true;
}

inline bool setPedHeadOverlayColor(Ped ped, int overlayId, int colorType, int colorId, int secondColorId) {
    if (!ped.valid()) return false;
    static const uint64_t h = phys_nat_detail::resolveOne(nid::SET_PED_HEAD_OVERLAY_COLOR_VI);
    if (!h) return false;
    vh::invoke<void>(h, ped, overlayId, colorType, colorId, secondColorId);
    return true;
}

// ---- Localization (strictly call on scriptMain fiber only!) ----
// In GTA VI 1.0.2.1, GET_CURRENT_LANGUAGE returns the JOAAT hash of the ISO language tag
// (e.g. joaat("en") = 0x08659ED8, joaat("ru") = 0xCF079985), not a 0..12 integer.
inline bool getCurrentLanguageSafe(uint32_t& outVal) {
    outVal = 0u;
    if (!nativeExists(nid::GET_CURRENT_LANGUAGE)) return false;
    __try {
        outVal = vh::invoke<uint32_t>(nid::GET_CURRENT_LANGUAGE);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

inline int getPedBoneIndex(Ped ped, int boneId) {
    if (!ped.valid() || !nativeExists(nid::GET_PED_BONE_INDEX)) return -1;
    return vh::invoke<int>(nid::GET_PED_BONE_INDEX, ped, boneId);
}

inline int getInteriorFromEntity(Entity e) {
    if (!e.valid() || !nativeExists(nid::GET_INTERIOR_FROM_ENTITY)) return 0;
    return vh::invoke<int>(nid::GET_INTERIOR_FROM_ENTITY, e);
}

inline int getClockHours() {
    if (!nativeExists(nid::GET_CLOCK_HOURS)) return 21;  // fallback evening hour
    const int h = vh::invoke<int>(nid::GET_CLOCK_HOURS);
    return (h >= 0 && h <= 23) ? h : 21;
}

// ---- PAD / Control Suppression (guarded by nativeExists; strictly scriptMain fiber only!) ----
inline bool disableControlActionHash(int padIndex, uint32_t controlHash, bool disableRelated = false) {
    static const uint64_t h = phys_nat_detail::resolveOne(nid::DISABLE_CONTROL_ACTION_VI,
                                                          nid::DISABLE_CONTROL_ACTION_V);
    if (!h) return false;
    vh::invoke<void>(h, padIndex, controlHash, disableRelated ? TRUE : FALSE);
    return true;
}

inline bool disableControlAction(int padIndex, int control, bool disableRelated = true) {
    return disableControlActionHash(padIndex, static_cast<uint32_t>(control), disableRelated);
}

inline bool disableMenuNavConflictActions(int padIndex = 0) {
    // Suppress ONLY actions that conflict with OStim menu navigation (DPAD_UP phone, DPAD_DOWN HUD/radar/wheel,
    // Enter/Space/Backspace melee/interact/weapon wheel), while keeping player movement (WASD, sprint, jump,
    // vehicle driving) completely free when the user isn't in FreeCam or text-input mode.
    static const uint64_t hOne = phys_nat_detail::resolveOne(nid::DISABLE_CONTROL_ACTION_VI,
                                                             nid::DISABLE_CONTROL_ACTION_V);
    if (!hOne) return false;

    static const uint64_t hExcl = nativeExists(nid::SET_INPUT_EXCLUSIVE_VI) ? nid::SET_INPUT_EXCLUSIVE_VI : 0ull;
    if (hExcl) {
        vh::invoke<void>(hExcl, padIndex, 0x0DC15ADDu);  // INPUT_SCRIPT_PAD_UP
        vh::invoke<void>(hExcl, padIndex, 0xB1DA5574u);  // INPUT_SCRIPT_PAD_DOWN
    }

    static constexpr uint32_t kDisableRelatedActions[] = {
        0x4CF871D0u, // INPUT_PHONE (DPAD_UP; matches VISE phone_comms.luau)
        0xE31C6A41u, // INPUT_MAP (verified 1.0.2.1 RVA 0x061917E8; blocks LMB/TrueMap M map key)
        0xD82E0BD2u, // INPUT_FRONTEND_PAUSE (verified 1.0.2.1 RVA 0x06191868)
        0x4A903C11u, // INPUT_FRONTEND_PAUSE_ALTERNATE (verified 1.0.2.1 RVA 0x0619186C)
        0x171910DCu, // INPUT_FRONTEND_SELECT (verified 1.0.2.1 RVA 0x061918B0)
        0x80F28E95u, // INPUT_PLAYER_MENU (verified 1.0.2.1 RVA 0x06191430)
        0xE2B557A3u, // INPUT_OPEN_EMOTE_WHEEL (verified 1.0.2.1 RVA 0x06191438)
        0xCF0B11DEu, // INPUT_EXPAND_RADAR (verified 1.0.2.1 RVA 0x06191454)
        0x580C4473u, // INPUT_HUD_SPECIAL (verified 1.0.2.1 RVA 0x061913B0)
        0xCF8A4ECAu, // INPUT_REVEAL_HUD (verified 1.0.2.1 DPAD_DOWN HUD/radar/markers reveal!)
        0x0F39B3D4u, // INPUT_SELECT_RADAR_MODE (DPAD_DOWN)
        0x548B5C3Fu, // 1.0.2.1 radar/HUD group (adjacent to INPUT_SELECT_RADAR_MODE)
        0x5FEF1B6Du, // 1.0.2.1 radar/HUD group (adjacent to INPUT_EXPAND_RADAR)
        0xCF0B11DEu, // INPUT_EXPAND_RADAR (verified 1.0.2.1)
        0x51AA7A35u, // 1.0.2.1 radar/HUD group (adjacent to INPUT_EXPAND_RADAR)
        0x462CDB2Cu, // 1.0.2.1 radar/HUD group
        0x972F8D1Eu, // INPUT_CHARACTER_WHEEL (DPAD_DOWN hold)
        0xE8342FF2u, // INPUT_MULTIPLAYER_INFO (DPAD_DOWN)
        0x5E2D66CDu, // 1.0.2.1 multiplayer/HUD info group
        0x1F65AE1Cu, // 1.0.2.1 multiplayer/HUD info group
        0x580C4473u, // INPUT_HUD_SPECIAL (DPAD_DOWN)
        0x4403F97Fu, // INPUT_GAME_MENU_DOWN (verified 1.0.2.1 DPAD_DOWN)
        0xB1DA5574u, // INPUT_SCRIPT_PAD_DOWN (verified 1.0.2.1 DPAD_DOWN)
        0x05CA7C52u, // INPUT_FRONTEND_DOWN (verified 1.0.2.1 DPAD_DOWN)
        // Weapon wheel, holster, shoulder & cover actions (prevents LB/RB bleeding through menus & Quick Align)
        0xAC4BD4F1u, // INPUT_OPEN_WHEEL_MENU
        0x080B8809u, // INPUT_SELECT_WEAPON
        0xB238FE0Bu, // INPUT_TOGGLE_HOLSTER
        0x9469BE68u, // draw weapon
        0x67AB52BDu, // INPUT_WEAPON_WHEEL
        0xC1989F95u, // INPUT_QUICK_USE_ITEM
        0x6070D032u, // INPUT_QUICK_EQUIP_ITEM
        0xE885EF16u, // INPUT_FRONTEND_LB
        0x17BEC168u, // INPUT_FRONTEND_RB
        0xCBD5B26Eu, // INPUT_GAME_MENU_TAB_LEFT
        0x110AD1D2u, // INPUT_GAME_MENU_TAB_RIGHT
        0xDE794E3Eu, // INPUT_COVER
    };
    for (uint32_t actionHash : kDisableRelatedActions) {
        vh::invoke<void>(hOne, padIndex, actionHash, TRUE);
        if (padIndex == 0) {
            vh::invoke<void>(hOne, 2, actionHash, TRUE);
        }
    }

    static constexpr uint32_t kMenuConflictActions[] = {
        0xAC4BD4F1u, // wheel menu (INPUT_OPEN_WHEEL_MENU)
        0x080B8809u, // INPUT_SELECT_WEAPON
        0xB238FE0Bu, // INPUT_TOGGLE_HOLSTER
        0x67AB52BDu, // INPUT_WEAPON_WHEEL
        0xC1989F95u, // INPUT_QUICK_USE_ITEM
        0x6070D032u, // INPUT_QUICK_EQUIP_ITEM
        0xDE794E3Eu, // INPUT_COVER
        0x07CE1E61u, // attack
        0xF84FA74Fu, // aim
        0xB2F377E8u, // melee
        0x7DCA9C75u, // talk
        0xB73BCA77u, // context
        0xF19BE385u, // context secondary
        0x9469BE68u, // draw weapon
        0xD0842EDFu, // next weapon
        0xF78D7337u, // previous weapon
        0xF8982F00u, // lock-on
        0xF63A17F9u, 0x26A18F47u, 0x09A92B8Bu, // lock-on options
        0xF6BB7378u, 0x424BD2D2u, // interact
        0x22E0F7E7u, 0x9785CE13u, // radio
        0x889A626Fu, // vehicle weapon
        0xF4330038u, 0xD7CAFCEFu, // vehicle attack / aim
        0x4915AC0Au,              // vehicle radio wheel
    };
    for (uint32_t actionHash : kMenuConflictActions) {
        vh::invoke<void>(hOne, padIndex, actionHash, FALSE);
    }
    return true;
}

inline bool disableAllControlActions(int padIndex = 0) {
    static const uint64_t hAll = phys_nat_detail::resolveOne(nid::DISABLE_ALL_CONTROL_ACTIONS_VI,
                                                             nid::DISABLE_ALL_CONTROL_ACTIONS_V);
    if (hAll) {
        vh::invoke<void>(hAll, padIndex);
        return true;
    }
    // GTA VI 1.0.2.1 has no PAD::DISABLE_ALL_CONTROL_ACTIONS native; instead PAD::DISABLE_CONTROL_ACTION
    // (0xF863094301664992) takes RDR2/GTA6 JOAAT INPUT_* action hashes (verified from VISE ui_kit_game.luau).
    static const uint64_t hOne = phys_nat_detail::resolveOne(nid::DISABLE_CONTROL_ACTION_VI,
                                                             nid::DISABLE_CONTROL_ACTION_V);
    if (!hOne) return false;

    // Claim exclusive ownership of DPAD_UP/DPAD_DOWN via verified GTA VI SCRIPT_PAD_* actions
    // so ANY other action mapped to DPAD_DOWN (including GTA VI's map-markers/radar expand) is suppressed.
    static const uint64_t hExcl = nativeExists(nid::SET_INPUT_EXCLUSIVE_VI) ? nid::SET_INPUT_EXCLUSIVE_VI : 0ull;
    if (hExcl) {
        vh::invoke<void>(hExcl, padIndex, 0x0DC15ADDu);  // INPUT_SCRIPT_PAD_UP
        vh::invoke<void>(hExcl, padIndex, 0xB1DA5574u);  // INPUT_SCRIPT_PAD_DOWN
    }

    // Phone & DPAD_DOWN HUD/radar/map-marker actions with disableRelated=true on both
    // pad 0 (PLAYER_CONTROL) and pad 2 (FRONTEND_CONTROL). Verified against GTA VI 1.0.2.1
    // CControl action hash table (0x061900E0..0x0619025C in game_scarlett_master.exe).
    static constexpr uint32_t kDisableRelatedActions[] = {
        0x4CF871D0u, // INPUT_PHONE (DPAD_UP; matches VISE phone_comms.luau)
        0xE31C6A41u, // INPUT_MAP (verified 1.0.2.1 RVA 0x061917E8; blocks LMB/TrueMap M map key)
        0xD82E0BD2u, // INPUT_FRONTEND_PAUSE (verified 1.0.2.1 RVA 0x06191868)
        0x4A903C11u, // INPUT_FRONTEND_PAUSE_ALTERNATE (verified 1.0.2.1 RVA 0x0619186C)
        0x171910DCu, // INPUT_FRONTEND_SELECT (verified 1.0.2.1 RVA 0x061918B0)
        0x80F28E95u, // INPUT_PLAYER_MENU (verified 1.0.2.1 RVA 0x06191430)
        0xE2B557A3u, // INPUT_OPEN_EMOTE_WHEEL (verified 1.0.2.1 RVA 0x06191438)
        0xCF0B11DEu, // INPUT_EXPAND_RADAR (verified 1.0.2.1 RVA 0x06191454)
        0x580C4473u, // INPUT_HUD_SPECIAL (verified 1.0.2.1 RVA 0x061913B0)
        0xCF8A4ECAu, // INPUT_REVEAL_HUD (verified 1.0.2.1 DPAD_DOWN HUD/radar/markers reveal!)
        0x0F39B3D4u, // INPUT_SELECT_RADAR_MODE (DPAD_DOWN)
        0x548B5C3Fu, // 1.0.2.1 radar/HUD group (adjacent to INPUT_SELECT_RADAR_MODE)
        0x5FEF1B6Du, // 1.0.2.1 radar/HUD group (adjacent to INPUT_EXPAND_RADAR)
        0xCF0B11DEu, // INPUT_EXPAND_RADAR (verified 1.0.2.1)
        0x51AA7A35u, // 1.0.2.1 radar/HUD group (adjacent to INPUT_EXPAND_RADAR)
        0x462CDB2Cu, // 1.0.2.1 radar/HUD group
        0x972F8D1Eu, // INPUT_CHARACTER_WHEEL (DPAD_DOWN hold)
        0xE8342FF2u, // INPUT_MULTIPLAYER_INFO (DPAD_DOWN)
        0x5E2D66CDu, // 1.0.2.1 multiplayer/HUD info group
        0x1F65AE1Cu, // 1.0.2.1 multiplayer/HUD info group
        0x580C4473u, // INPUT_HUD_SPECIAL (DPAD_DOWN)
        0x4403F97Fu, // INPUT_GAME_MENU_DOWN (verified 1.0.2.1 DPAD_DOWN)
        0xB1DA5574u, // INPUT_SCRIPT_PAD_DOWN (verified 1.0.2.1 DPAD_DOWN)
        0x05CA7C52u, // INPUT_FRONTEND_DOWN (verified 1.0.2.1 DPAD_DOWN)
        // Weapon wheel, holster, shoulder & cover actions (prevents LB/RB bleeding through menus & Quick Align)
        0xAC4BD4F1u, // INPUT_OPEN_WHEEL_MENU
        0x080B8809u, // INPUT_SELECT_WEAPON
        0xB238FE0Bu, // INPUT_TOGGLE_HOLSTER
        0x9469BE68u, // draw weapon
        0x67AB52BDu, // INPUT_WEAPON_WHEEL
        0xC1989F95u, // INPUT_QUICK_USE_ITEM
        0x6070D032u, // INPUT_QUICK_EQUIP_ITEM
        0xE885EF16u, // INPUT_FRONTEND_LB
        0x17BEC168u, // INPUT_FRONTEND_RB
        0xCBD5B26Eu, // INPUT_GAME_MENU_TAB_LEFT
        0x110AD1D2u, // INPUT_GAME_MENU_TAB_RIGHT
        0xDE794E3Eu, // INPUT_COVER
    };
    for (uint32_t actionHash : kDisableRelatedActions) {
        vh::invoke<void>(hOne, padIndex, actionHash, TRUE);
        if (padIndex == 0) {
            vh::invoke<void>(hOne, 2, actionHash, TRUE);
        }
    }

    static constexpr uint32_t kGameplayActions[] = {
        0xF1301666u, // vehicle headlight
        0xAC4BD4F1u, // wheel menu
        0xD9D0E1C0u, // jump
        0x8FFC75D6u, // sprint
        0xCEFD9220u, // enter vehicle
        0x07CE1E61u, // attack
        0xF84FA74Fu, // aim
        0xB2F377E8u, // melee
        0xE30CD707u, // reload
        0xDE794E3Eu, // cover
        0xDB096B85u, // duck
        0x06052D11u, // dive
        0x7DCA9C75u, // talk
        0xB73BCA77u, // context
        0xF19BE385u, // context secondary
        0x9469BE68u, // draw weapon
        0xCEE12B50u, // special ability
        0xD0842EDFu, // next weapon
        0xF78D7337u, // previous weapon
        0x7F8D09B8u, // next camera
        0x9959A6F0u, // look behind
        0xF8982F00u, // lock-on
        0xF63A17F9u, 0x26A18F47u, 0x09A92B8Bu, // lock-on options
        0xF6BB7378u, 0x424BD2D2u, // interact
        0xFEFAB9B4u, // vehicle exit
        0x63A0D258u, // horn
        0x65D24C98u, // handbrake
        0x22E0F7E7u, 0x9785CE13u, // radio
        0x889A626Fu, // vehicle weapon
        0x4D8FB4C1u, 0xFDA83190u, // move (INPUT_MOVE_LR, INPUT_MOVE_UD)
        0xF1E2852Cu, 0x8A81C00Cu, // vehicle steer / pitch (INPUT_VEH_MOVE_LR, INPUT_VEH_MOVE_UD)
        0x5B9FD4E2u, 0x6E1F639Bu, // vehicle accelerate / brake
        0xF4330038u, 0xD7CAFCEFu, // vehicle attack / aim
        0x4915AC0Au,              // vehicle radio wheel
        // Camera look (prevents right-stick rotation during Quick Align & gamepad menus)
        0xA987235Fu, // INPUT_LOOK_LR
        0xD2047988u, // INPUT_LOOK_UD
        0x0AF99998u, // INPUT_LOOK_UP_ONLY
        0x5572F386u, // INPUT_LOOK_DOWN_ONLY
        0x1C22758Bu, // INPUT_LOOK_LEFT_ONLY
        0x2B942A4Au, // INPUT_LOOK_RIGHT_ONLY
    };
    for (uint32_t actionHash : kGameplayActions) {
        vh::invoke<void>(hOne, padIndex, actionHash, FALSE);
    }
    return true;
}

inline bool isWaypointActive() {
    if (!nativeExists(nid::IS_WAYPOINT_ACTIVE)) return false;
    return vh::invoke<BOOL>(nid::IS_WAYPOINT_ACTIVE) != FALSE;
}

inline Vector3 getActiveWaypointCoords() {
    if (!nativeExists(nid::GET_ACTIVE_WAYPOINT_COORDS)) return {};
    return vh::invoke<Vector3>(nid::GET_ACTIVE_WAYPOINT_COORDS);
}

inline void setWaypointOff() {
    if (nativeExists(nid::SET_WAYPOINT_OFF)) {
        vh::invoke<void>(nid::SET_WAYPOINT_OFF);
    }
    if (nativeExists(nid::CLEAR_GPS_PLAYER_WAYPOINT)) {
        vh::invoke<void>(nid::CLEAR_GPS_PLAYER_WAYPOINT);
    }
}

inline void setNewWaypointAtCoord(float x, float y, float z, int type = 0) {
    if (!nativeExists(nid::SET_NEW_WAYPOINT_AT_COORD)) return;
    vh::invoke<void>(nid::SET_NEW_WAYPOINT_AT_COORD, x, y, z, type);
}

inline bool blipAddModifier(int blip, uint32_t modifierHash) {
    if (!blip || !modifierHash || !nativeExists(nid::BLIP_ADD_MODIFIER)) return false;
    return vh::invoke<BOOL>(nid::BLIP_ADD_MODIFIER, blip, static_cast<Hash>(modifierHash)) != FALSE;
}

inline bool blipRemoveModifier(int blip, uint32_t modifierHash) {
    if (!blip || !modifierHash || !nativeExists(nid::BLIP_REMOVE_MODIFIER)) return false;
    return vh::invoke<BOOL>(nid::BLIP_REMOVE_MODIFIER, blip, static_cast<Hash>(modifierHash)) != FALSE;
}

// ---- Companion Groups, Following & Vehicles (script fiber only; all nativeExists-guarded) ----
inline bool isEntityAMissionEntity(Entity e) {
    if (!e.valid() || !nativeExists(nid::IS_ENTITY_A_MISSION_ENTITY)) return false;
    return vh::invoke<BOOL>(nid::IS_ENTITY_A_MISSION_ENTITY, e) != FALSE;
}
inline Entity getPedGroupIndex(Ped p) {
    if (!p.valid() || !nativeExists(nid::GET_PED_GROUP_INDEX)) return Entity{};
    return vh::invoke<Entity>(nid::GET_PED_GROUP_INDEX, p);
}
inline Entity createGroup(int type = 0) {
    if (!nativeExists(nid::CREATE_GROUP)) return Entity{};
    return vh::invoke<Entity>(nid::CREATE_GROUP, type);
}
inline bool doesGroupExist(Entity grp) {
    if (!grp.valid() || !nativeExists(nid::DOES_GROUP_EXIST)) return false;
    return vh::invoke<BOOL>(nid::DOES_GROUP_EXIST, grp) != FALSE;
}
inline void setPedAsGroupLeader(Ped p, Entity grp, bool p2 = true) {
    if (p.valid() && grp.valid() && nativeExists(nid::SET_PED_AS_GROUP_LEADER)) {
        vh::invoke<void>(nid::SET_PED_AS_GROUP_LEADER, p, grp, p2 ? TRUE : FALSE);
    }
}
inline void setPedAsGroupMember(Ped p, Entity grp) {
    if (p.valid() && grp.valid() && nativeExists(nid::SET_PED_AS_GROUP_MEMBER)) {
        vh::invoke<void>(nid::SET_PED_AS_GROUP_MEMBER, p, grp);
    }
}
inline bool isPedGroupMember(Ped p, Entity grp, bool p2 = false) {
    if (!p.valid() || !grp.valid() || !nativeExists(nid::IS_PED_GROUP_MEMBER)) return false;
    return vh::invoke<BOOL>(nid::IS_PED_GROUP_MEMBER, p, grp, p2 ? TRUE : FALSE) != FALSE;
}
inline void removePedFromGroup(Ped p) {
    if (p.valid() && nativeExists(nid::REMOVE_PED_FROM_GROUP)) {
        vh::invoke<void>(nid::REMOVE_PED_FROM_GROUP, p);
    }
}
inline void setGroupFormation(Entity grp, int formation) {
    if (grp.valid() && nativeExists(nid::SET_GROUP_FORMATION)) {
        vh::invoke<void>(nid::SET_GROUP_FORMATION, grp, formation);
    }
}
inline void setGroupFormationSpacing(Entity grp, float x, float y, float z) {
    if (grp.valid() && nativeExists(nid::SET_GROUP_FORMATION_SPACING)) {
        vh::invoke<void>(nid::SET_GROUP_FORMATION_SPACING, grp, x, y, z);
    }
}
inline void setGroupSeparationRange(Entity grp, float range) {
    if (grp.valid() && nativeExists(nid::SET_GROUP_SEPARATION_RANGE)) {
        vh::invoke<void>(nid::SET_GROUP_SEPARATION_RANGE, grp, range);
    }
}
inline void setPedCanTeleportToGroupLeader(Ped p, Entity grp, bool toggle) {
    if (p.valid() && grp.valid() && nativeExists(nid::SET_PED_CAN_TELEPORT_TO_GROUP_LEADER)) {
        vh::invoke<void>(nid::SET_PED_CAN_TELEPORT_TO_GROUP_LEADER, p, grp, toggle ? TRUE : FALSE);
    }
}
inline void setPedConfigFlag(Ped p, int flagId, bool value) {
    if (p.valid() && flagId >= 0 && flagId <= 1115 && nativeExists(nid::SET_PED_CONFIG_FLAG)) {
        vh::invoke<void>(nid::SET_PED_CONFIG_FLAG, p, flagId, value ? TRUE : FALSE);
    }
}
inline void setPedFleeAttributes(Ped p, int attrFlags, bool enabled) {
    if (p.valid() && nativeExists(nid::SET_PED_FLEE_ATTRIBUTES)) {
        vh::invoke<void>(nid::SET_PED_FLEE_ATTRIBUTES, p, attrFlags, enabled ? TRUE : FALSE);
    }
}
inline void setPedCombatAttributes(Ped p, int attrId, bool enabled) {
    if (p.valid() && nativeExists(nid::SET_PED_COMBAT_ATTRIBUTES)) {
        vh::invoke<void>(nid::SET_PED_COMBAT_ATTRIBUTES, p, attrId, enabled ? TRUE : FALSE);
    }
}
inline bool isPedInAnyVehicle(Ped p, bool atGetIn = false) {
    if (!p.valid() || !nativeExists(nid::IS_PED_IN_ANY_VEHICLE)) return false;
    return vh::invoke<BOOL>(nid::IS_PED_IN_ANY_VEHICLE, p, atGetIn ? TRUE : FALSE, FALSE, FALSE) != FALSE;
}
inline Entity getVehiclePedIsUsing(Ped p, bool p1 = false) {
    if (!p.valid() || !nativeExists(nid::GET_VEHICLE_PED_IS_USING)) return Entity{};
    return vh::invoke<Entity>(nid::GET_VEHICLE_PED_IS_USING, p, p1 ? TRUE : FALSE);
}
inline bool isPedSittingInAnyVehicle(Ped p) {
    if (!p.valid() || !nativeExists(nid::IS_PED_SITTING_IN_ANY_VEHICLE)) return false;
    return vh::invoke<BOOL>(nid::IS_PED_SITTING_IN_ANY_VEHICLE, p) != FALSE;
}
inline bool isPedGettingIntoAVehicle(Ped p) {
    if (!p.valid() || !nativeExists(nid::IS_PED_GETTING_INTO_A_VEHICLE)) return false;
    return vh::invoke<BOOL>(nid::IS_PED_GETTING_INTO_A_VEHICLE, p) != FALSE;
}
inline void setPedIntoVehicle(Ped p, Entity veh, int seatIndex) {
    if (p.valid() && veh.valid() && nativeExists(nid::SET_PED_INTO_VEHICLE)) {
        vh::invoke<void>(nid::SET_PED_INTO_VEHICLE, p, veh, seatIndex);
    }
}
inline bool isVehicleSeatFree(Entity veh, int seatIndex) {
    if (!veh.valid() || !nativeExists(nid::IS_VEHICLE_SEAT_FREE)) return false;
    return vh::invoke<BOOL>(nid::IS_VEHICLE_SEAT_FREE, veh, seatIndex) != FALSE;
}
inline int getVehicleMaxNumberOfPassengers(Entity veh) {
    if (!veh.valid() || !nativeExists(nid::GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS)) return 0;
    return vh::invoke<int>(nid::GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS, veh);
}
inline void taskFollowToOffsetOfEntity(Ped ped, Entity target, Vector3 offset,
                                       float moveSpeed = 1.6f, int timeoutMs = -1,
                                       float stoppingRange = 2.0f, bool persistFollowing = true) {
    if (ped.valid() && target.valid() && nativeExists(nid::TASK_FOLLOW_TO_OFFSET_OF_ENTITY)) {
        vh::invoke<void>(nid::TASK_FOLLOW_TO_OFFSET_OF_ENTITY, ped, target, offset,
                         moveSpeed, timeoutMs, stoppingRange,
                         persistFollowing ? TRUE : FALSE, FALSE, FALSE, FALSE, FALSE);
    }
}
inline void taskEnterVehicle(Ped ped, Entity veh, int timeoutMs = 10000, int seatIndex = 0,
                             float speed = 2.0f, int flag = 1) {
    if (ped.valid() && veh.valid() && nativeExists(nid::TASK_ENTER_VEHICLE)) {
        vh::invoke<void>(nid::TASK_ENTER_VEHICLE, ped, veh, timeoutMs, seatIndex, speed, flag);
    }
}
inline void taskLeaveVehicle(Ped ped, Entity veh, int flags = 0) {
    if (ped.valid() && veh.valid() && nativeExists(nid::TASK_LEAVE_VEHICLE)) {
        Entity emptyPed{};
        vh::invoke<void>(nid::TASK_LEAVE_VEHICLE, ped, veh, flags, emptyPed, 0, 0);
    }
}
inline void taskTurnPedToFaceEntity(Ped ped, Entity target, int durationMs = 1200) {
    if (ped.valid() && target.valid() && nativeExists(nid::TASK_TURN_PED_TO_FACE_ENTITY)) {
        vh::invoke<void>(nid::TASK_TURN_PED_TO_FACE_ENTITY, ped, target, durationMs, 0.0f, 0.0f, 0.0f);
    }
}
inline void taskGoToEntity(Ped ped, Entity target, int durationMs = -1,
                           float distance = 2.0f, float speed = 1.5f) {
    if (ped.valid() && target.valid() && nativeExists(nid::TASK_GO_TO_ENTITY)) {
        vh::invoke<void>(nid::TASK_GO_TO_ENTITY, ped, target, durationMs, distance, speed);
    }
}

}  // namespace nat

// ============================================================================
//  Strict Adult-Only Safety Validation
// ============================================================================
namespace safety {

// Minimum bounding-box height (meters) for an adult human ped.
constexpr float kMinAdultHeightMeters = 1.42f;

// Optional hook registered by vicepeds_compat.h to validate custom imported character models
// against list.txt height and adult-name rules. Returns false to block non-adult models.
inline bool (*g_customModelSafetyCheck)(uint64_t modelKey, float* outHeight) = nullptr;

// Rejects any model name containing minor/child/teen/infant/animal indicators.
inline bool isAdultModelName(const char* rawName) {
    if (!rawName || !*rawName) return false;
    std::string s(rawName);
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

    // Block child/minor prefixes & keywords unconditionally
    static const char* const kBlockedTokens[] = {
        "child", "kid", "teen", "minor", "infant", "toddler", "baby",
        "youth", "juvenile", "boy", "girl", "school", "junior",
        "a_c_", "c_f_", "c_m_", "p_c_", "ig_kid", "cs_kid",
    };
    for (const char* tok : kBlockedTokens) {
        if (s.find(tok) != std::string::npos) return false;
    }
    return true;
}

// Runtime ped validation: MUST be living adult human. Never allows animals, corpses, or minors.
inline bool isAdultLivingHumanPed(Ped ped, float* outHeight = nullptr) {
    if (!nat::doesEntityExist(ped)) return false;
    if (!nat::isEntityAPed(ped)) return false;
    if (!nat::isPedHuman(ped)) return false;
    if (nat::isPedDeadOrDying(ped)) return false;

    const uint64_t mk = nat::getEntityModel(ped);
    if (g_customModelSafetyCheck && mk) {
        float customH = 0.0f;
        if (!g_customModelSafetyCheck(mk, &customH)) {
            if (outHeight && customH > 0.0f) *outHeight = customH;
            return false;
        }
        if (outHeight && customH > 0.1f) *outHeight = customH;
    }

    // Player characters (Lucia / Jason) are verified adult protagonists.
    if (nat::isPedAPlayer(ped)) {
        if (outHeight) *outHeight = 1.75f;
        return true;
    }

    // Check model bounding-box height via 16-byte aligned GET_MODEL_DIMENSIONS.
    if (!mk) return false;
    Vector3 lo{}, hi{};
    if (nat::getModelDimensions(mk, lo, hi)) {
        const float h = hi.z - lo.z;
        if (outHeight) *outHeight = h;
        if (h > 0.1f && h < kMinAdultHeightMeters) {
            return false;  // Reject any short/child-scale model
        }
    }
    return true;
}

}  // namespace safety

}  // namespace ostim

