#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import runpy
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "G2FE78",  # 0
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.3"
config.objdiff_tag = "v3.6.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
]

# SN ProDG (GCC 2.95) flags for game code.
# All five bundled ProDG versions (3.5 .. 3.9.3) generate identical code for every test so
# far, including matched game functions; 3.9.3 is the one closest to the game's 2004 date.
cflags_prodg = [
    "-O2",
    "-ffast-math",  # game code: no IEEE float-compare idioms in 1351 functions (see CLAUDE.md)
    "-fno-implement-inlines",  # no extra copies of inline members beside a class's first virtual function
    "-I include",
    f"-I build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# mwld links the DOL. SN's ngcld (which addressed .sdata2 through r13) does not run under
# wibo, so tools/sn_sda.py rewrites those relocations before linking. _SDA_BASE_ is fixed
# by the original layout (.sdata start 0x80404CE0 + 0x8000).
config.sn_sda = {
    "symbols": Path("config") / config.version / "symbols.txt",
    "sda_base": 0x8040CCE0,
    "splits": Path("config") / config.version / "splits.txt",
    "retail": Path("orig") / config.version / "sys" / "main.dol",
    "names": Path("config") / config.version / "library_names.tsv",
    "cxx_names": Path("config") / config.version / "cxx_names.tsv",
}

config.linker_version = "GC/1.3.2"


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": objects,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags_rel,
        "progress_category": "game",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    {
        "lib": "game",
        "mw_version": "ProDG/3.9.3",
        "cflags": cflags_prodg,
        "progress_category": "game",
        "objects": [
            # Placeholder unit around a single function until real TU boundaries are known
            Object(Matching, "game/avatar/dead_mode.cpp"),
            Object(Matching, "game/avatar/telescope_state.cpp"),
            Object(Matching, "game/camera/stick_camera.cpp"),
            Object(Matching, "game/level/level_scripts.cpp"),
            Object(Matching, "game/creatures/animal_scripts.cpp"),
            Object(Matching, "game/creatures/frog_and_squirrel_scripts.cpp"),
            Object(Matching, "game/level/bridge_and_cage_scripts.cpp"),
            Object(Matching, "game/script/event_scripts.cpp"),
            Object(Matching, "game/actors/simple_scripts.cpp"),
            Object(Matching, "game/paths/path_scripts.cpp"),
            Object(Matching, "game/actors/fighter_scripts.cpp"),
            Object(Matching, "game/actors/pickup_scripts.cpp"),
            Object(Matching, "game/creatures/plantman_scripts.cpp"),
            Object(Matching, "game/actors/area_attack_scripts.cpp"),
            Object(Matching, "game/level/cutscene_scripts.cpp"),
            Object(Matching, "game/camera/camera_scripts.cpp"),
            Object(Matching, "game/avatar/avatar_scripts.cpp"),
            Object(Matching, "game/level/trigger_box_scripts.cpp"),
            Object(Matching, "game/level/game_scripts.cpp"),
            Object(Matching, "game/level/object_scripts.cpp"),
            Object(Matching, "game/dinky/phoenix_scripts.cpp"),
            Object(Matching, "game/dinky/game_scripts.cpp"),
            Object(Matching, "game/dinky/temple_scripts.cpp"),
            Object(Matching, "game/level/minigame_and_rift_scripts.cpp"),
            Object(Matching, "game/creatures/mummy_and_village_scripts.cpp"),
            Object(Matching, "game/camera/camera_and_bolas_scripts.cpp"),
            Object(Matching, "game/creatures/enemy_scripts.cpp"),
            Object(Matching, "game/level/speed_camera_and_position_scripts.cpp"),
            Object(Matching, "game/creatures/nightmare_scripts.cpp"),
            Object(Matching, "game/level/planetarium_scripts.cpp"),
            Object(Matching, "game/level/dream_tower_scripts.cpp"),
            Object(Matching, "game/camera/front_and_stick_camera_scripts.cpp"),
            Object(Matching, "game/level/rift_and_collision_scripts.cpp"),
            Object(Matching, "game/level/exploder_and_boss_scripts.cpp"),
            Object(Matching, "game/level/final_level_scripts.cpp"),
            Object(Matching, "game/script/tvillage_vars.cpp"),
            Object(Matching, "game/actors/actor_search.cpp"),
            Object(Matching, "game/script/register_natives.cpp"),
            Object(Matching, "game/sound/voice_over_db.cpp"),
            Object(Matching, "game/level/cutscene_commands.cpp"),
            Object(Matching, "game/level/cutscene_commands_2.cpp"),
            Object(Matching, "game/level/cutscene_player.cpp"),
            Object(Matching, "game/menus/boot_states.cpp"),
            Object(Matching, "game/menus/menu_input.cpp"),
            Object(Matching, "game/menus/main_menu_list.cpp"),
            Object(Matching, "game/menus/main_menu_base.cpp"),
            Object(Matching, "game/menus/main_menu_setup.cpp"),
            Object(Matching, "game/menus/main_menu.cpp"),
            Object(Matching, "game/menus/memory_card_menu.cpp"),
            Object(Matching, "game/menus/memory_card_actions.cpp"),
            Object(Matching, "game/menus/memory_card_actions_2.cpp"),
            Object(Matching, "game/menus/load_game_menu.cpp"),
            Object(Matching, "game/menus/save_game_menu.cpp"),
            Object(Matching, "game/menus/memory_card_boot_check.cpp"),
            Object(Matching, "game/menus/audio_options_menu.cpp"),
            Object(Matching, "game/menus/audio_options_menu_2.cpp"),
            Object(Matching, "game/menus/control_info_menu.cpp"),
            Object(Matching, "game/menus/control_info_menu_2.cpp"),
            Object(Matching, "game/dinky/dinky_temple.cpp"),
            Object(Matching, "game/menus/item_display.cpp"),
            Object(Matching, "game/menus/player_hud.cpp"),
            Object(Matching, "game/world/game_mgr.cpp"),
            Object(Matching, "game/engine/game_startup.cpp"),
            Object(Matching, "game/engine/controller_map.cpp"),
            Object(Matching, "game/level/persistent_data.cpp"),
            Object(Matching, "game/level/hint_table.cpp"),
            Object(Matching, "game/level/hints.cpp"),
            Object(Matching, "game/level/loading_screen.cpp"),
            Object(Matching, "game/menus/scrolling_banner.cpp"),
            Object(Matching, "game/menus/pause_menu_lifetime.cpp"),
            Object(Matching, "game/menus/pause_menu_setup.cpp"),
            Object(Matching, "game/menus/debug_overlay.cpp"),
            Object(Matching, "game/menus/pause_menu_display.cpp"),
            Object(Matching, "game/menus/pause_menu_dialogs.cpp"),
            Object(Matching, "game/menus/title_screen.cpp"),
            Object(Matching, "game/menus/menu_page.cpp"),
            Object(Matching, "game/menus/alchemy_card_menu.cpp"),
            Object(Matching, "game/menus/hud_meter.cpp"),
            Object(Matching, "game/menus/hud_meter_2.cpp"),
            Object(Matching, "game/world/world_load.cpp"),
            Object(Matching, "game/world/world_update.cpp"),
            Object(Matching, "game/world/world_init.cpp"),
            Object(Matching, "game/world/debug_probes_and_respawn.cpp"),
            Object(Matching, "game/sound/level_sound.cpp"),
            Object(Matching, "game/effects/screen_effect.cpp"),
            Object(Matching, "game/level/level_preload.cpp"),
            Object(Matching, "game/world/world_save.cpp"),
            Object(Matching, "game/world/level_exits.cpp"),
            Object(Matching, "game/files/save_game.cpp"),
            Object(Matching, "game/files/save_actors.cpp"),
            Object(Matching, "game/files/save_storage.cpp"),
            Object(Matching, "game/files/save_slots.cpp"),
            Object(Matching, "game/actors/melee_weapon.cpp"),
            Object(Matching, "game/actors/missile.cpp"),
            Object(Matching, "game/actors/missile_behaviors.cpp"),
            Object(Matching, "game/actors/projectile_weapon.cpp"),
            Object(Matching, "game/effects/napalm.cpp"),
            Object(Matching, "game/actors/weapon_body.cpp"),
            Object(Matching, "game/actors/weapon_body_2.cpp"),
            Object(Matching, "game/actors/weapon.cpp"),
            Object(Matching, "game/actors/device.cpp"),
            Object(Matching, "game/world/environment.cpp"),
            Object(Matching, "game/effects/splashes.cpp"),
            Object(Matching, "game/world/environment_objects.cpp"),
            Object(Matching, "game/actors/exploder_setup.cpp"),
            Object(Matching, "game/actors/exploder_break.cpp"),
            Object(Matching, "game/actors/fighter.cpp"),
            Object(Matching, "game/script/register_common_natives.cpp"),
            Object(Matching, "game/sound/sound_scripts.cpp"),
            Object(Matching, "game/graphics/light_scripts.cpp"),
            Object(Matching, "game/script/music_and_timer_scripts.cpp"),
            Object(Matching, "game/script/list_scripts.cpp"),
            Object(Matching, "game/script/persistent_data_scripts.cpp"),
            Object(Matching, "game/level/level_script.cpp"),
            Object(Matching, "game/actors/pickup.cpp"),
            Object(Matching, "game/devices/plant.cpp"),
            Object(Matching, "game/actors/shatter_pieces_setup.cpp"),
            Object(Matching, "game/actors/shatter_pieces.cpp"),
            Object(Matching, "game/devices/suspension_bridge_ctor.cpp"),
            Object(Matching, "game/devices/suspension_bridge.cpp"),
            Object(Matching, "game/devices/teeter.cpp"),
            Object(Matching, "game/devices/trampoline.cpp"),
            Object(Matching, "game/devices/trigger_box.cpp"),
            Object(Matching, "game/devices/vol_trigger.cpp"),
            Object(Matching, "game/devices/zipline.cpp"),
            Object(Matching, "game/devices/zipline_chain.cpp"),
            Object(Matching, "game/devices/zipline_pose.cpp"),
            Object(Matching, "game/creatures/bee_swarm.cpp"),
            Object(Matching, "game/creatures/enemy_setup.cpp"),
            Object(Matching, "game/creatures/enemy_core.cpp"),
            Object(Matching, "game/creatures/enemy_hits.cpp"),
            Object(Matching, "game/creatures/enemy_idle.cpp"),
            Object(Matching, "game/creatures/enemy_idle_states.cpp"),
            Object(Matching, "game/creatures/enemy_alert_states.cpp"),
            Object(Matching, "game/creatures/enemy_approach_states.cpp"),
            Object(Matching, "game/creatures/enemy_attack.cpp"),
            Object(Matching, "game/creatures/enemy_hurt.cpp"),
            Object(Matching, "game/creatures/enemy_death_states.cpp"),
            Object(Matching, "game/creatures/tikimen_death.cpp"),
            Object(Matching, "game/creatures/enemy_hit_states.cpp"),
            Object(Matching, "game/creatures/enemy_special_states.cpp"),
            Object(Matching, "game/creatures/enemy_fire_states.cpp"),
            Object(Matching, "game/creatures/enemy_parts.cpp"),
            Object(Matching, "game/creatures/enemy_actions.cpp"),
            Object(Matching, "game/creatures/enemy_save.cpp"),
            Object(Matching, "game/creatures/enemy_group_setup.cpp"),
            Object(Matching, "game/creatures/enemy_group.cpp"),
            Object(Matching, "game/physics/floating_body.cpp"),
            Object(Matching, "game/devices/power_cannon.cpp"),
            Object(Matching, "game/devices/river_floater.cpp"),
            Object(Matching, "game/actors/river_run_woody_setup.cpp"),
            Object(Matching, "game/actors/river_run_woody.cpp"),
            Object(Matching, "game/devices/tippy_disc.cpp"),
            Object(Matching, "game/devices/catapult_setup.cpp"),
            Object(Matching, "game/devices/catapult_update.cpp"),
            Object(Matching, "game/devices/catapult_tuning.cpp"),
            Object(Matching, "game/devices/wheel_surfaces.cpp"),
            Object(Matching, "game/devices/wheel.cpp"),
            Object(Matching, "game/physics/wheel_forces.cpp"),
            Object(Matching, "game/dinky/hud_elements.cpp"),
            Object(Matching, "game/dinky/dink_meters.cpp"),
            Object(Matching, "game/dinky/dink_meters_2.cpp"),
            Object(Matching, "game/dinky/start_menu_and_progress.cpp"),
            Object(Matching, "game/devices/nutcracker.cpp"),
            Object(Matching, "game/camera/follow_camera.cpp"),
            Object(Matching, "game/camera/follow_camera_contacts.cpp"),
            Object(Matching, "game/camera/follow_camera_motion.cpp"),
            Object(Matching, "game/camera/follow_camera_limit.cpp"),
            Object(Matching, "game/camera/path_cameras.cpp"),
            Object(Matching, "game/camera/tak_cameras.cpp"),
            Object(Matching, "game/camera/user_camera.cpp"),
            Object(Matching, "game/camera/board_camera.cpp"),
            Object(Matching, "game/camera/flexible_camera.cpp"),
            Object(Matching, "game/avatar/roam_go_to.cpp"),
            Object(Matching, "game/avatar/avatar_constructor.cpp"),
            Object(Matching, "game/avatar/avatar_core.cpp"),
            Object(Matching, "game/avatar/avatar_update.cpp"),
            Object(Matching, "game/avatar/avatar_collision.cpp"),
            Object(Matching, "game/avatar/script_functions.cpp"),
            Object(Matching, "game/avatar/avatar_script_functions.cpp"),
            Object(Matching, "game/avatar/avatar_actions.cpp"),
            Object(Matching, "game/avatar/avatar_input.cpp"),
            Object(Matching, "game/avatar/avatar_input_2.cpp"),
            Object(Matching, "game/avatar/avatar_guises.cpp"),
            Object(Matching, "game/avatar/avatar_inventory.cpp"),
            Object(Matching, "game/avatar/avatar_tuning.cpp"),
            Object(Matching, "game/avatar/avatar_collision_2.cpp"),
            Object(Matching, "game/avatar/avatar_weapons.cpp"),
            Object(Matching, "game/avatar/fan_updraft_state.cpp"),
            Object(Matching, "game/avatar/ride_state.cpp"),
            Object(Matching, "game/avatar/ride_state_2.cpp"),
            Object(Matching, "game/avatar/submerged_swim_state.cpp"),
            Object(Matching, "game/avatar/swim_submerged_strokes.cpp"),
            Object(Matching, "game/avatar/ledge_hang.cpp"),
            Object(Matching, "game/avatar/ledge_mode.cpp"),
            Object(Matching, "game/avatar/attached_state.cpp"),
            Object(Matching, "game/avatar/wall_splat_state.cpp"),
            Object(Matching, "game/avatar/roam_wall_splat_getup.cpp"),
            Object(Matching, "game/avatar/mount_mode.cpp"),
            Object(Matching, "game/avatar/roam_standard_setup.cpp"),
            Object(Matching, "game/avatar/roam_standard_input.cpp"),
            Object(Matching, "game/avatar/roam_standard_attacks.cpp"),
            Object(Matching, "game/avatar/roam_standard.cpp"),
            Object(Matching, "game/avatar/roam_mode.cpp"),
            Object(Matching, "game/avatar/roam_movement.cpp"),
            Object(Matching, "game/avatar/roam_contact.cpp"),
            Object(Matching, "game/avatar/roam_script_functions.cpp"),
            Object(Matching, "game/avatar/roam_ground.cpp"),
            Object(Matching, "game/avatar/roam_save_and_ground_probe.cpp"),
            Object(Matching, "game/avatar/roam_state_base.cpp"),
            Object(Matching, "game/avatar/roam_transform_state.cpp"),
            Object(Matching, "game/avatar/roam_tuning.cpp"),
            Object(Matching, "game/avatar/roam_sheep_setup.cpp"),
            Object(Matching, "game/avatar/sheep_state.cpp"),
            Object(Matching, "game/avatar/rope_mode.cpp"),
            Object(Matching, "game/avatar/rope_controls.cpp"),
            Object(Matching, "game/avatar/interact_mode.cpp"),
            Object(Matching, "game/avatar/surface_record.cpp"),
            Object(Matching, "game/avatar/avatar_surface_cells.cpp"),
            Object(Matching, "game/avatar/surface_swim_state.cpp"),
            Object(Matching, "game/avatar/swim_mode_setup.cpp"),
            Object(Matching, "game/avatar/swim_mode.cpp"),
            Object(Matching, "game/avatar/roam_web.cpp"),
            Object(Matching, "game/avatar/updraft_mode.cpp"),
            Object(Matching, "game/avatar/zipline_mode.cpp"),
            Object(Matching, "game/avatar/animal_boundary.cpp"),
            Object(Matching, "game/avatar/cannon_state.cpp"),
            Object(Matching, "game/avatar/chicken_updraft_state.cpp"),
            Object(Matching, "game/avatar/squirrel_updraft_state.cpp"),
            Object(Matching, "game/avatar/trampoline_state.cpp"),
            Object(Matching, "game/avatar/roam_trampoline_steps.cpp"),
            Object(Matching, "game/avatar/roam_bear.cpp"),
            Object(Matching, "game/avatar/roam_boar.cpp"),
            Object(Matching, "game/avatar/roam_boom_dust_setup.cpp"),
            Object(Matching, "game/avatar/roam_boom_dust.cpp"),
            Object(Matching, "game/avatar/roam_chicken.cpp"),
            Object(Matching, "game/avatar/frog_state.cpp"),
            Object(Matching, "game/avatar/squirrel_state.cpp"),
            Object(Matching, "game/avatar/flea_state.cpp"),
            Object(Matching, "game/avatar/flea_state_2.cpp"),
            Object(Matching, "game/avatar/float_mode.cpp"),
            Object(Matching, "game/avatar/float_states.cpp"),
            Object(Matching, "game/avatar/board_rails.cpp"),
            Object(Matching, "game/avatar/board_state.cpp"),
            Object(Matching, "game/avatar/board_update.cpp"),
            Object(Matching, "game/avatar/board_movement.cpp"),
            Object(Matching, "game/avatar/board_ride.cpp"),
            Object(Matching, "game/avatar/trick_tracker.cpp"),
            Object(Matching, "game/avatar/board_trick_score.cpp"),
            Object(Matching, "game/avatar/throne_state.cpp"),
            Object(Matching, "game/avatar/arena_updraft_state.cpp"),
            Object(Matching, "game/avatar/roam_guardian_input.cpp"),
            Object(Matching, "game/avatar/roam_guardian_state.cpp"),
            Object(Matching, "game/menus/unused_status_screen.cpp"),
            Object(Matching, "game/collision/record_tables.cpp"),
            Object(Matching, "game/world/static_init.cpp"),
            Object(Matching, "game/world/inline_members.cpp"),
            Object(Matching, "game/menus/menu_members.cpp"),
            Object(Matching, "game/camera/camera_members.cpp"),
            Object(Matching, "game/avatar/avatar_inlines.cpp"),
            Object(Matching, "game/avatar/avatar_small_methods.cpp"),
            Object(Matching, "game/avatar/avatar_script_thunks.cpp"),
            Object(Matching, "game/actors/weapon_members.cpp"),
            Object(Matching, "game/dinky/hud_element_members.cpp"),
            Object(Matching, "game/devices/device_and_piece_members.cpp"),
            Object(Matching, "game/collision/ray_cast_and_box_query.cpp"),
            Object(Matching, "game/devices/zipline_and_trampoline_members.cpp"),
            Object(Matching, "game/devices/device_vars.cpp"),
            Object(Matching, "game/avatar/avatar_callbacks.cpp"),
            Object(Matching, "game/avatar/mode_callbacks.cpp"),
            Object(Matching, "game/avatar/template_members.cpp"),
            Object(Matching, "game/menus/menu_item_props.cpp"),
            Object(Matching, "game/devices/wheel_members.cpp"),
            Object(Matching, "game/engine/input_device.cpp"),
            Object(Matching, "game/engine/game_app.cpp"),
            Object(Matching, "game/engine/engine.cpp"),
            Object(Matching, "game/engine/keyboard_device.cpp"),
            Object(Matching, "game/engine/main.cpp"),
            Object(Matching, "game/files/memory_card.cpp"),
            Object(Matching, "game/engine/controller.cpp"),
            Object(Matching, "game/engine/engine_defaults.cpp"),
            Object(Matching, "game/physics/rigid_body.cpp"),
            Object(Matching, "game/physics/contact_response.cpp"),
            Object(Matching, "game/collision/surf_surf_record.cpp"),
            Object(Matching, "game/physics/rigid_body_virtuals.cpp"),
            Object(Matching, "game/math/math_util.cpp"),
            Object(Matching, "game/engine/debug.cpp"),
            Object(Matching, "game/engine/intrusive_list.cpp"),
            Object(Matching, "game/files/file_stream.cpp"),
            Object(Matching, "game/engine/runtime.cpp"),
            Object(Matching, "game/files/file_access.cpp"),
            Object(Matching, "game/files/file_handle.cpp"),
            Object(Matching, "game/files/dvd_file.cpp"),
            Object(Matching, "game/engine/heap_setup.cpp"),
            Object(Matching, "game/engine/heap.cpp"),
            Object(Matching, "game/engine/slist.cpp"),
            Object(Matching, "game/engine/task.cpp"),
            Object(Matching, "game/engine/task_kill.cpp"),
            Object(Matching, "game/engine/profiler.cpp"),
            Object(Matching, "game/engine/runtime_lists.cpp"),
            Object(Matching, "game/engine/context_switch.cpp"),
            Object(Matching, "game/models/instance_setup.cpp"),
            Object(Matching, "game/graphics/debug_draw.cpp"),
            Object(Matching, "game/files/file.cpp"),
            Object(Matching, "game/math/hash.cpp"),
            Object(Matching, "game/files/registered_objects.cpp"),
            Object(Matching, "game/files/path_names.cpp"),
            Object(Matching, "game/sound/sfx.cpp"),
            Object(Matching, "game/sound/collision_sound_occlusion.cpp"),
            Object(Matching, "game/engine/console.cpp"),
            Object(Matching, "game/engine/variables.cpp"),
            Object(Matching, "game/engine/variable_context.cpp"),
            Object(Matching, "game/engine/packed_variables.cpp"),
            Object(Matching, "game/engine/variable_types.cpp"),
            Object(Matching, "game/paths/key_curve.cpp"),
            Object(Matching, "game/math/clip_rect.cpp"),
            Object(Matching, "game/math/geometry.cpp"),
            Object(Matching, "game/sound/avatar_voice.cpp"),
            Object(Matching, "game/engine/events.cpp"),
            Object(Matching, "game/files/load_context.cpp"),
            Object(Matching, "game/files/partitions.cpp"),
            Object(Matching, "game/camera/camera_lod.cpp"),
            Object(Matching, "game/engine/tuning_table.cpp"),
            Object(Matching, "game/engine/tuning_reciprocal.cpp"),
            Object(Matching, "game/math/random.cpp"),
            Object(Matching, "game/collision/surface_tables.cpp"),
            Object(Matching, "game/files/compressed_block.cpp"),
            Object(Matching, "game/engine/engine_globals.cpp"),
            Object(Matching, "game/script/actor_threads.cpp"),
            Object(Matching, "game/script/actor_natives.cpp"),
            Object(Matching, "game/actors/actor_model_scripts.cpp"),
            Object(Matching, "game/actors/protagonist_scripts.cpp"),
            Object(Matching, "game/actors/simple_rotation_scripts.cpp"),
            Object(Matching, "game/actors/simple_state_scripts.cpp"),
            Object(Matching, "game/actors/simple_ai_and_save_scripts.cpp"),
            Object(Matching, "game/actors/floater_velocity_and_path_scripts.cpp"),
            Object(Matching, "game/actors/floater_motion_scripts.cpp"),
            Object(Matching, "game/actors/mover_scripts.cpp"),
            Object(Matching, "game/actors/mover_navigate_scripts.cpp"),
            Object(Matching, "game/script/mover_rope_sound_natives.cpp"),
            Object(Matching, "game/script/common_natives.cpp"),
            Object(Matching, "game/script/env_actor_scripts.cpp"),
            Object(Matching, "game/script/math_scripts.cpp"),
            Object(Matching, "game/actors/actor_instance_scripts.cpp"),
            Object(Matching, "game/script/string_scripts.cpp"),
            Object(Matching, "game/models/control_surface.cpp"),
            Object(Matching, "game/files/property_stream.cpp"),
            Object(Matching, "game/actors/floater.cpp"),
            Object(Matching, "game/actors/mover_setup.cpp"),
            Object(Matching, "game/actors/mover_motion.cpp"),
            Object(Matching, "game/actors/mover_ground_probes.cpp"),
            Object(Matching, "game/actors/mover_navigation.cpp"),
            Object(Matching, "game/actors/mover_save.cpp"),
            Object(Matching, "game/actors/mover_navigator.cpp"),
            Object(Matching, "game/paths/path_follower_setup.cpp"),
            Object(Matching, "game/paths/path_follower_motion.cpp"),
            Object(Matching, "game/devices/rope.cpp"),
            Object(Matching, "game/actors/simple_constructors.cpp"),
            Object(Matching, "game/actors/simple_setup.cpp"),
            Object(Matching, "game/actors/simple_transform.cpp"),
            Object(Matching, "game/actors/simple_update.cpp"),
            Object(Matching, "game/actors/simple_members.cpp"),
            Object(Matching, "game/math/matrix.cpp"),
            Object(Matching, "game/math/quaternion.cpp"),
            Object(Matching, "game/camera/banjo_camera.cpp"),
            Object(Matching, "game/camera/camera_mgr.cpp"),
            Object(Matching, "game/camera/camera_shake.cpp"),
            Object(Matching, "game/camera/cinematic_camera.cpp"),
            Object(Matching, "game/camera/engine_cameras.cpp"),
            Object(Matching, "game/collision/aabb_pairs.cpp"),
            Object(Matching, "game/collision/collision_mgr.cpp"),
            Object(Matching, "game/collision/query_cast.cpp"),
            Object(Matching, "game/collision/entity_contacts.cpp"),
            Object(Matching, "game/collision/ray_pairs.cpp"),
            Object(Matching, "game/collision/ray_mesh_debug_draw.cpp"),
            Object(Matching, "game/collision/obb_pair.cpp"),
            Object(Matching, "game/collision/obb_mesh_pair.cpp"),
            Object(Matching, "game/collision/static_box_tree.cpp"),
            Object(Matching, "game/collision/terrain_octree.cpp"),
            Object(Matching, "game/collision/query.cpp"),
            Object(Matching, "game/collision/sphere_pairs.cpp"),
            Object(Matching, "game/collision/static_stage.cpp"),
            Object(Matching, "game/collision/terrain_mesh.cpp"),
            Object(Matching, "game/collision/mesh_faces.cpp"),
            Object(Matching, "game/collision/pair_destructors.cpp"),
            Object(Matching, "game/graphics/fmv_queue.cpp"),
            Object(Matching, "game/graphics/movie_player.cpp"),
            Object(Matching, "game/physics/model_bone_chains.cpp"),
            Object(Matching, "game/actors/actor_setup.cpp"),
            Object(Matching, "game/actors/actor_model.cpp"),
            Object(Matching, "game/actors/actor_sounds.cpp"),
            Object(Matching, "game/actors/actor_voice.cpp"),
            Object(Matching, "game/actors/actor_list.cpp"),
            Object(Matching, "game/physics/bone_chain_constructor.cpp"),
            Object(Matching, "game/physics/bone_chain.cpp"),
            Object(Matching, "game/physics/protagonist_subgroup.cpp"),
            Object(Matching, "game/physics/protagonist_subgroup_2.cpp"),
            Object(Matching, "game/physics/protagonist_group.cpp"),
            Object(Matching, "game/physics/protagonist_subgroups.cpp"),
            Object(Matching, "game/physics/dynamic_bone_chain.cpp"),
            Object(Matching, "game/physics/bone_chain_simulation.cpp"),
            Object(Matching, "game/actors/protagonist_constructor.cpp"),
            Object(Matching, "game/actors/protagonist.cpp"),
            Object(Matching, "game/actors/protagonist_list.cpp"),
            Object(Matching, "game/actors/actor_mgr.cpp"),
            Object(Matching, "game/actors/actor_mgr_2.cpp"),
            Object(Matching, "game/actors/stage_entity.cpp"),
            Object(Matching, "game/collision/surface_types.cpp"),
            Object(Matching, "game/actors/actor_defaults.cpp"),
            Object(Matching, "game/collision/spatial_tree.cpp"),
            Object(Matching, "game/physics/bone_chain_box.cpp"),
            Object(Matching, "game/physics/physics_inlines.cpp"),
            Object(Matching, "game/sound/sound_manager.cpp"),
            Object(Matching, "game/sound/music_stream_queue.cpp"),
            Object(Matching, "game/sound/sound_listener.cpp"),
            Object(Matching, "game/sound/sound_bank.cpp"),
            Object(Matching, "game/sound/sound_driver.cpp"),
            Object(Matching, "game/sound/stream_queue.cpp"),
            Object(Matching, "game/sound/sound_driver_gcn.cpp"),
            Object(Matching, "game/sound/sound_driver_gcn_2.cpp"),
            Object(Matching, "game/sound/sound_channel.cpp"),
            Object(Matching, "game/sound/dvd_stream.cpp"),
            Object(Matching, "game/sound/ax_stream.cpp"),
            Object(Matching, "game/sound/ax_stream_2.cpp"),
            Object(Matching, "game/sound/sfx_players.cpp"),
            Object(Matching, "game/sound/sfx_player_voices.cpp"),
            Object(Matching, "game/sound/ambient_mixer.cpp"),
            Object(Matching, "game/sound/env_sound_sources.cpp"),
            Object(Matching, "game/sound/sfx_env_player_setup.cpp"),
            Object(Matching, "game/sound/sfx_env_player.cpp"),
            Object(Matching, "game/sound/fade_curves.cpp"),
            Object(Matching, "game/sound/voice_reclaim.cpp"),
            Object(Matching, "game/sound/voice_2d.cpp"),
            Object(Matching, "game/sound/voice_3d.cpp"),
            Object(Matching, "game/sound/voice.cpp"),
            Object(Matching, "game/sound/voice_playback.cpp"),
            Object(Matching, "game/sound/sound_group.cpp"),
            Object(Matching, "game/sound/voice_handle.cpp"),
            Object(Matching, "game/sound/doppler_occlusion.cpp"),
            Object(Matching, "game/sound/sound_defaults.cpp"),
            Object(Matching, "game/sound/sound_attenuation.cpp"),
            Object(Matching, "game/paths/path_manager.cpp"),
            Object(Matching, "game/paths/spline_path.cpp"),
            Object(Matching, "game/paths/bezier_path.cpp"),
            Object(Matching, "game/paths/copied_bezier_path.cpp"),
            Object(Matching, "game/models/instance_animation.cpp"),
            Object(Matching, "game/math/aabb.cpp"),
            Object(Matching, "game/camera/frustum.cpp"),
            Object(Matching, "game/camera/frustum_visibility.cpp"),
            Object(Matching, "game/graphics/render_system.cpp"),
            Object(Matching, "game/files/database_objects.cpp"),
            Object(Matching, "game/files/database_registry.cpp"),
            Object(Matching, "game/files/database_loader.cpp"),
            Object(Matching, "game/files/database_chunks.cpp"),
            Object(Matching, "game/graphics/instance.cpp"),
            Object(Matching, "game/graphics/instance_lights.cpp"),
            Object(Matching, "game/graphics/light_update.cpp"),
            Object(Matching, "game/physics/cloth.cpp"),
            Object(Matching, "game/models/secondary_model_set.cpp"),
            Object(Matching, "game/models/soft_body_settings.cpp"),
            Object(Matching, "game/models/animation_file.cpp"),
            Object(Matching, "game/graphics/scene_node.cpp"),
            Object(Matching, "game/world/scene_tree.cpp"),
            Object(Matching, "game/models/model_chunks.cpp"),
            Object(Matching, "game/files/database_chunks_2.cpp"),
            Object(Matching, "game/files/partition_volume_chunk.cpp"),
            Object(Matching, "game/models/attachers.cpp"),
            Object(Matching, "game/math/oscillators.cpp"),
            Object(Matching, "game/effects/forces.cpp"),
            Object(Matching, "game/graphics/scene_lights.cpp"),
            Object(Matching, "game/engine/render_pools.cpp"),
            Object(Matching, "game/script/event_names.cpp"),
            Object(Matching, "game/effects/particle_system.cpp"),
            Object(Matching, "game/effects/particle_manager.cpp"),
            Object(Matching, "game/effects/particle.cpp"),
            Object(Matching, "game/effects/particle_emitter.cpp"),
            Object(Matching, "game/effects/emitter_settings.cpp"),
            Object(Matching, "game/effects/particle_quads.cpp"),
            Object(Matching, "game/graphics/reflections.cpp"),
            Object(Matching, "game/graphics/render_settings.cpp"),
            Object(Matching, "game/graphics/frame_render.cpp"),
            Object(Matching, "game/graphics/screen_fade.cpp"),
            Object(Matching, "game/graphics/scene_mgr.cpp"),
            Object(Matching, "game/graphics/scene.cpp"),
            Object(Matching, "game/graphics/shadow_mgr.cpp"),
            Object(Matching, "game/graphics/screen_quads.cpp"),
            Object(Matching, "game/effects/swoosh_init.cpp"),
            Object(Matching, "game/effects/swoosh.cpp"),
            Object(Matching, "game/script/script_thread.cpp"),
            Object(Matching, "game/script/thread_state.cpp"),
            Object(Matching, "game/script/script_opcodes.cpp"),
            Object(Matching, "game/script/test_and_jump_opcodes.cpp"),
            Object(Matching, "game/script/push_and_pop_opcodes.cpp"),
            Object(Matching, "game/script/stack_opcodes.cpp"),
            Object(Matching, "game/script/channel_opcodes.cpp"),
            Object(Matching, "game/script/label_opcodes.cpp"),
            Object(Matching, "game/script/script_variables.cpp"),
            Object(Matching, "game/script/current_script.cpp"),
            Object(Matching, "game/models/animation_track.cpp"),
            Object(Matching, "game/models/skeleton.cpp"),
            Object(Matching, "game/models/anim_pose.cpp"),
            Object(Matching, "game/models/anim_player.cpp"),
            Object(Matching, "game/models/anim_mixer.cpp"),
            Object(Matching, "game/graphics/renderer_globals.cpp"),
            Object(Matching, "game/graphics/render_state.cpp"),
            Object(Matching, "game/graphics/texture_stage_state.cpp"),
            Object(Matching, "game/graphics/video.cpp"),
            Object(Matching, "game/graphics/view.cpp"),
            Object(Matching, "game/graphics/texture_mgr.cpp"),
            Object(Matching, "game/graphics/materials.cpp"),
            Object(Matching, "game/graphics/texture_render_targets.cpp"),
            Object(Matching, "game/graphics/vertex_stream.cpp"),
            Object(Matching, "game/graphics/matrix_stack_init.cpp"),
            Object(Matching, "game/graphics/matrix_stack.cpp"),
            Object(Matching, "game/graphics/hw_lights.cpp"),
            Object(Matching, "game/graphics/render_states.cpp"),
            Object(Matching, "game/graphics/tev_material.cpp"),
            Object(Matching, "game/graphics/proc_model.cpp"),
            Object(Matching, "game/graphics/texture_binds.cpp"),
            Object(Matching, "game/graphics/vertex_buffer.cpp"),
            Object(Matching, "game/collision/contact_points.cpp"),
            Object(Matching, "game/collision/ray_queries.cpp"),
            Object(Matching, "game/collision/zones.cpp"),
            Object(Matching, "game/engine/debug_windows.cpp"),
            Object(Matching, "game/menus/ui_animator.cpp"),
            Object(Matching, "game/menus/ui_animator_targets.cpp"),
            Object(Matching, "game/menus/font.cpp"),
            Object(Matching, "game/menus/button_hints.cpp"),
            Object(Matching, "game/menus/menu_screen.cpp"),
            Object(Matching, "game/menus/text_menu.cpp"),
            Object(Matching, "game/menus/debug_menu.cpp"),
            Object(Matching, "game/menus/debug_menu_items.cpp"),
            Object(Matching, "game/menus/ez_node.cpp"),
            Object(Matching, "game/menus/item_selector.cpp"),
            Object(Matching, "game/menus/item_selector_animation.cpp"),
            Object(Matching, "game/menus/menu_panel.cpp"),
            Object(Matching, "game/menus/menu_list_setup.cpp"),
            Object(Matching, "game/menus/menu_list_selection.cpp"),
            Object(Matching, "game/menus/message_panel.cpp"),
            Object(Matching, "game/menus/menu_item_anims.cpp"),
            Object(Matching, "game/menus/menu_item.cpp"),
            Object(Matching, "game/menus/menu_item_properties.cpp"),
            Object(Matching, "game/menus/menu_item_sprites.cpp"),
            Object(Matching, "game/menus/text_row_tree.cpp"),
            Object(Matching, "game/engine/printf_buffer.cpp"),
            Object(Matching, "game/engine/ez_string.cpp"),
            Object(Matching, "game/menus/text_item.cpp"),
            Object(Matching, "game/menus/text_item_style.cpp"),
            Object(Matching, "game/menus/text_effects.cpp"),
            Object(Matching, "game/menus/scrolling_text.cpp"),
            Object(Matching, "game/menus/debug_text_pager.cpp"),
            Object(Matching, "game/menus/debug_text_pager_input.cpp"),
            Object(Matching, "game/menus/window_frame.cpp"),
            Object(Matching, "game/menus/menu_inline_members.cpp"),
            Object(Matching, "game/world/water_mgr.cpp"),
            Object(Matching, "game/world/water_settings.cpp"),
            Object(Matching, "game/world/water_mesh.cpp"),
            Object(Matching, "game/world/water_path_mesh.cpp"),
            Object(Matching, "game/collision/collision_particles.cpp"),
            Object(Matching, "game/effects/ground_shadows.cpp"),
            Object(Matching, "game/math/noise_table.cpp"),
            Object(Matching, "game/effects/ground_decal_set.cpp"),
            Object(Matching, "game/effects/ground_decals.cpp"),
            Object(Matching, "game/graphics/light_glows.cpp"),
            Object(Matching, "game/effects/leaf_system.cpp"),
            Object(Matching, "game/graphics/lens_flare.cpp"),
            Object(Matching, "game/graphics/display_shake.cpp"),
            Object(Matching, "game/math/perlin_noise.cpp"),
            Object(Matching, "game/effects/leaf_body.cpp"),
            Object(Matching, "game/graphics/projection.cpp"),
            Object(Matching, "game/world/level_object_list_init.cpp"),
            Object(Matching, "game/world/level_object_list.cpp"),
            Object(Matching, "game/effects/tire_tracks.cpp"),
            Object(Matching, "game/world/world_lighting.cpp"),
            Object(Matching, "game/effects/screen_ripples.cpp"),
            Object(Matching, "game/fn_802FA7AC.cpp"),
            Object(Matching, "game/fn_802FA97C.cpp"),
            Object(Matching, "game/fn_802FA9B4.cpp"),
            Object(Matching, "game/fn_802FAB84.cpp"),
            Object(Matching, "game/fn_802FAD08.cpp"),
            Object(Matching, "game/fn_802FB12C.cpp"),
            Object(Matching, "game/fn_802FB7BC.cpp"),
            Object(Matching, "game/fn_802FB7F4.cpp"),
            Object(Matching, "game/fn_802FB828.cpp"),
            Object(Matching, "game/fn_802FB94C.cpp"),
            Object(Matching, "game/fn_802FB950.cpp"),
            Object(Matching, "game/fn_802FB98C.cpp"),
            Object(Matching, "game/fn_802FBA34.cpp"),
            Object(Matching, "game/fn_802FBA54.cpp"),
            Object(Matching, "game/fn_802FBA74.cpp"),
            Object(Matching, "game/fn_802FBC08.cpp"),
            Object(Matching, "game/fn_802FBDB4.cpp"),
            Object(Matching, "game/fn_802FC0DC.cpp"),
            Object(Matching, "game/fn_802FC184.cpp"),
            Object(Matching, "game/fn_802FC268.cpp"),
            Object(Matching, "game/fn_802FC2FC.cpp"),
            Object(Matching, "game/fn_802FC390.cpp"),
            Object(Matching, "game/fn_802FC418.cpp"),
            Object(Matching, "game/fn_802FC454.cpp"),
            Object(Matching, "game/fn_802FC504.cpp"),
            Object(Matching, "game/fn_802FC62C.cpp"),
            Object(Matching, "game/fn_802FC788.cpp"),
            Object(Matching, "game/fn_802FC7C8.cpp"),
            Object(Matching, "game/fn_802FC7E4.cpp"),
            Object(Matching, "game/fn_802FC844.cpp"),
            Object(Matching, "game/fn_802FC868.cpp"),
            Object(Matching, "game/fn_802FCAD8.cpp"),
            Object(Matching, "game/fn_802FCC64.cpp"),
            Object(Matching, "game/fn_802FD048.cpp"),
            Object(Matching, "game/fn_802FD238.cpp"),
            Object(Matching, "game/fn_802FD2C8.cpp"),
            Object(Matching, "game/fn_802FD370.cpp"),
            Object(Matching, "game/fn_802FDC60.cpp"),
            Object(Matching, "game/fn_802FDF04.cpp"),
            Object(Matching, "game/fn_802FDF9C.cpp"),
            Object(Matching, "game/fn_802FEF04.cpp"),
            Object(Matching, "game/fn_802FEF50.cpp"),
            Object(Matching, "game/fn_802FEFA4.cpp"),
            Object(Matching, "game/fn_802FF584.cpp"),
            Object(Matching, "game/fn_802FF5FC.cpp"),
            Object(Matching, "game/fn_802FF800.cpp"),
            Object(Matching, "game/fn_802FF9B0.cpp"),
            Object(Matching, "game/fn_802FFA9C.cpp"),
            Object(Matching, "game/world/water_pool.cpp"),
            Object(Matching, "game/world/water_pool_surface.cpp"),
            Object(Matching, "game/world/water_ripple.cpp"),
            Object(Matching, "game/world/water_pool_tree.cpp"),
            Object(Matching, "game/effects/sprite_effect.cpp"),
            Object(Matching, "game/collision/coll_part_table.cpp"),
            Object(Matching, "game/effects/effect_globals.cpp"),
            Object(Matching, "game/graphics/render_bounds.cpp"),
            Object(Matching, "game/world/water_mesh_cells.cpp"),
            Object(Matching, "game/effects/render_inlines.cpp"),
            Object(Matching, "game/effects/distortion.cpp"),
        ],
    },
    {
        # zlib 1.1.4 ("1.1.4" at 0x8037B2C8), unmodified C sources with TAK2 blocks for
        # what the game build dead-stripped or pooled (see src/zlib/zconf.h).
        "lib": "zlib",
        "mw_version": "ProDG/3.9.3",
        "cflags": [*cflags_prodg, "-I include/libc"],
        "progress_category": "game",
        "objects": [
            Object(Matching, "zlib/adler32.c"),
            Object(Matching, "zlib/compress.c"),
            Object(Matching, "zlib/deflate.c"),
            Object(Matching, "zlib/infblock.c"),
            Object(Matching, "zlib/infcodes.c"),
            Object(Matching, "zlib/inffast.c"),
            Object(Matching, "zlib/inflate.c"),
            Object(Matching, "zlib/inftrees.c"),
            Object(Matching, "zlib/infutil.c"),
            Object(Matching, "zlib/trees.c"),
            Object(Matching, "zlib/uncompr.c"),
            Object(Matching, "zlib/zutil.c"),
        ],
    },
]

# The other libraries are declared in one file each, which defines LIBS with the names below at hand.
for library in sorted((Path("config") / config.version / "libs").glob("*.py")):
    config.reconfig_deps.append(library)
    scope = {
        "Object": Object,
        "Matching": Matching,
        "NonMatching": NonMatching,
        "Equivalent": Equivalent,
        "cflags_prodg": cflags_prodg,
        "cflags_mwcc": cflags_base,
        "config": config,
    }
    config.libs += runpy.run_path(str(library), init_globals=scope)["LIBS"]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("sdk", "SDK Code"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
