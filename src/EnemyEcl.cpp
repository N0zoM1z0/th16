// The enemy-specific ECL instructions (300 and up). Instruction names are
// ExpHP's (th-re-data labels.json).
#include "Enemy.h"
#include "AnmManager.h"
#include "CriticalSections.h"
#include "EffectManager.h"
#include "EnemyManager.h"
#include "Globals.h"
#include "Gui.h"
#include "Item.h"
#include "PopupManager.h"
#include "SoundManager.h"
#include "BulletManager.h"
#include "Camera.h"
#include "Fog.h"
#include "GameThread.h"
#include "Laser.h"
#include <intrin.h>
#include <new>
#include "Player.h"
#include "Rng.h"
#include "ScreenEffect.h"
#include "Spellcard.h"
#include "Stage.h"
#include "Supervisor.h"
#include "ZunAngle.h"
#include "ZunAsm.h"
#include "ZunMath.h"

extern "C" const void *laser_infinite_vtable[];
#pragma comment(linker, "/alternatename:_laser_infinite_vtable=??_7LaserInfiniteInf@@6B@")

union EclFrontListResult
{
    i32 inserted;
    AnmId created;

    EclFrontListResult() {}
};

// Finish setup while the ANM manager is locked; carry the inserted ID
// across the unlock before returning the handle to the caller.
static __forceinline AnmId finish_locked_front_vm(AnmVm *vm, i32 &inserted)
{
    vm->run();
    vm->mode_of_create_child = ANM_CREATE_FRONT;
    i32 inserted_id = *g_AnmManager->insert_in_world_list_front(&inserted, vm);
    LEAVE_CS(CS_ANM_MANAGER);
    AnmId result;
    result.id = inserted_id;
    return result;
}

static __forceinline AnmVm *prepare_locked_front_vm(AnmLoaded *file, i32 script)
{
    ENTER_CS(CS_ANM_MANAGER);
    file->vm_count++;
    AnmVm *vm = g_AnmManager->allocate_vm();
    file->copy_vm(vm, script);
    vm->flags_hi |= ANM_VM_CREATED_BY_GAME;
    return vm;
}

// Positioned front-list VM creation used by ECL's positioned ANM instructions.
static __forceinline AnmId create_vm_front_at(AnmLoaded *file, i32 script, const Float3 *pos,
                                            f32 rotation, EclFrontListResult &storage)
{
    AnmVm *vm = prepare_locked_front_vm(file, script);
    i32 &inserted = *::new (&storage.inserted) i32;
    if (pos == NULL)
    {
        vm->entity_pos = Float3(0.0f, 0.0f, 0.0f);
    }
    else
    {
        vm->entity_pos = *pos;
    }
    vm->rotation.z = rotation;
    return finish_locked_front_vm(vm, inserted);
}

struct FrontVmPose
{
    Float3 position;
    f32 rotation;
};

static __forceinline AnmId create_vm_front_pose(AnmLoaded *file, i32 script, const FrontVmPose &pose,
                                               EclFrontListResult &storage)
{
    AnmVm *vm = prepare_locked_front_vm(file, script);
    i32 &inserted = *::new (&storage.inserted) i32;
    vm->entity_pos = pose.position;
    vm->rotation.z = pose.rotation;
    return finish_locked_front_vm(vm, inserted);
}

static_assert(offsetof(EnemyData, anm_ids) == 0x124, "ECL ANM id array offset");
static_assert(sizeof(BulletEx) == 0x2c, "ECL transform stride");
static_assert(sizeof(EnemyBulletShooter) == 0x380, "ECL shooter stride");
static_assert(offsetof(EnemyBulletShooter, ex) == 0x28, "ECL transform array offset");
static_assert(offsetof(EnemyData, bullet_props) + offsetof(EnemyBulletShooter, ex) == 0x5c0,
              "ECL transform array base");

static const f32 ecl_origin_threshold = 0.9f;
static const f32 ecl_die_distance_squared = 0.2f * 0.2f;
static const f32 ecl_die_default_angle = -ZUN_PI / 2;
static const f32 ecl_move_rand_quarter = 0.25f;
static const f32 ecl_move_rand_third = 3.0f;
static const f32 ecl_move_rand_pi = ZUN_PI;
static const f32 ecl_move_rand_half_pi = ZUN_PI / 2;
static const f32 ecl_move_rand_five_cents = 0.05f;
static const double ecl_move_rand_five_cents_double = 0.05;
static const f32 ecl_move_rand_neg_half_pi = -ZUN_PI / 2;
static const f32 ecl_move_rand_neg_half_pi_low = -ZUN_PI / 2 - 0.05f;
static const f32 ecl_move_rand_neg_half_pi_high = -ZUN_PI / 2 + 0.05f;
static const f32 ecl_move_rand_pos_half_pi_low = ZUN_PI / 2 - 0.05f;
static const f32 ecl_move_rand_pos_half_pi_high = ZUN_PI / 2 + 0.05f;
// pi - angle, wrapped: the direction mirrored about the vertical axis, for
// mirrored enemies (ENEMY_FLAG_MIRRORED).
static __forceinline f32 mirror_angle(f32 angle)
{
    return normalize_angle(ZUN_PI / 2 - normalize_angle(angle - ZUN_PI / 2));
}

extern EnemyFuncSetFunc const g_ecl_func_sets[3];
int __fastcall ecl_ext_damage_stored(EnemyData *enemy, int damage);
int __fastcall ecl_ext_damage_anm_hurtbox(EnemyData *enemy, int damage);

// The damage hooks ECL's flagExtDmg installs.
// GLOBAL: TH16 0x490eb4
extern EnemyExtDamageFunc const g_ecl_ext_damage_funcs[3] = {NULL, ecl_ext_damage_stored, ecl_ext_damage_anm_hurtbox};

// Only the null hit-check callback is defined in this version.
// GLOBAL: TH16 0x4a6dc4
EnemyHitCheckFunc g_ecl_unknown_634_funcs[1];

// This file's copy of sincosmul (ZunAsm.h; TH16 keeps one per object
// file).
// FUNCTION: TH16 0x426260
static void __fastcall enemy_ecl_sincosmul(Float2 *dst, f32 angle, f32 radius)
{
    ZUN_ASM_SINCOSMUL(dst, angle, radius);
}

// setNext: the life at which interrupt index fires and, unless the life is
// negative, its time and subroutine.
static inline void set_next(EnemyInf *enemy, int index, int life, int time, const char *sub)
{
    enemy->enemy.interrupts[index].life = life;
    if (life >= 0)
    {
        enemy->set_interrupt(index, time, sub);
    }
}

// The laser instructions and angleToPlayer, as forceinline helpers: the
// original has them inline in ecl_run_over_300.

static_assert(sizeof(EnemyBulletShooter) == 0x380, "ECL shooter stride");
static_assert(sizeof(BulletEx) == 0x2c, "ECL transform stride");
static_assert(offsetof(EnemyData, bullet_props) + offsetof(EnemyBulletShooter, ex) +
                  offsetof(BulletEx, c) == 0x5d8,
              "ECL transform c field offset");
static_assert(offsetof(EnemyBulletShooter, ex) == 0x28, "ECL transform array offset");

// The four laser parameter records are mutually exclusive ECL temporaries,
// so they share the original dispatcher's stack slot.
union EclLaserScratchStorage
{
    LaserInfiniteInner infinite;
    struct
    {
        u8 line_curve_prefix[0x20];
        union
        {
            LaserLineInner line;
            LaserCurveInner curve;
            struct
            {
                u32 beam_prefix;
                LaserBeamInner beam;
            } beam_slot;
        } finite;
    } finite_slots;

    EclLaserScratchStorage() {}
};
static_assert(alignof(EclLaserScratchStorage) == 4, "ECL scratch alignment");
static_assert(offsetof(EclLaserScratchStorage, finite_slots.finite.line) == 0x20,
              "line laser interior stack slot");
static_assert(offsetof(EclLaserScratchStorage, finite_slots.finite.curve) == 0x20,
              "curve laser interior stack slot");
static_assert(offsetof(EclLaserScratchStorage, finite_slots.finite.beam_slot.beam) == 0x24,
              "beam laser interior stack slot");
static_assert(offsetof(EclLaserScratchStorage, infinite) == 0,
              "infinite laser base stack slot");
static_assert(sizeof(EclLaserScratchStorage) == 0x378, "ECL typed laser scratch extent");

static __forceinline void copy_ex_and_get_shot_origin(
    EnemyData *enemy, i32 i, D3DXVECTOR3 *out, BulletEx *ex)
{
    memcpy(ex, enemy->bullet_props[i].ex, sizeof(enemy->bullet_props[i].ex));
    f32 x = enemy->bullet_mgr_offsets[i].x;
    f32 y = enemy->bullet_mgr_offsets[i].y;
    if (*(volatile f32 *)&enemy->bullet_mgr_origins[i].enabled > 0.9f)
    {
        out->z = 0.0f;
        x += enemy->bullet_mgr_origins[i].xy.x;
        y += enemy->bullet_mgr_origins[i].xy.y;
    }
    else
    {
        out->z = enemy->bullet_mgr_offsets[i].z + enemy->final_pos.pos.z;
        x += enemy->final_pos.pos.x;
        y += enemy->final_pos.pos.y;
    }
    out->x = x;
    out->y = y;
}

// Construct a returned handle in the caller's slot without allocating.
inline void *operator new(size_t, AnmId *slot) noexcept
{
    return slot;
}

// FUNCTION: TH16 0x41dcb0
int EnemyData::ecl_run_over_300()
{
    EnemyInf *const full_vm = full;
    const EclRawInstr *const instr = full_vm->context.current_context->current_instr();
    EclLaserScratchStorage scratch;
    // etOffsetRad, hitboxRect and angleToPlayer use this planar scratch.
    Float2 planar;
    // Positioned play and front-list replacement share one result word.
    EclFrontListResult front_list_id;
    switch ((i16)instr->opcode)
    {
    // enmCreateF and its variants: only without a boss.
    case ECL_OP_ENM_CREATE_F:
    case ECL_OP_ENM_CREATE_AF:
    case ECL_OP_ENM_CREATE_MF:
    case ECL_OP_ENM_CREATE_AMF:
        if (g_EnemyManager->get_boss(0) != NULL)
        {
            break;
        }
    // enmCreate, enmCreateA, enmCreateM, enmCreateAM, enmCreate321.
    case ECL_OP_ENM_CREATE:
    case ECL_OP_ENM_CREATE_A:
    case ECL_OP_ENM_CREATE_M:
    case ECL_OP_ENM_CREATE_AM:
    case ECL_OP_ENM_CREATE_321:
        ecl_enm_create();
        break;
    // anmSelect(file)
    case ECL_OP_ANM_SELECT:
    {
        EclRunContext *current_context =
            full->context.current_context;
        selected_anm_index = current_context->get_int_arg(0);
        break;
    }
    // moveSetMirror(mirrored)
    case ECL_OP_MOVE_SET_MIRROR:
        flag_bits.mirrored = full->context.current_context->get_int_arg(0);
        break;
    // lifeHide(hide)
    case ECL_OP_LIFE_HIDE:
        g_EnemyManager->inner.life_bar_hidden = full->context.current_context->get_int_arg(0);
        break;
    // zIndex(layer)
    case ECL_OP_Z_INDEX:
        anm_layers = full->context.current_context->get_int_arg(0);
        break;
    // hitSound(sound)
    case ECL_OP_HIT_SOUND:
        hit_sound = full->context.current_context->get_int_arg(0);
        break;
    // scoreAdd(points)
    case ECL_OP_SCORE_ADD:
    {
        i32 points = full->context.current_context->get_int_arg(0);
        g_Globals.add_to_score(points);
        g_PopupManager->generate_small_score_popup(&final_pos.pos, points, -1);
        break;
    }
    // anmSetSprite(slot, script)
    case ECL_OP_ANM_SET_SPRITE:
        ecl_anm_set_sprite();
        break;
    // anmMove(slot, x, y): the offset of a slot's VM.
    case ECL_OP_ANM_MOVE:
    {
        i32 slot = full->context.current_context->get_int_arg(0);
        anm_pos_array[slot].x = full->context.current_context->get_float_arg(EclFloatArgIndex{1});
        anm_pos_array[slot].y = full->context.current_context->get_float_arg(EclFloatArgIndex{2});
        anm_pos_array[slot].z = 0.0f;
        break;
    }
    // The instructions that change one of the enemy's VMs.
    case ECL_OP_ANM_ROTATE:
    case ECL_OP_ANM_COLOR:
    case ECL_OP_ANM_COLOR_TIME:
    case ECL_OP_ANM_ALPHA:
    case ECL_OP_ANM_ALPHA_TIME:
    case ECL_OP_ANM_SCALE:
    case ECL_OP_ANM_SCALE_TIME:
    case ECL_OP_ANM_ALPHA2:
    case ECL_OP_ANM_ALPHA2_TIME:
    case ECL_OP_ANM_POS_TIME:
    case ECL_OP_ANM_SCALE2:
    case ECL_OP_ANM_LAYER:
    case ECL_OP_ANM_BLEND_MODE:
        ecl_anm_vm_instr();
        break;
    // dieNow: immediately run the enemy death path.
    case ECL_OP_DIE_NOW:
        if (full->die())
        {
            return 1;
        }
        break;
    // enm323(file, script): the death animation.
    case ECL_OP_DEATH_ANM:
    {
        death_anm_index = full->context.current_context->get_int_arg(0);
        death_anm_script = full->context.current_context->get_int_arg(1);
        break;
    }
    // die: the death sound and animation without dying.
    case ECL_OP_DIE:
        if (death_sound >= 0)
        {
            g_SoundManager.play_sound_at_position(death_sound, final_pos.pos.x);
        }
        if (death_anm_script >= 0)
        {
            // A nearby hit uses the default downward angle. Otherwise point
            // the animation from the hit position toward the enemy.
            const Float3 *enemy_position = &final_pos.pos;
            f32 dy = last_damage_pos.y - enemy_position->y;
            f32 dx = last_damage_pos.x - enemy_position->x;
            f32 distance_squared = dy * dy + dx * dx;
            f32 angle;
            if (distance_squared < ecl_die_distance_squared)
            {
                angle = ecl_die_default_angle;
            }
            else
            {
                Float3 displacement = final_pos.pos - last_damage_pos;
                angle = zun_atan2f(displacement.y, displacement.x);
            }

            AnmLoaded *anm = g_EnemyManager->anim_statement_anms[death_anm_index];
            anm->create_vm(death_anm_script, &final_pos.pos, angle, 3, 0);
        }
        break;
    // enm322(index, value)
    case ECL_OP_ANM_PARENT:
        anm_parent_slot[full->context.current_context->get_int_arg(0)] = full->context.current_context->get_int_arg(1);
        break;
    // stageLogo
    case ECL_OP_STAGE_LOGO:
        show_stage_logo();
        break;
    // anmPlayPos(file, script, x, y, rotation)
    case ECL_OP_ANM_PLAY_POS:
    {
        // y is read before x as in the original (random variables draw from the replay RNG).
        f32 y = full->context.current_context->get_float_arg(EclFloatArgIndex{3});
        f32 x = full->context.current_context->get_float_arg(EclFloatArgIndex{2});
        Float3 offset(x, y, 0.0f);
        FrontVmPose pose;
        D3DXVec3Add(&pose.position, &final_pos.pos, &offset);
        pose.rotation = full->context.current_context->get_float_arg(EclFloatArgIndex{4});
        i32 script = full->context.current_context->get_int_arg(1);
        AnmLoaded *file = g_EnemyManager->anim_statement_anms[full->context.current_context->get_int_arg(0)];
        g_EffectManager->track(create_vm_front_pose(file, script, pose, front_list_id));
        break;
    }
    // anmPlay(file, script)
    case ECL_OP_ANM_PLAY:
    {
        i32 script = full->context.current_context->get_int_arg(1);
        AnmLoaded *file = g_EnemyManager->anim_statement_anms[full->context.current_context->get_int_arg(0)];
        g_EffectManager->track(create_vm_front_at(file, script, &final_pos.pos, 0.0f, front_list_id));
        break;
    }
    // anmPlayHigh(file, script): creates a VM at the enemy's current position.
    case ECL_OP_ANM_PLAY_HIGH:
    {
        i32 script = full->context.current_context->get_int_arg(1);
        i32 file_index = full->context.current_context->get_int_arg(0);
        AnmLoaded *file = g_EnemyManager->anim_statement_anms[file_index];
        g_EffectManager->track(file->create_vm(script, &final_pos.pos, 0.0f, -1, 0));
        break;
    }
    // anmPlayAbs(file, script): creates a VM at the origin on the front list.
    case ECL_OP_ANM_PLAY_ABS:
    {
        i32 file_index = full->context.current_context->get_int_arg(0);
        i32 script = full->context.current_context->get_int_arg(1);
        AnmLoaded *file = g_EnemyManager->anim_statement_anms[file_index];
        g_EffectManager->track(file->create_vm_front(script, -1, NULL));
        break;
    }
    // anmPlayPrewarm(file, script, frames): create the VM, then run it for some
    // frames at once.
    case ECL_OP_ANM_PLAY_PREWARM:
    {
        i32 file_index = full->context.current_context->get_int_arg(0);
        i32 script = full->context.current_context->get_int_arg(1);
        AnmLoaded *file = g_EnemyManager->anim_statement_anms[file_index];
        AnmId id = file->create_vm_front(script, -1, NULL);
        g_EffectManager->track(id);
        AnmVm *vm = id.find_or_clear();
        for (i32 i = 0; i < full->context.current_context->get_int_arg(2); i++)
        {
            vm->run();
        }
        break;
    }
    // anmPlayRotate(file, script, rotation)
    case ECL_OP_ANM_PLAY_ROTATE:
    {
        i32 script = full->context.current_context->get_int_arg(1);
        AnmLoaded *file = g_EnemyManager->anim_statement_anms[full->context.current_context->get_int_arg(0)];
        const Float3 *position = &final_pos.pos;
        AnmVm *created = prepare_locked_front_vm(file, script);
        if (position == NULL)
        {
            created->entity_pos = Float3(0.0f, 0.0f, 0.0f);
        }
        else
        {
            created->entity_pos = *position;
        }
        // Start unrotated; apply the requested angle after the first run.
        created->rotation.z = 0.0f;
        AnmId id = finish_locked_front_vm(created, *::new (&front_list_id.inserted) i32);
        AnmVm *vm = id.find_or_clear();
        if (vm != NULL)
        {
            vm->entity_pos = final_pos.pos;
            vm->rotation.z = full->context.current_context->get_float_arg(EclFloatArgIndex{2});
            vm->flags_lo |= ANM_VM_ROTATION_CHANGED;
        }
        g_EffectManager->track(id);
        break;
    }
    // createTrackedEffect(effect)
    case ECL_OP_CREATE_TRACKED_EFFECT:
    {
        i32 effect = full->context.current_context->get_int_arg(0);
        g_EffectManager->create_tracked(effect, &final_pos.pos, 0);
        break;
    }
    // anmSetMain(slot, script): replace a slot and, for slot 0, establish
    // the directional main animation and its sprite bounds.
    case ECL_OP_ANM_SET_MAIN:
    {
        i32 slot = full->context.current_context->get_int_arg(0);
        i32 script = full->context.current_context->get_int_arg(1);
        AnmId &selected_vm = anm_ids[slot];

        g_AnmManager->delete_vm(selected_vm);
        selected_vm.id = 0;

        AnmLoaded *file = g_EnemyManager->anim_statement_anms[selected_anm_index];
        selected_vm = *::new (&front_list_id.created) AnmId(file->create_vm_front(script, anm_layers + 7, file));
        AnmVm *vm = selected_vm.find_or_clear();

        if (slot == 0)
        {
            final_sprite_size.x = vm->sprite_size.y * vm->scale.y;
            final_sprite_size.y = vm->sprite_size.x * vm->scale.x;
        }
        if (flags_low & ENEMY_FLAG_INTANGIBLE)
        {
            selected_vm.hide_tree();
        }
        if (slot == 0)
        {
            flags_low |= ENEMY_FLAG_DIRECTIONAL_ANM;
            anm_set_main = script;
            anm_slot_0_script = script;
            anm_direction = 0;
            anm_slot_0_anm_index = selected_anm_index;
        }
        break;
    }
    // anmReset: restore the main script in slot 0 and stop directional
    // animation switching.
    case ECL_OP_ANM_RESET:
    {
        g_AnmManager->delete_vm(anm_ids[0]);
        anm_ids[0].id = 0;

        AnmLoaded *file = g_EnemyManager->anim_statement_anms[selected_anm_index];
        anm_ids[0] = *::new (&front_list_id.created) AnmId(file->create_vm_front(anm_set_main, anm_layers + 7, file));

        flags_low &= ~ENEMY_FLAG_DIRECTIONAL_ANM;
        anm_slot_0_script = anm_set_main;
        anm_slot_0_anm_index = selected_anm_index;
        anm_direction = 0;
        break;
    }
    // anmSelectedPlay(slot): play the first alternate script of the current
    // main ANM, retaining the visibility state of the enemy.
    case ECL_OP_ANM_SELECTED_PLAY:
    {
        i32 slot = full->context.current_context->get_int_arg(0);
        AnmId &selected_vm = anm_ids[slot];
        g_AnmManager->delete_vm(selected_vm);
        selected_vm.id = 0;

        AnmLoaded *file = g_EnemyManager->anim_statement_anms[selected_anm_index];
        selected_vm = *::new (&front_list_id.created) AnmId(file->create_vm_front(anm_set_main + 5, anm_layers + 7, file));
        AnmVm *vm = selected_vm.find_or_clear();
        if (slot == 0)
        {
            final_sprite_size.x = vm->sprite_size.y * vm->scale.y;
            final_sprite_size.y = vm->sprite_size.x * vm->scale.x;
        }
        if (flags_low & ENEMY_FLAG_INTANGIBLE)
        {
            selected_vm.hide_tree();
        }
        break;
    }
    // anmPlayAlternate(slot, n): play the saved main script when n is negative;
    // otherwise select its n-th alternate, starting at script + 5.
    case ECL_OP_ANM_PLAY_ALTERNATE:
    {
        i32 slot = full->context.current_context->get_int_arg(0);
        i32 n = full->context.current_context->get_int_arg(1);
        AnmId &id = anm_ids[slot];
        g_AnmManager->delete_vm(id);
        id.id = 0;
        AnmLoaded *anm = g_EnemyManager->anim_statement_anms[selected_anm_index];
        i32 layer = anm_layers + 7;
        if (n >= 0)
        {
            id = *::new (&front_list_id.created) AnmId(anm->create_vm_front(anm_set_main + 5 + n, layer, anm));
        }
        else
        {
            id = *::new (&front_list_id.created) AnmId(anm->create_vm_front(anm_set_main, layer, anm));
        }
        AnmVm *vm = id.find_or_clear();
        if (slot == 0)
        {
            final_sprite_size.x = vm->scale.y * vm->sprite_size.y;
            final_sprite_size.y = vm->scale.x * vm->sprite_size.x;
        }
        if (flags_low & ENEMY_FLAG_INTANGIBLE)
        {
            id.hide_tree();
        }
        break;
    }
    // anmSwitch(slot, interrupt): interrupt the VM and its direct children.
    case ECL_OP_ANM_SWITCH:
    {
        i32 slot = full->context.current_context->get_int_arg(0);
        i32 interrupt = full->context.current_context->get_int_arg(1);
        AnmManager::interrupt_tree(anm_ids[slot], (i16)interrupt);
        break;
    }
    // moveReset: folds rel_pos into abs_pos and stops all movement.
    case ECL_OP_MOVE_RESET:
        D3DXVec3Add(&abs_pos.pos, &rel_pos.pos, &abs_pos.pos);
        rel_pos.pos = g_zero_vec;
        rel_pos.speed = 0.0f;
        abs_pos.speed = 0.0f;
        rel_pos.velocity = g_zero_vec;
        abs_pos.velocity = g_zero_vec;
        (*(volatile u32 *)&rel_pos.flags) &= ~POSVEL_MODE_MASK;
        abs_pos.flags &= ~POSVEL_MODE_MASK;
        abs_pos_i.end_time = 0;
        rel_pos_i.end_time = 0;
        abs_angle_i.end_time = 0;
        rel_angle_i.end_time = 0;
        abs_speed_i.end_time = 0;
        rel_speed_i.end_time = 0;
        abs_radial_dist_i.end_time = 0;
        rel_radial_dist_i.end_time = 0;
        abs_ellipse_i.end_time = 0;
        rel_ellipse_i.end_time = 0;
        break;
    // movePos(x, y), movePosRel(x, y): -999999 keeps a coordinate.
    case ECL_OP_MOVE_POS:
    case ECL_OP_MOVE_POS_REL:
    {
        PosVel *pos_vel = instr->opcode == ECL_OP_MOVE_POS ? &abs_pos : &rel_pos;
        f32 x = full->context.current_context->get_float_arg(EclFloatArgIndex{0});
        f32 y = full->context.current_context->get_float_arg(EclFloatArgIndex{1});
        if (x > -999999.0)
        {
            pos_vel->pos.x = x;
        }
        if (y > -999999.0)
        {
            pos_vel->pos.y = y;
        }
        pos_vel->flags &= ~POSVEL_MODE_MASK;
        // The original combines relative displacement first, then absolute position.
        final_pos.pos = Float3(rel_pos.pos.x + abs_pos.pos.x,
                               rel_pos.pos.y + abs_pos.pos.y,
                               rel_pos.pos.z + abs_pos.pos.z);
        update_final_pos();
        break;
    }
    // movePos3d(x, y, z), movePos3dRel(x, y, z): moves by the offset.
    case ECL_OP_MOVE_POS_3D:
    case ECL_OP_MOVE_POS_3D_REL:
    {
        PosVel *pos_vel = instr->opcode == ECL_OP_MOVE_POS_3D ? &abs_pos : &rel_pos;
        f32 *position_x = &pos_vel->pos.x;
        f32 *position_y = &pos_vel->pos.y;
        f32 x = full->context.current_context->get_float_arg(EclFloatArgIndex{0});
        f32 y = full->context.current_context->get_float_arg(EclFloatArgIndex{1});
        f32 z = full->context.current_context->get_float_arg(EclFloatArgIndex{2});
        *position_x += x;
        *position_y += y;
        pos_vel->pos.z = z + pos_vel->pos.z;
        update_final_pos();
        break;
    }
    // movePosTime(time, mode, x, y) and movePosRelTime; 436/437 move by an
    // offset (mirrored with the enemy).
    case ECL_OP_MOVE_POS_TIME:
    case ECL_OP_MOVE_POS_REL_TIME:
    case ECL_OP_MOVE_POS_TIME_OFFSET:
    case ECL_OP_MOVE_POS_REL_TIME_OFFSET:
    {
        PosVel EnemyData::*position_member;
        if (instr->opcode == ECL_OP_MOVE_POS_TIME || instr->opcode == ECL_OP_MOVE_POS_TIME_OFFSET)
        {
            position_member = &EnemyData::abs_pos;
        }
        else
        {
            position_member = &EnemyData::rel_pos;
        }
        InterpStrange1 EnemyData::*position_interp_member;
        if (instr->opcode == ECL_OP_MOVE_POS_TIME || instr->opcode == ECL_OP_MOVE_POS_TIME_OFFSET)
        {
            position_interp_member = &EnemyData::abs_pos_i;
        }
        else
        {
            position_interp_member = &EnemyData::rel_pos_i;
        }
        PosVel *pos_vel = &(this->*position_member);
        InterpStrange1 *position_interp = &(this->*position_interp_member);

        f32 goal_x = full->context.current_context->get_float_arg(EclFloatArgIndex{2});
        f32 goal_y = full->context.current_context->get_float_arg(EclFloatArgIndex{3});
        if (full->context.current_context->get_int_arg(0) <= 0)
        {
            position_interp->end_time = 0;
            break;
        }

        if (instr->opcode == ECL_OP_MOVE_POS_TIME_OFFSET ||
            instr->opcode == ECL_OP_MOVE_POS_REL_TIME_OFFSET)
        {
            f32 current_x = pos_vel->pos.x;
            if (!(flags_low & ENEMY_FLAG_MIRRORED))
            {
                goal_x = current_x + goal_x;
            }
            else
            {
                goal_x = current_x - goal_x;
            }
            goal_y = pos_vel->pos.y + goal_y;
        }

        position_interp->end_time = full->context.current_context->get_int_arg(0);
        position_interp->bezier_1 = g_zero_vec;
        position_interp->bezier_2 = g_zero_vec;
        InterpMode mode = static_cast<InterpMode>(full->context.current_context->get_int_arg(1));
        position_interp->axis_flags &= ~INTERP_STRANGE_PER_AXIS;
        Float3 initial = pos_vel->pos;
        position_interp->method_for_3d = mode;
        position_interp->initial = initial;
        f32 final_goal_y = goal_y > -999999.0 ? goal_y : pos_vel->pos.y;
        f32 final_goal_x = goal_x > -999999.0 ? goal_x : pos_vel->pos.x;
        position_interp->goal = Float3(final_goal_x, final_goal_y, 0.0f);
        position_interp->reset_timer();
        pos_vel->flags &= ~POSVEL_MODE_MASK;
        break;
    }
    // moveCurve(time, mode_x, mode_y, x, y) and its variants: separate
    // modes for x and y.
    case ECL_OP_MOVE_CURVE:
    case ECL_OP_MOVE_CURVE_REL:
    case ECL_OP_MOVE_CURVE_OFFSET:
    case ECL_OP_MOVE_CURVE_REL_OFFSET:
    {
        PosVel EnemyData::*pos_vel_member = instr->opcode == ECL_OP_MOVE_CURVE || instr->opcode == ECL_OP_MOVE_CURVE_OFFSET
                                 ? &EnemyData::abs_pos : &EnemyData::rel_pos;
        InterpStrange1 *interp = instr->opcode == ECL_OP_MOVE_CURVE || instr->opcode == ECL_OP_MOVE_CURVE_OFFSET
                                    ? &abs_pos_i : &rel_pos_i;
        f32 x = full->context.current_context->get_float_arg(EclFloatArgIndex{3});
        f32 y = full->context.current_context->get_float_arg(EclFloatArgIndex{4});
        if (full->context.current_context->get_int_arg(0) <= 0)
        {
            interp->end_time = 0;
            break;
        }
        PosVel *pos_vel = &(this->*pos_vel_member);
        if (instr->opcode == ECL_OP_MOVE_CURVE_OFFSET || instr->opcode == ECL_OP_MOVE_CURVE_REL_OFFSET)
        {
            f32 current_x = pos_vel->pos.x;
            if (!(flags_low & ENEMY_FLAG_MIRRORED))
            {
                current_x += x;
            }
            else
            {
                current_x -= x;
            }
            x = current_x;
            y = pos_vel->pos.y + y;
        }
        interp->end_time = full->context.current_context->get_int_arg(0);
        interp->bezier_1 = g_zero_vec;
        interp->bezier_2 = g_zero_vec;
        InterpMode mode_x = static_cast<InterpMode>(full->context.current_context->get_int_arg(1));
        interp->axis_flags |= INTERP_STRANGE_PER_AXIS;
        interp->method_for_1d = mode_x;
        InterpMode mode_y = static_cast<InterpMode>(full->context.current_context->get_int_arg(2));
        interp->axis_flags |= INTERP_STRANGE_PER_AXIS;
        Float3 initial = pos_vel->pos;
        interp->method_for_1d_y = mode_y;
        interp->initial = initial;
        f32 goal_y = y > -999999.0 ? y : pos_vel->pos.y;
        f32 goal_x = x > -999999.0 ? x : pos_vel->pos.x;
        interp->goal = Float3(goal_x, goal_y, 0.0f);
        interp->reset_timer();
        pos_vel->flags &= ~POSVEL_MODE_MASK;
        break;
    }
    // moveBezier(time, b1x, b1y, x, y, b2x, b2y), moveBezierRel
    case ECL_OP_MOVE_BEZIER:
    case ECL_OP_MOVE_BEZIER_REL:
    {
        PosVel EnemyData::*pos_vel_member = instr->opcode == ECL_OP_MOVE_BEZIER ? &EnemyData::abs_pos : &EnemyData::rel_pos;
        InterpStrange1 *interp = instr->opcode == ECL_OP_MOVE_BEZIER ? &abs_pos_i : &rel_pos_i;
        f32 x = full->context.current_context->get_float_arg(EclFloatArgIndex{3});
        f32 y = full->context.current_context->get_float_arg(EclFloatArgIndex{4});
        const f32 b1x = full->context.current_context->get_float_arg(EclFloatArgIndex{1});
        const f32 b1y = full->context.current_context->get_float_arg(EclFloatArgIndex{2});
        const Float3 bezier_1(b1x, b1y, 0.0f);
        const f32 b2x = full->context.current_context->get_float_arg(EclFloatArgIndex{5});
        const f32 b2y = full->context.current_context->get_float_arg(EclFloatArgIndex{6});
        const Float3 bezier_2(b2x, b2y, 0.0f);
        interp->end_time = full->context.current_context->get_int_arg(0);
        interp->bezier_1 = bezier_1;
        interp->bezier_2 = bezier_2;
        interp->method_for_3d = INTERP_BEZIER;
        interp->axis_flags &= ~INTERP_STRANGE_PER_AXIS;
        PosVel *pos_vel = &(this->*pos_vel_member);
        interp->initial = pos_vel->pos;
        f32 goal_y = y > -999999.0 ? y : pos_vel->pos.y;
        f32 goal_x = x > -999999.0 ? x : pos_vel->pos.x;
        interp->goal = Float3(goal_x, goal_y, 0.0f);
        interp->reset_timer();
        pos_vel->flags &= ~POSVEL_MODE_MASK;
        break;
    }
    // moveVel(angle, speed) and the relative and
    // no-mirror (428, 430) forms. -999999 keeps the current value.
    case ECL_OP_MOVE_VEL:
    case ECL_OP_MOVE_VEL_REL:
    case ECL_OP_MOVE_VEL_NM:
    case ECL_OP_MOVE_VEL_REL_NM:
    {
        PosVel *pv = (instr->opcode == ECL_OP_MOVE_VEL || instr->opcode == ECL_OP_MOVE_VEL_NM)
                         ? &abs_pos
                         : &rel_pos;
        f32 angle = full->context.current_context->get_float_arg(EclFloatArgIndex{0});
        f32 speed = full->context.current_context->get_float_arg(EclFloatArgIndex{1});
        if (angle > -999999.0)
        {
            if ((flags_low & ENEMY_FLAG_MIRRORED) &&
                (instr->opcode == ECL_OP_MOVE_VEL || instr->opcode == ECL_OP_MOVE_VEL_REL))
            {
                angle = mirror_angle(angle);
            }
            pv->set_angle(angle);
        }
        if (speed > -999999.0)
        {
            pv->speed = speed;
        }
        pv->flags &= ~POSVEL_MODE_MASK;
        break;
    }
    // moveVelTime(time, mode, angle, speed). With mode 7
    // (constant velocity) angle and speed are per-frame changes instead.
    case ECL_OP_MOVE_VEL_TIME:
    case ECL_OP_MOVE_VEL_REL_TIME:
    case ECL_OP_MOVE_VEL_TIME_NM:
    case ECL_OP_MOVE_VEL_REL_TIME_NM:
    {
        PosVel *pv = (instr->opcode == ECL_OP_MOVE_VEL_TIME || instr->opcode == ECL_OP_MOVE_VEL_TIME_NM)
                                  ? &abs_pos
                                  : &rel_pos;
        InterpFloat *angle_i = (instr->opcode == ECL_OP_MOVE_VEL_TIME || instr->opcode == ECL_OP_MOVE_VEL_TIME_NM)
                                   ? &abs_angle_i
                                   : &rel_angle_i;
        InterpFloat *speed_i = (instr->opcode == ECL_OP_MOVE_VEL_TIME || instr->opcode == ECL_OP_MOVE_VEL_TIME_NM)
                                   ? &abs_speed_i
                                   : &rel_speed_i;
        f32 angle = full->context.current_context->get_float_arg(EclFloatArgIndex{2});
        f32 speed = full->context.current_context->get_float_arg(EclFloatArgIndex{3});
        if (full->context.current_context->get_int_arg(0) <= 0)
        {
            angle_i->end_time = 0;
            speed_i->end_time = 0;
            break;
        }
        const InterpMode mode = static_cast<InterpMode>(full->context.current_context->get_int_arg(1));
        f32 goal_speed;
        if (mode != INTERP_CONSTANT_VELOCITY)
        {
            if (angle > -999999.0)
            {
                if ((flags_low & ENEMY_FLAG_MIRRORED) &&
                    (instr->opcode == ECL_OP_MOVE_VEL_TIME ||
                     instr->opcode == ECL_OP_MOVE_VEL_REL_TIME))
                {
                    angle = mirror_angle(angle);
                }
            }
            else
            {
                angle = pv->angle.value;
            }
            if (!(speed > -999999.0))
            {
                speed = pv->speed;
            }
            goal_speed = speed;
        }
        else
        {
            if (angle > -999999.0)
            {
                angle = ((flags_low & ENEMY_FLAG_MIRRORED) &&
                         (instr->opcode == ECL_OP_MOVE_VEL_TIME ||
                          instr->opcode == ECL_OP_MOVE_VEL_REL_TIME)) ? -angle : angle;
            }
            else
            {
                angle = 0.0f;
            }
            goal_speed = speed > -999999.0 ? speed : 0.0f;
        }

        f32 initial_angle = pv->angle.value;
        const f32 initial_speed = pv->speed;
        if (zun_fabsf(initial_angle - angle) >= ZUN_PI)
        {
            if (angle > initial_angle)
            {
                initial_angle += ZUN_2PI;
            }
            else
            {
                angle += ZUN_2PI;
            }
        }

        // The two interpolators each read their own duration, then write
        // initial, duration, method, tangents and goal before resetting.
        const i32 angle_duration = full->context.current_context->get_int_arg(0);
        angle_i->initial = initial_angle;
        angle_i->end_time = angle_duration;
        angle_i->method = mode;
        angle_i->bezier_1 = 0.0f;
        angle_i->bezier_2 = 0.0f;
        angle_i->goal = angle;
        angle_i->reset();

        const i32 speed_duration = get_int_arg(0);
        speed_i->initial = initial_speed;
        speed_i->end_time = speed_duration;
        speed_i->method = mode;
        speed_i->bezier_1 = 0.0f;
        speed_i->bezier_2 = 0.0f;
        speed_i->goal = goal_speed;
        speed_i->reset();

        pv->flags &= ~POSVEL_MODE_MASK;
        break;
    }
    // moveAngle(angle). Mirrored whenever the flag is set.
    case ECL_OP_MOVE_ANGLE:
    case ECL_OP_MOVE_ANGLE_REL:
    {
        PosVel *pv = instr->opcode == ECL_OP_MOVE_ANGLE ? &abs_pos : &rel_pos;
        f32 angle = get_float_arg(EclFloatArgIndex{0});
        if (flags_low & ENEMY_FLAG_MIRRORED)
        {
            angle = mirror_angle(angle);
        }
        pv->set_angle(angle);
        pv->flags &= ~POSVEL_MODE_MASK;
        break;
    }
    // moveAngleTime(time, mode, angle).
    case ECL_OP_MOVE_ANGLE_TIME:
    case ECL_OP_MOVE_ANGLE_REL_TIME:
    {
        PosVel *pv = instr->opcode == ECL_OP_MOVE_ANGLE_TIME ? &abs_pos : &rel_pos;
        InterpFloat *angle_i = instr->opcode == ECL_OP_MOVE_ANGLE_TIME ? &abs_angle_i : &rel_angle_i;
        f32 angle = get_float_arg(EclFloatArgIndex{2});
        if (get_int_arg(0) <= 0)
        {
            angle_i->end_time = 0;
            break;
        }
        InterpMode mode = static_cast<InterpMode>(get_int_arg(1));
        if (mode != INTERP_CONSTANT_VELOCITY)
        {
            if (angle > -999999.0)
            {
                if ((flags_low & ENEMY_FLAG_MIRRORED) && (instr->opcode == ECL_OP_MOVE_ANGLE_TIME || instr->opcode == ECL_OP_MOVE_ANGLE_REL_TIME))
                {
                    angle = mirror_angle(angle);
                    *(volatile f32 *)&angle = angle;
                }
                else
                {
                    *(volatile f32 *)&angle = angle;
                }
            }
            else
            {
                angle = pv->angle.value;
                *(volatile f32 *)&angle = angle;
            }
        }
        else
        {
            if (angle > -999999.0)
            {
                if ((flags_low & ENEMY_FLAG_MIRRORED) && (instr->opcode == ECL_OP_MOVE_ANGLE_TIME || instr->opcode == ECL_OP_MOVE_ANGLE_REL_TIME))
                {
                    angle = -angle;
                }
            }
            else
            {
                angle = 0.0f;
            }
        }
        f32 initial = pv->angle.value;
        // The goal as an offset from the current angle, the short way round.
        if (angle - initial > ZUN_PI)
        {
            angle -= initial + ZUN_2PI;
        }
        else if (initial - angle > ZUN_PI)
        {
            angle -= initial - ZUN_2PI;
        }
        else
        {
            angle -= initial;
        }
        angle_i->end_time = get_int_arg(0);
        angle_i->method = mode;
        angle_i->bezier_1 = 0.0f;
        angle_i->bezier_2 = 0.0f;
        angle_i->initial = initial;
        angle_i->goal = angle + initial;
        angle_i->reset();
        pv->flags &= ~POSVEL_MODE_MASK;
        break;
    }
    // moveSpeed(speed).
    case ECL_OP_MOVE_SPEED:
    case ECL_OP_MOVE_SPEED_REL:
    {
        PosVel *pv = instr->opcode == ECL_OP_MOVE_SPEED ? &abs_pos : &rel_pos;
        f32 speed = get_float_arg(EclFloatArgIndex{0});
        if (speed > -999999.0)
        {
            pv->speed = speed;
        }
        pv->flags &= ~POSVEL_MODE_MASK;
        break;
    }
    // moveSpeedTime(time, mode, speed).
    case ECL_OP_MOVE_SPEED_TIME:
    case ECL_OP_MOVE_SPEED_REL_TIME:
    {
        PosVel *pv = instr->opcode == ECL_OP_MOVE_SPEED_TIME ? &abs_pos : &rel_pos;
        InterpFloat *speed_i = instr->opcode == ECL_OP_MOVE_SPEED_TIME ? &abs_speed_i : &rel_speed_i;
        f32 speed = get_float_arg(EclFloatArgIndex{2});
        f32 initial = pv->speed;
        if (get_int_arg(0) <= 0)
        {
            speed_i->end_time = 0;
            break;
        }
        InterpMode mode = static_cast<InterpMode>(get_int_arg(1));
        f32 goal = speed;
        if (mode != INTERP_CONSTANT_VELOCITY)
        {
            goal = speed > -999999.0 ? speed : pv->speed;
        }
        else if (!(speed > -999999.0))
        {
            goal = 0.0f;
        }
        i32 duration = get_int_arg(0);
        speed_i->initial = initial;
        speed_i->end_time = duration;
        speed_i->method = mode;
        speed_i->bezier_1 = 0.0f;
        speed_i->bezier_2 = 0.0f;
        speed_i->goal = goal;
        speed_i->reset();
        pv->flags &= ~POSVEL_MODE_MASK;
        break;
    }
    // moveCircle(angle, angular speed, radius, radial speed),
    // around the current position unless already circling.
    case ECL_OP_MOVE_CIRCLE:
    case ECL_OP_MOVE_CIRCLE_REL:
    {
        PosVel *pv = instr->opcode == ECL_OP_MOVE_CIRCLE ? &abs_pos : &rel_pos;
        f32 angle = get_float_arg(EclFloatArgIndex{0});
        f32 speed = get_float_arg(EclFloatArgIndex{1});
        f32 radius = get_float_arg(EclFloatArgIndex{2});
        f32 radial_speed = get_float_arg(EclFloatArgIndex{3});
        if ((pv->flags & POSVEL_MODE_MASK) != POSVEL_MODE_CIRCLE)
        {
            pv->velocity = pv->pos;
        }
        if (angle > -999999.0)
        {
            pv->set_angle(angle);
        }
        if (speed > -999999.0)
        {
            pv->speed = speed;
        }
        if (radius > -999999.0)
        {
            pv->radial.distance = radius;
        }
        if (radial_speed > -999999.0)
        {
            pv->radial.speed = radial_speed;
        }
        pv->flags = pv->flags & ~POSVEL_MODE_MASK | POSVEL_MODE_CIRCLE;
        pv->step_from_center();
        update_final_pos();
        break;
    }
    // moveCircleTime(time, mode, angular speed, radius, radial
    // speed).
    case ECL_OP_MOVE_CIRCLE_TIME:
    case ECL_OP_MOVE_CIRCLE_REL_TIME:
    {
        PosVel *pv = instr->opcode == ECL_OP_MOVE_CIRCLE_TIME ? &abs_pos : &rel_pos;
        InterpFloat *speed_i = instr->opcode == ECL_OP_MOVE_CIRCLE_TIME ? &abs_speed_i : &rel_speed_i;
        InterpFloat2 *radial_i = instr->opcode == ECL_OP_MOVE_CIRCLE_TIME ? &abs_radial_dist_i : &rel_radial_dist_i;
        f32 speed = get_float_arg(EclFloatArgIndex{2});
        f32 radius = get_float_arg(EclFloatArgIndex{3});
        f32 radial_speed = get_float_arg(EclFloatArgIndex{4});
        speed = speed > -999999.0 ? speed : pv->speed;
        f32 initial_speed = pv->speed;
        if (!(radial_speed > -999999.0))
        {
            radial_speed = pv->radial.speed;
        }
        f32 goal_radius;
        if (radius > -999999.0)
        {
            goal_radius = radius;
        }
        else
        {
            goal_radius = pv->radial.distance;
        }
        f32 initial_radius = pv->radial.distance;
        f32 initial_radial_speed = pv->radial.speed;
        struct
        {
            Float2 goal;
            Float2 initial;
        } radial = {
            Float2(goal_radius, radial_speed),
            Float2(initial_radius, initial_radial_speed),
        };

        i32 time = get_int_arg(0);
        InterpMode mode = static_cast<InterpMode>(get_int_arg(1));
        if (time <= 0)
        {
            speed_i->end_time = 0;
            radial_i->end_time = 0;
            break;
        }
        speed_i->start(time, mode, initial_speed, speed);
        radial_i->end_time = time;
        radial_i->bezier_1 = g_zero_vec2;
        radial_i->bezier_2 = g_zero_vec2;
        radial_i->method = mode;
        radial_i->initial = radial.initial;
        radial_i->goal = radial.goal;
        radial_i->reset_timer();
        pv->flags = pv->flags & ~POSVEL_MODE_MASK | POSVEL_MODE_CIRCLE;
        pv->step_from_center();
        update_final_pos();
        break;
    }
    // moveAdd (ExpHP): sets the center of circular and elliptic
    // movement.
    case ECL_OP_MOVE_ADD:
    case ECL_OP_MOVE_ADD_REL:
    {
        PosVel *pv = instr->opcode == ECL_OP_MOVE_ADD ? &abs_pos : &rel_pos;
        f32 x = get_float_arg(EclFloatArgIndex{0});
        f32 y = get_float_arg(EclFloatArgIndex{1});
        if (x > -999999.0)
        {
            pv->velocity.x = x;
        }
        if (y > -999999.0)
        {
            pv->velocity.y = y;
        }
        pv->step_from_center();
        update_final_pos();
    }
    // No break in the original: 418 and 419 go on into moveEllipse.
    // moveEllipse(angle, angular speed, radius, radial speed,
    // ellipse angle, ellipse ratio).
    case ECL_OP_MOVE_ELLIPSE:
    case ECL_OP_MOVE_ELLIPSE_REL:
    {
        PosVel *pv = instr->opcode == ECL_OP_MOVE_ELLIPSE ? &abs_pos : &rel_pos;
        f32 angle = get_float_arg(EclFloatArgIndex{0});
        f32 speed = get_float_arg(EclFloatArgIndex{1});
        f32 radius = get_float_arg(EclFloatArgIndex{2});
        f32 radial_speed = get_float_arg(EclFloatArgIndex{3});
        f32 ellipse_angle = get_float_arg(EclFloatArgIndex{4});
        f32 ellipse_ratio = get_float_arg(EclFloatArgIndex{5});
        if ((pv->flags & POSVEL_MODE_MASK) != POSVEL_MODE_CIRCLE)
        {
            pv->velocity = pv->pos;
        }
        if (angle > -999999.0)
        {
            pv->set_angle(angle);
        }
        if (speed > -999999.0)
        {
            pv->speed = speed;
        }
        if (radius > -999999.0)
        {
            pv->radial.distance = radius;
        }
        if (radial_speed > -999999.0)
        {
            pv->radial.speed = radial_speed;
        }
        if (ellipse_angle > -999999.0)
        {
            pv->set_ellipse_angle(ellipse_angle);
        }
        if (ellipse_ratio > -999999.0)
        {
            pv->ellipse_ratio = ellipse_ratio;
        }
        pv->flags = pv->flags & ~POSVEL_MODE_MASK | POSVEL_MODE_ELLIPSE;
        pv->step_from_center();
        update_final_pos();
        break;
    }
    // moveEllipseTime(time, mode, angular speed, radius, radial
    // speed, ellipse angle, ellipse ratio). Always restarts around the
    // current position.
    case ECL_OP_MOVE_ELLIPSE_TIME:
    case ECL_OP_MOVE_ELLIPSE_REL_TIME:
    {
        PosVel *pv = instr->opcode == ECL_OP_MOVE_ELLIPSE_TIME ? &abs_pos : &rel_pos;
        InterpFloat *speed_i = instr->opcode == ECL_OP_MOVE_ELLIPSE_TIME ? &abs_speed_i : &rel_speed_i;
        InterpFloat2 *radial_i = instr->opcode == ECL_OP_MOVE_ELLIPSE_TIME ? &abs_radial_dist_i : &rel_radial_dist_i;
        InterpFloat2 *ellipse_i = instr->opcode == ECL_OP_MOVE_ELLIPSE_TIME ? &abs_ellipse_i : &rel_ellipse_i;
        f32 speed = get_float_arg(EclFloatArgIndex{2});
        f32 radius = get_float_arg(EclFloatArgIndex{3});
        f32 radial_speed = get_float_arg(EclFloatArgIndex{4});
        f32 ellipse_angle = get_float_arg(EclFloatArgIndex{5});
        f32 ellipse_ratio = get_float_arg(EclFloatArgIndex{6});
        speed = speed > -999999.0 ? speed : pv->speed;
        f32 initial_speed = pv->speed;
        Float2 radial_goal(radius > -999999.0 ? radius : pv->radial.distance,
                           radial_speed > -999999.0 ? radial_speed : pv->radial.speed);
        Float2 radial_initial(pv->radial.distance, pv->radial.speed);
        Float2 ellipse_goal(ellipse_angle > -999999.0 ? ellipse_angle : pv->ellipse_angle.value,
                            ellipse_ratio > -999999.0 ? ellipse_ratio : pv->ellipse_ratio);
        Float2 ellipse_initial(pv->ellipse_angle.value, pv->ellipse_ratio);
        i32 time = get_int_arg(0);
        InterpMode mode = static_cast<InterpMode>(get_int_arg(1));
        if (time <= 0)
        {
            speed_i->end_time = 0;
            radial_i->end_time = 0;
            ellipse_i->end_time = 0;
            break;
        }
        speed_i->start(time, mode, initial_speed, speed);
        radial_i->start(time, mode, radial_initial, radial_goal);

        ellipse_i->start(time, mode, ellipse_initial, ellipse_goal);
        pv->velocity = pv->pos;
        pv->flags = pv->flags & ~POSVEL_MODE_MASK | POSVEL_MODE_ELLIPSE;
        pv->step_from_center();
        update_final_pos();
        break;
    }
    // moveBoss(): jumps to the boss.
    case ECL_OP_MOVE_BOSS:
        abs_pos.pos = g_EnemyManager->get_boss(0)->enemy.final_pos.pos;
        break;
    // moveBossRel().
    case ECL_OP_MOVE_BOSS_REL:
        rel_pos.pos = g_EnemyManager->get_boss(0)->enemy.final_pos.pos;
        break;
    // moveEnm(enemy id): jumps to another enemy.
    case ECL_OP_MOVE_ENM:
        abs_pos.pos = g_EnemyManager->find_enemy_by_id(get_int_arg(0))->enemy.final_pos.pos;
        break;
    // moveEnmRel(enemy id).
    case ECL_OP_MOVE_ENM_REL:
        rel_pos.pos = g_EnemyManager->find_enemy_by_id(get_int_arg(0))->enemy.final_pos.pos;
        break;
    // moveLimit(x, y, width, height): keeps final_pos inside the
    // rectangle (see update_final_pos).
    case ECL_OP_MOVE_LIMIT:
        flag_bits.move_limit = 1;
        move_limit_center.x = get_float_arg(EclFloatArgIndex{0});
        move_limit_center.y = get_float_arg(EclFloatArgIndex{1});
        move_limit_size.x = get_float_arg(EclFloatArgIndex{2});
        move_limit_size.y = get_float_arg(EclFloatArgIndex{3});
        break;
    // moveLimitReset().
    case ECL_OP_MOVE_LIMIT_RESET:
        flag_bits.move_limit = 0;
        break;
    // etProtectRange(radius), kept squared.
    case ECL_OP_ET_PROTECT_RANGE:
    {
        f32 range = get_float_arg(EclFloatArgIndex{0});
        et_protect_range = range * range;
        break;
    }

    // moveRand(time, mode, speed) and moveRandRel: choose a direction
    // that keeps the enemy inside its movement limit, then slow to a stop.
    case ECL_OP_MOVE_RAND:
    case ECL_OP_MOVE_RAND_REL:
    {
        PosVel *pv = instr->opcode == ECL_OP_MOVE_RAND ? &abs_pos : &rel_pos;
        InterpFloat *angle_i = instr->opcode == ECL_OP_MOVE_RAND ? &abs_angle_i : &rel_angle_i;
        InterpFloat *speed_i = instr->opcode == ECL_OP_MOVE_RAND ? &abs_speed_i : &rel_speed_i;

        const f32 half_width = move_limit_size.x * ecl_move_rand_quarter;
        const f32 current_x = final_pos.pos.x;
        const f32 center_x = move_limit_center.x;
        const f32 left = center_x - half_width;
        const f32 right = center_x + half_width;
        f32 angle;
        if (left > current_x)
        {
            angle = g_replay_safe_rng.randf_neg_1_to_1_times_pi() / ecl_move_rand_third;
        }
        else
        {
            if (right < current_x)
            {
                angle = g_replay_safe_rng.randf_neg_1_to_1_times_pi() / ecl_move_rand_third;
                angle += ecl_move_rand_pi;
                angle = normalize_angle(angle);
            }
            else
            {
                const f32 player_x = g_Player->inner.pos.x;
                if (player_x > current_x)
                {
                    angle = g_replay_safe_rng.randf_neg_1_to_1_times_pi() * ecl_move_rand_quarter;
                    if (g_replay_safe_rng.rand_u16() % 3 == 0)
                    {
                        angle += ecl_move_rand_pi;
                    }
                }
                else
                {
                    angle = g_replay_safe_rng.randf_neg_1_to_1_times_pi() * ecl_move_rand_quarter;
                    if (g_replay_safe_rng.rand_u16() % 3 != 0)
                    {
                        angle += ecl_move_rand_pi;
                    }
                }
            }
        }

        const f32 current_y = final_pos.pos.y;
        const f32 half_height = move_limit_size.y * ecl_move_rand_quarter;
        const f32 center_y = move_limit_center.y;
        const f32 lower = center_y - half_height;
        if (lower > current_y)
        {
            angle = zun_fabsf(angle);
        }
        else
        {
            const f32 upper = center_y + half_height;
            if (current_y > upper)
            {
                angle = -zun_fabsf(angle);
            }
        }

        f32 negative_vertical_distance = zun_fabsf(angle + ecl_move_rand_half_pi);
        if (negative_vertical_distance < ecl_move_rand_five_cents)
        {
            angle = (ecl_move_rand_neg_half_pi > angle) ? ecl_move_rand_neg_half_pi_low
                                                        : ecl_move_rand_neg_half_pi_high;
        }
        else
        {
            f32 positive_vertical_distance = zun_fabsf(angle - ecl_move_rand_half_pi);
            if (positive_vertical_distance < ecl_move_rand_five_cents_double)
            {
                angle = (ecl_move_rand_half_pi > angle) ? ecl_move_rand_pos_half_pi_low
                                                        : ecl_move_rand_pos_half_pi_high;
            }
        }

        InterpMode mode = static_cast<InterpMode>(get_int_arg(1));
        f32 speed = get_float_arg(EclFloatArgIndex{2});

        angle_i->end_time = get_int_arg(0);
        angle_i->method = mode;
        angle_i->bezier_1 = 0.0f;
        angle_i->bezier_2 = 0.0f;
        angle_i->initial = angle;
        angle_i->goal = angle;
        angle_i->reset();

        speed_i->end_time = get_int_arg(0);
        // The original writes the mode to angle_i again, not speed_i.
        angle_i->method = mode;
        speed_i->bezier_1 = 0.0f;
        speed_i->bezier_2 = 0.0f;
        speed_i->initial = speed;
        speed_i->goal = 0.0f;
        speed_i->reset();

        pv->flags &= ~POSVEL_MODE_MASK;
        break;
    }
    // lifeMarker(index, life, color): a marker on the boss life bar.
    case ECL_OP_LIFE_MARKER:
    {
        // The target loads life.maximum before fetching the color, ratio and
        // marker-life arguments, in that order.
        i32 maximum = life.maximum;
        i32 color = get_int_arg(2);
        f32 ratio = get_float_arg(EclFloatArgIndex{1}) / maximum;
        i32 marker_life = get_int_arg(0);
        const i32 boss_id = own_boss_id;
        Gui &gui = *g_Gui;
        gui.set_boss_life_marker(boss_id, marker_life, ratio, color);
        break;
    }
    // funcSet(index): a per-frame hook (g_ecl_func_sets).
    case ECL_OP_FUNC_SET:
        func_from_ecl_func_set = g_ecl_func_sets[get_int_arg(0)];
        is_func_set_2 = 0;
        break;
    // funcSet2(index): the same, flagged as the second kind.
    case ECL_OP_FUNC_SET2:
        func_from_ecl_func_set = g_ecl_func_sets[get_int_arg(0)];
        is_func_set_2 = 1;
        break;
    // flagExtDmg(index): a damage hook.
    case ECL_OP_FLAG_EXT_DMG:
        func_from_ecl_flag_ext_dmg = g_ecl_ext_damage_funcs[get_int_arg(0)];
        break;
    // setHitCheckCallback(index): overrides ordinary player collision testing.
    case ECL_OP_SET_HIT_CHECK_CALLBACK:
        hit_check_callback = g_ecl_unknown_634_funcs[get_int_arg(0)];
        break;
    // funcCall(index): runs a hook of g_ecl_func_sets once.
    case ECL_OP_FUNC_CALL:
        g_ecl_func_sets[get_int_arg(0)](this);
        break;
    // setHurtbox(w, h). The first call also counts the enemy as spawned in
    // the chapter.
    case ECL_OP_SET_HURTBOX:
        hurtbox_size.x = get_float_arg(EclFloatArgIndex{0});
        hurtbox_size.y = get_float_arg(EclFloatArgIndex{1});
        if (chapter_count == 0)
        {
            chapter_count = 1;
            g_Globals.enemies_spawned_in_chapter++;
        }
        break;
    // setHitbox(w, h)
    case ECL_OP_SET_HITBOX:
        hitbox_size.x = get_float_arg(EclFloatArgIndex{0});
        hitbox_size.y = get_float_arg(EclFloatArgIndex{1});
        break;
    // chapterCount(count): how many enemies this one counts as in the chapter
    // statistics.
    case ECL_OP_CHAPTER_COUNT:
        if (chapter_count == 0)
        {
            chapter_count = get_int_arg(0);
            if (chapter_count > 0)
            {
                g_Globals.enemies_spawned_in_chapter += chapter_count;
            }
        }
        else if (chapter_count == 1)
        {
            chapter_count = get_int_arg(0);
            g_Globals.enemies_spawned_in_chapter += chapter_count - 1;
        }
        break;
    // countDestroyed(): counts the enemy as destroyed now.
    case ECL_OP_COUNT_DESTROYED:
        if (chapter_count != 0 && own_chapter == g_Globals.chapter)
        {
            g_Globals.enemies_destroyed_in_chapter += chapter_count;
            chapter_count = 0;
        }
        break;
    // rectHitbox(on)
    case ECL_OP_RECT_HITBOX:
        flag_bits.rect_hitbox = get_int_arg(0);
        break;
    // setRotation(angle): sets rotation.
    case ECL_OP_SET_ROTATION:
        rotation = get_float_arg(EclFloatArgIndex{0});
        break;
    // bombInvuln(multiplier): damage taken from bombs.
    case ECL_OP_BOMB_INVULN:
        bomb_damage_multiplier = get_float_arg(EclFloatArgIndex{0});
        break;
    // flagSet(flags)
    case ECL_OP_FLAG_SET:
        flags_low |= get_int_arg(0);
        if (flag_bits.intangible)
        {
            for (i32 i = 0; i < 16; i++)
            {
                anm_ids[i].hide_tree();
            }
        }
        break;
    // flagClear(flags)
    case ECL_OP_FLAG_CLEAR:
        flags_low &= ~get_int_arg(0);
        if (!flag_bits.intangible)
        {
            for (i32 i = 0; i < 16; i++)
            {
                anm_ids[i].show_tree();
            }
        }
        break;
    // dropClear(): forgets the extra drops except the season items.
    case ECL_OP_DROP_CLEAR:
    {
        i32 season_items = drops.extra_counts[ITEM_SEASON - 1];
        memset(drops.extra_counts, 0, sizeof(drops.extra_counts));
        drops.extra_counts[ITEM_SEASON - 1] = season_items;
        break;
    }
    // dropExtra(item_type, count)
    case ECL_OP_DROP_EXTRA:
    {
        i32 type = get_int_arg(0);
        drops.extra_counts[type - 1] = get_int_arg(1);
        break;
    }
    // dropArea(w, h)
    case ECL_OP_DROP_AREA:
    {
        f32 w = get_float_arg(EclFloatArgIndex{0});
        f32 h = get_float_arg(EclFloatArgIndex{1});
        drops.area.x = w;
        drops.area.y = h;
        break;
    }
    // dropItems(): drops everything now (not in spell practice). Season
    // items shrink with the bonus timer, as in EnemyInf::die.
    case ECL_OP_DROP_ITEMS:
        if (g_Globals.flags_45c_fields.game_mode == GAME_MODE_SPELL_PRACTICE)
        {
            break;
        }
        if (drop_season.bonus_timer.current <= 0)
        {
            drops.extra_counts[ITEM_SEASON - 1] = drop_season.min_count;
        }
        else
        {
            drops.extra_counts[ITEM_SEASON - 1] =
                (drops.extra_counts[ITEM_SEASON - 1] - drop_season.min_count) * drop_season.bonus_timer.current /
                    drop_season.max_time +
                drop_season.min_count;
        }
    // dropItemsAnyMode(): drops everything now, in any mode.
    case ECL_OP_DROP_ITEMS_ANY_MODE:
        drops.eject_all_drops(&final_pos.pos);
        break;
    // dropMain(item_type)
    case ECL_OP_DROP_MAIN:
        drops.main_type = static_cast<ItemType>(get_int_arg(0));
        break;
    // lifeSet(life)
    case ECL_OP_LIFE_SET:
    {
        i32 value = get_int_arg(0);
        life.current = value;
        life.maximum = value;
        life.remaining_for_cur_attack = value;
        if (flags_low & ENEMY_FLAG_BOSS)
        {
            flag_bits.big_life = 1;
        }
        life.current_scaled_by_seven = value * 7;
        break;
    }
    // lifeNow(life)
    case ECL_OP_LIFE_NOW:
    {
        i32 value = get_int_arg(0);
        life.current = value;
        life.current_scaled_by_seven = value * 7;
        break;
    }
    // setBoss(id): makes this enemy boss id, or stops being a boss if id
    // is negative.
    case ECL_OP_SET_BOSS:
    {
        i32 boss_id = get_int_arg(0);
        g_EnemyManager->set_life_bar_hidden(0);
        if (boss_id < 0)
        {
            if (flags_low & ENEMY_FLAG_BOSS)
            {
                g_EnemyManager->inner.boss_ids[own_boss_id] = 0;
            }
            flags_low &= ~ENEMY_FLAG_BOSS;
        }
        else
        {
            flags_low |= ENEMY_FLAG_BOSS;
            g_EnemyManager->set_boss_id(boss_id, full);
            own_boss_id = boss_id;
        }
        break;
    }
    // setInvuln(time)
    case ECL_OP_SET_INVULN:
        set_invuln.set_value(get_int_arg(0));
        break;
    // noHitboxTime(time): no hitbox for a while.
    case ECL_OP_NO_HITBOX_TIME:
        no_hitbox_dur.set_value(get_int_arg(0));
        break;
    // killGroup(value): kills the enemies whose kill_group is value.
    // Calling via the typed function pointer preserves the native stdcall
    // boundary used by this function and the other entry points.
    case ECL_OP_KILL_GROUP:
    {
        void (__stdcall *kill_group)(i32) = &EnemyManager::kill_all_in_group;
        kill_group(get_int_arg(0));
        break;
    }
    // killAllNoDeath(): kills every enemy without running set_death.
    case ECL_OP_KILL_ALL_NO_DEATH:
        EnemyManager::kill_all_no_set_death();
        break;
    // diffI(var, easy, normal, hard, lunatic)
    case ECL_OP_DIFF_I:
    {
        i32 easy = get_int_arg(1);
        i32 normal = get_int_arg(2);
        i32 hard = get_int_arg(3);
        i32 lunatic = get_int_arg(4);
        switch (g_Globals.difficulty)
        {
        case DIFFICULTY_EASY:
            *get_int_arg_ptr(0) = easy;
            break;
        case DIFFICULTY_NORMAL:
            *get_int_arg_ptr(0) = normal;
            break;
        case DIFFICULTY_HARD:
            *get_int_arg_ptr(0) = hard;
            break;
        case DIFFICULTY_LUNATIC:
            *get_int_arg_ptr(0) = lunatic;
            break;
        default:
            *get_int_arg_ptr(0) = lunatic;
            break;
        }
        break;
    }
    // diffF(var, easy, normal, hard, lunatic)
    case ECL_OP_DIFF_F:
    {
        f32 easy = get_float_arg(EclFloatArgIndex{1});
        f32 normal = get_float_arg(EclFloatArgIndex{2});
        f32 hard = get_float_arg(EclFloatArgIndex{3});
        f32 lunatic = get_float_arg(EclFloatArgIndex{4});
        switch (g_Globals.difficulty)
        {
        case DIFFICULTY_EASY:
            *get_float_arg_ptr(0) = easy;
            break;
        case DIFFICULTY_NORMAL:
            *get_float_arg_ptr(0) = normal;
            break;
        case DIFFICULTY_HARD:
            *get_float_arg_ptr(0) = hard;
            break;
        case DIFFICULTY_LUNATIC:
            *get_float_arg_ptr(0) = lunatic;
            break;
        default:
            *get_float_arg_ptr(0) = lunatic;
            break;
        }
        break;
    }
    // etNew(slot): resets a bullet shooter to one 2.0 speed bullet.
    case ECL_OP_ET_NEW:
    {
        i32 slot = get_int_arg(0);
        memset(&bullet_props[slot], 0, sizeof(EnemyBulletShooter));
        bullet_props[slot].ang_aim = 0.0f;
        bullet_props[slot].spd1 = 2.0f;
        bullet_props[slot].count = 1;
        bullet_props[slot].layers = 1;
        bullet_props[slot].shot_sfx = 21;
        bullet_props[slot].shot_transform_sfx = 38;
        bullet_props[slot].sfx_flags = 0x23;
        bullet_mgr_offsets[slot].x = 0.0f;
        bullet_mgr_offsets[slot].y = 0.0f;
        bullet_mgr_origins[slot].xy.x = 0.0f;
        bullet_mgr_origins[slot].xy.y = 0.0f;
        bullet_mgr_origins[slot].enabled = 0.0f;
        et_ex_index[slot] = 0;
        break;
    }
    // etCopy(dst, src)
    case ECL_OP_ET_COPY:
    {
        i32 dst = get_int_arg(0);
        i32 src = get_int_arg(1);
        bullet_props[dst] = bullet_props[src];
        bullet_mgr_offsets[dst] = bullet_mgr_offsets[src];
        bullet_mgr_origins[dst] = bullet_mgr_origins[src];
        break;
    }
    // etOn(slot): fires from an absolute origin when set, otherwise from
    // the enemy's final position; both forms include the slot offset.
    case ECL_OP_ET_ON:
    {
        i32 slot = get_int_arg(0);
        if (bullet_mgr_origins[slot].enabled > 0.9f)
        {
            Float3 origin(bullet_mgr_origins[slot].xy.x, bullet_mgr_origins[slot].xy.y, 0.0f);
            bullet_props[slot].pos = origin + bullet_mgr_offsets[slot];
            bullet_props[slot].pos.z = 0.0f;
        }
        else
        {
            const Float3 &offset = bullet_mgr_offsets[slot];
            const f32 x = offset.x;
            const f32 z = offset.z;
            bullet_props[slot].pos = Float3(x + final_pos.pos.x, offset.y + final_pos.pos.y,
                                           z + final_pos.pos.z);
        }
        BulletManager *manager = g_BulletManager;
        manager->et_protect_range = et_protect_range;
        manager->shoot_bullets(&bullet_props[slot]);
        g_BulletManager->et_protect_range = 0.0f;
        break;
    }
    // etSprite(slot, type, color)
    case ECL_OP_ET_SPRITE:
    {
        i32 slot = get_int_arg(0);
        bullet_props[slot].type = get_int_arg(1);
        bullet_props[slot].color = get_int_arg(2);
        break;
    }
    // etOffset(slot, x, y)
    case ECL_OP_ET_OFFSET:
    {
        i32 slot = get_int_arg(0);
        bullet_mgr_offsets[slot].x = get_float_arg(EclFloatArgIndex{1});
        bullet_mgr_offsets[slot].y = get_float_arg(EclFloatArgIndex{2});
        break;
    }
    // etOffsetRad(slot, angle, dist)
    case ECL_OP_ET_OFFSET_RAD:
    {
        i32 slot = get_int_arg(0);
        f32 angle = get_float_arg(EclFloatArgIndex{1});
        enemy_ecl_sincosmul(&planar, angle, get_float_arg(EclFloatArgIndex{2}));
        bullet_mgr_offsets[slot].x = planar.x;
        bullet_mgr_offsets[slot].y = planar.y;
        break;
    }
    // etDist(slot, dist)
    case ECL_OP_ET_DIST:
    {
        i32 slot = get_int_arg(0);
        bullet_props[slot].distance = get_float_arg(EclFloatArgIndex{1});
        break;
    }
    // etOffsetAbs(slot, x, y): fire from an absolute position; x below
    // -990 goes back to firing from the enemy.
    case ECL_OP_ET_OFFSET_ABS:
    {
        i32 slot = get_int_arg(0);
        bullet_mgr_origins[slot].xy.x = get_float_arg(EclFloatArgIndex{1});
        bullet_mgr_origins[slot].xy.y = get_float_arg(EclFloatArgIndex{2});
        if (-990.0f > bullet_mgr_origins[slot].xy.x)
        {
            bullet_mgr_origins[slot].enabled = 0.0f;
        }
        else
        {
            bullet_mgr_origins[slot].enabled = 1.0f;
        }
        break;
    }
    // etAngle(slot, aim, spread)
    case ECL_OP_ET_ANGLE:
    {
        i32 slot = get_int_arg(0);
        bullet_props[slot].ang_aim = get_float_arg(EclFloatArgIndex{1});
        bullet_props[slot].ang_bullet_dist = get_float_arg(EclFloatArgIndex{2});
        break;
    }
    // etSpeed(slot, speed1, speed2)
    case ECL_OP_ET_SPEED:
    {
        i32 slot = get_int_arg(0);
        bullet_props[slot].spd1 = get_float_arg(EclFloatArgIndex{1});
        bullet_props[slot].spd2 = get_float_arg(EclFloatArgIndex{2});
        break;
    }
    // etCount(slot, count, layers)
    case ECL_OP_ET_COUNT:
    {
        i32 slot = get_int_arg(0);
        bullet_props[slot].count = get_int_arg(1);
        bullet_props[slot].layers = get_int_arg(2);
        break;
    }
    // etSpeedD(slot, speed1 x4, speed2 x4): etSpeed per difficulty.
    case ECL_OP_ET_SPEED_D:
    {
        i32 slot = get_int_arg(0);
        bullet_props[slot].spd1 = (g_Globals.difficulty == DIFFICULTY_EASY ? get_float_arg(EclFloatArgIndex{1}) :
             g_Globals.difficulty == DIFFICULTY_NORMAL ? get_float_arg(EclFloatArgIndex{2}) :
             g_Globals.difficulty == DIFFICULTY_HARD ? get_float_arg(EclFloatArgIndex{3}) : get_float_arg(EclFloatArgIndex{4}));
        bullet_props[slot].spd2 = (g_Globals.difficulty == DIFFICULTY_EASY ? get_float_arg(EclFloatArgIndex{5}) :
             g_Globals.difficulty == DIFFICULTY_NORMAL ? get_float_arg(EclFloatArgIndex{6}) :
             g_Globals.difficulty == DIFFICULTY_HARD ? get_float_arg(EclFloatArgIndex{7}) : get_float_arg(EclFloatArgIndex{8}));
        break;
    }
    // etCountD(slot, count x4, layers x4): etCount per difficulty.
    case ECL_OP_ET_COUNT_D:
    {
        i32 slot = get_int_arg(0);
        bullet_props[slot].count = (g_Globals.difficulty == DIFFICULTY_EASY ? static_cast<u16>(get_int_arg(1)) :
             g_Globals.difficulty == DIFFICULTY_NORMAL ? static_cast<u16>(get_int_arg(2)) :
             g_Globals.difficulty == DIFFICULTY_HARD ? static_cast<u16>(get_int_arg(3)) : static_cast<u16>(get_int_arg(4)));
        bullet_props[slot].layers = (g_Globals.difficulty == DIFFICULTY_EASY ? static_cast<u16>(get_int_arg(5)) :
             g_Globals.difficulty == DIFFICULTY_NORMAL ? static_cast<u16>(get_int_arg(6)) :
             g_Globals.difficulty == DIFFICULTY_HARD ? static_cast<u16>(get_int_arg(7)) : static_cast<u16>(get_int_arg(8)));
        break;
    }
    // etSpeedR3(slot, speed1, speed2 x3): etSpeed by rank (low, mid, high).
    case ECL_OP_ET_SPEED_R3:
    {
        i32 slot = get_int_arg(0);
        if (g_Globals.rank >= 512)
        {
            bullet_props[slot].spd1 = get_float_arg(EclFloatArgIndex{5});
            bullet_props[slot].spd2 = get_float_arg(EclFloatArgIndex{6});
        }
        else if (g_Globals.rank >= -512)
        {
            bullet_props[slot].spd1 = get_float_arg(EclFloatArgIndex{3});
            bullet_props[slot].spd2 = get_float_arg(EclFloatArgIndex{4});
        }
        else
        {
            bullet_props[slot].spd1 = get_float_arg(EclFloatArgIndex{1});
            bullet_props[slot].spd2 = get_float_arg(EclFloatArgIndex{2});
        }
        break;
    }
    // etSpeedR5(slot, speed1, speed2 x5): etSpeed by rank in five steps.
    case ECL_OP_ET_SPEED_R5:
    {
        i32 slot = get_int_arg(0);
        if (g_Globals.rank >= 600)
        {
            bullet_props[slot].spd1 = get_float_arg(EclFloatArgIndex{9});
            bullet_props[slot].spd2 = get_float_arg(EclFloatArgIndex{10});
        }
        else if (g_Globals.rank >= 200)
        {
            bullet_props[slot].spd1 = get_float_arg(EclFloatArgIndex{7});
            bullet_props[slot].spd2 = get_float_arg(EclFloatArgIndex{8});
        }
        else if (g_Globals.rank >= -200)
        {
            bullet_props[slot].spd1 = get_float_arg(EclFloatArgIndex{5});
            bullet_props[slot].spd2 = get_float_arg(EclFloatArgIndex{6});
        }
        else if (g_Globals.rank >= -600)
        {
            bullet_props[slot].spd1 = get_float_arg(EclFloatArgIndex{3});
            bullet_props[slot].spd2 = get_float_arg(EclFloatArgIndex{4});
        }
        else
        {
            bullet_props[slot].spd1 = get_float_arg(EclFloatArgIndex{1});
            bullet_props[slot].spd2 = get_float_arg(EclFloatArgIndex{2});
        }
        break;
    }
    // etSpeedR2(slot, speed1, speed2 at rank -1024, then at rank 1024):
    // interpolated by rank.
    case ECL_OP_ET_SPEED_R2:
    {
        i32 slot = get_int_arg(0);
        f32 low1 = get_float_arg(EclFloatArgIndex{1});
        f32 low2 = get_float_arg(EclFloatArgIndex{2});
        f32 high1 = get_float_arg(EclFloatArgIndex{3});
        f32 high2 = get_float_arg(EclFloatArgIndex{4});
        bullet_props[slot].spd1 = (high1 - low1) * (g_Globals.rank + 1024.0f) / 2048.0f + low1;
        bullet_props[slot].spd2 = (high2 - low2) * (g_Globals.rank + 1024.0f) / 2048.0f + low2;
        break;
    }
    // etCountR3(slot, count, layers x3)
    case ECL_OP_ET_COUNT_R3:
    {
        i32 slot = get_int_arg(0);
        if (g_Globals.rank >= 512)
        {
            bullet_props[slot].count = get_int_arg(5);
            bullet_props[slot].layers = get_int_arg(6);
        }
        else if (g_Globals.rank >= -512)
        {
            bullet_props[slot].count = get_int_arg(3);
            bullet_props[slot].layers = get_int_arg(4);
        }
        else
        {
            bullet_props[slot].count = get_int_arg(1);
            bullet_props[slot].layers = get_int_arg(2);
        }
        break;
    }
    // etCountR5(slot, count, layers x5)
    case ECL_OP_ET_COUNT_R5:
    {
        i32 slot = get_int_arg(0);
        if (g_Globals.rank >= 600)
        {
            bullet_props[slot].count = get_int_arg(9);
            bullet_props[slot].layers = get_int_arg(10);
        }
        else if (g_Globals.rank >= 200)
        {
            bullet_props[slot].count = get_int_arg(7);
            bullet_props[slot].layers = get_int_arg(8);
        }
        else if (g_Globals.rank >= -200)
        {
            bullet_props[slot].count = get_int_arg(5);
            bullet_props[slot].layers = get_int_arg(6);
        }
        else if (g_Globals.rank >= -600)
        {
            bullet_props[slot].count = get_int_arg(3);
            bullet_props[slot].layers = get_int_arg(4);
        }
        else
        {
            bullet_props[slot].count = get_int_arg(1);
            bullet_props[slot].layers = get_int_arg(2);
        }
        break;
    }
    // etCountR2(slot, count, layers at rank -1024, then at rank 1024)
    case ECL_OP_ET_COUNT_R2:
    {
        i32 slot = get_int_arg(0);
        i32 low_count = get_int_arg(1);
        i32 low_layers = get_int_arg(2);
        i32 high_count = get_int_arg(3);
        i32 high_layers = get_int_arg(4);
        bullet_props[slot].count = (high_count - low_count) * (g_Globals.rank + 1024) / 2048 + low_count;
        bullet_props[slot].layers = (high_layers - low_layers) * (g_Globals.rank + 1024) / 2048 + low_layers;
        break;
    }
    // etAim(slot, aim_type)
    case ECL_OP_ET_AIM:
    {
        i32 slot = get_int_arg(0);
        // Only the low 16 bits, as everywhere else (the original stores a word).
        bullet_props[slot].aim_type = static_cast<EtAimMode>((u16)get_int_arg(1));
        break;
    }
    // etSound(slot, shot_sfx, transform_sfx)
    case ECL_OP_ET_SOUND:
    {
        i32 slot = get_int_arg(0);
        bullet_props[slot].shot_sfx = get_int_arg(1);
        bullet_props[slot].shot_transform_sfx = get_int_arg(2);
        break;
    }

    // etEx(et, ex_index, slot, type, a, b, r, s), plus full and next
    // forms. NEXT uses the shooter's next free transform; FULL supplies
    // the additional c/d and m/n operands.
    case ECL_OP_ET_EX:
    case ECL_OP_ET_EX_FULL:
    case ECL_OP_ET_EX_NEXT:
    case ECL_OP_ET_EX_FULL_NEXT:
    {
        i32 et = get_int_arg(0);
        if (et >= 0x12 || et < 0)
        {
            et = 0;
        }

        i32 arg = (instr->opcode == ECL_OP_ET_EX_NEXT || instr->opcode == ECL_OP_ET_EX_FULL_NEXT) ? 1 : 2;
        i32 ex_index;
        if (instr->opcode == ECL_OP_ET_EX_NEXT || instr->opcode == ECL_OP_ET_EX_FULL_NEXT)
        {
            ex_index = et_ex_index[et];
        }
        else
        {
            ex_index = get_int_arg(1);
        }
        BulletEx &ex = bullet_props[et].ex[ex_index];
        ex.slot = get_int_arg(arg);
        ++arg;
        ex.type = static_cast<BulletExType>(get_int_arg(arg));
        ++arg;
        ex.a = get_int_arg(arg);
        ++arg;
        ex.b = get_int_arg(arg);
        ++arg;
        if (instr->opcode == ECL_OP_ET_EX_FULL || instr->opcode == ECL_OP_ET_EX_FULL_NEXT)
        {
            // The c word is part of the selected transform record.
            bullet_props[et].ex[ex_index].c = get_int_arg(arg);
            ++arg;
            ex.d = get_int_arg(arg);
            ++arg;
        }

        ex.r = get_float_arg(EclFloatArgIndex{arg});
        ++arg;
        ex.s = get_float_arg(EclFloatArgIndex{arg});
        ++arg;
        if (instr->opcode == ECL_OP_ET_EX_FULL || instr->opcode == ECL_OP_ET_EX_FULL_NEXT)
        {
            ex.m = get_float_arg(EclFloatArgIndex{arg});
            ++arg;
            ex.n = get_float_arg(EclFloatArgIndex{arg});
            ++arg;
        }

        if (instr->opcode == ECL_OP_ET_EX_NEXT || instr->opcode == ECL_OP_ET_EX_FULL_NEXT)
        {
            et_ex_index[et]++;
        }
        else
        {
            et_ex_index[et] = ex_index + 1;
        }
        break;
    }
    // etExSubtract(et): steps the next free ex slot back.
    case ECL_OP_ET_EX_SUBTRACT:
    {
        i32 idx = get_int_arg(0);
        et_ex_index[idx]--;
        if (et_ex_index[idx] < 0)
        {
            et_ex_index[idx] = 0;
        }
        break;
    }
    // etExSub(et, ex_index, sub): the subroutine an ex transform calls.
    case ECL_OP_ET_EX_SUB:
    {
        i32 idx = get_int_arg(0);
        bullet_props[idx].ex[get_int_arg(1)].string = instr->length_prefixed_string_arg(2).text;
        break;
    }
    // laserNew(et, a, b, c, d).
    case ECL_OP_LASER_NEW:
    {
        i32 idx = get_int_arg(0);
        bullet_props[idx].laser_lengths.initial_length = get_float_arg(EclFloatArgIndex{1});
        bullet_props[idx].laser_lengths.target_length = get_float_arg(EclFloatArgIndex{2});
        bullet_props[idx].laser_lengths.end_distance = get_float_arg(EclFloatArgIndex{3});
        bullet_props[idx].laser_width = get_float_arg(EclFloatArgIndex{4});
        break;
    }
    // laserTiming(et, start, expand, duration, shrink, flags): the infinite
    // laser phases (LaserInfiniteInner::start_time and on).
    case ECL_OP_LASER_TIMING:
    {
        i32 idx = get_int_arg(0);
        bullet_props[idx].laser_timing.start_time = get_int_arg(1);
        bullet_props[idx].laser_timing.expand_time = get_int_arg(2);
        bullet_props[idx].laser_timing.duration = get_int_arg(3);
        bullet_props[idx].laser_timing.shrink_time = get_int_arg(4);
        bullet_props[idx].flags = get_int_arg(5);
        break;
    }
    // setNext(index, life, time, sub). In spell practice the boss instead
    // ends its card when the interrupt fires, and escapes on timeout.
    case ECL_OP_SET_NEXT:
    {
        const char *sub = instr->length_prefixed_string_arg(3).text;
        if (g_Globals.flags_45c_fields.game_mode == GAME_MODE_SPELL_PRACTICE && (flags_low & ENEMY_FLAG_BOSS))
        {
            if (own_boss_id == 0)
            {
                if (g_Globals.stage_num == 7 && g_Globals.chapter < 41)
                {
                    set_next(full, get_int_arg(0), 0, get_int_arg(2), "MBossDead");
                }
                else
                {
                    set_next(full, get_int_arg(0), 0, get_int_arg(2), "BossDead");
                }
            }
            else if (g_Globals.stage_num == 7 && g_Globals.chapter < 41)
            {
                set_next(full, get_int_arg(0), 0, get_int_arg(2), "MBossBDead");
            }
            else
            {
                set_next(full, get_int_arg(0), 0, get_int_arg(2), "BossDead");
            }
            full->set_timeout(get_int_arg(0), "BossEscape");
        }
        else
        {
            const i32 time = get_int_arg(2);
            const i32 life = get_int_arg(1);
            const i32 index = get_int_arg(0);
            set_next(full, index, life, time, sub);
        }
        break;
    }
    // setTimeout(index, sub).
    case ECL_OP_SET_TIMEOUT:
        full->set_timeout(get_int_arg(0), instr->length_prefixed_string_arg(1).text);
        break;
    // setDeath(sub).
    case ECL_OP_SET_DEATH:
        strcpy(set_death, instr->length_prefixed_string_arg(0).text);
        break;
    // etClearAll().
    case ECL_OP_ET_CLEAR_ALL:
        g_BulletManager->clear_all(0);
        g_LaserManager->clear_all(1, 0);
        break;
    // playSound(id).
    case ECL_OP_PLAY_SOUND:
        g_SoundManager.play_sound_at_position(get_int_arg(0), final_pos.pos.x);
        break;
    // setScreenShake(a, b, c).
    case ECL_OP_SET_SCREEN_SHAKE:
        ScreenEffect::create(SCREEN_EFFECT_SHAKE, get_int_arg(0), get_int_arg(1), get_int_arg(2), 0, 0x54);
        break;
    // dialogRead(script): also clears every bullet, laser and enemy.
    case ECL_OP_DIALOG_READ:
        g_Gui->start_dialogue(get_int_arg(0));
        g_BulletManager->clear_all(0);
        g_LaserManager->clear_all(0, 0);
        // fall through
    // enmKillAll().
    case ECL_OP_ENM_KILL_ALL:
        EnemyManager::kill_all();
        break;
    // dialogWait(): waits while dialogue runs and no enemy is expected.
    case ECL_OP_DIALOG_WAIT:
        if (g_Gui->msg != NULL && g_Gui->msg->ecl_resume_timer == 0)
        {
            return -1;
        }
        break;
    // Waits while any boss is alive.
    case ECL_OP_WAIT_BOSSES:
        if (g_EnemyManager->get_boss(0) != NULL || g_EnemyManager->get_boss(1) != NULL ||
            g_EnemyManager->get_boss(2) != NULL)
        {
            return -1;
        }
        break;
    // flagMirror(on).
    case ECL_OP_FLAG_MIRROR:
        flag_bits.mirrored = get_int_arg(0);
        break;
    // spell(id, time_limit, boss_index, name) and its per-difficulty forms.
    // The script supplies encrypted name bytes directly after its arguments.
    case ECL_OP_SPELL:
    case ECL_OP_SPELL_528:
    case ECL_OP_SPELL_ID_PLUS_DIFFICULTY:
    case ECL_OP_SPELL_ID_PLUS_DIFFICULTY_MINUS_1:
    case ECL_OP_SPELL_ID_PLUS_DIFFICULTY_MINUS_2:
    {
        const EclStringOperand &name = instr->length_prefixed_string_arg(3);
        i32 name_length = name.length;
        const char *encrypted_name = name.text;
        u8 key = 0x77;
        u8 key_step = 7;
        char spell_name[0x80];
        char *dest = spell_name;
        for (i32 i = 0; i < name_length; i++)
        {
            dest[i] = (char)(*encrypted_name++ ^ key);
            key = (u8)(key + key_step);
            key_step = (u8)(key_step + 0x10);
        }

        i32 spell_id = full->context.current_context->get_int_arg(0);
        switch ((i16)instr->opcode)
        {
        case ECL_OP_SPELL_ID_PLUS_DIFFICULTY:
            spell_id += g_Globals.difficulty;
            break;
        case ECL_OP_SPELL_ID_PLUS_DIFFICULTY_MINUS_1:
            spell_id += g_Globals.difficulty - 1;
            break;
        case ECL_OP_SPELL_ID_PLUS_DIFFICULTY_MINUS_2:
            spell_id += g_Globals.difficulty - 2;
            break;
        }

        i32 boss_index = full->context.current_context->get_int_arg(2);
        i32 time_limit = full->context.current_context->get_int_arg(1);
        g_Spellcard->start(spell_id, spell_name, time_limit, boss_index);
        life.spell_flags.active = 1;
        life.current_scaled_by_seven = life.current * 7;
    }
        // fall through
    // timerReset().
    case ECL_OP_TIMER_RESET:
        time_in_ecl.set_value(0);
        break;
    // spellMode(on).
    case ECL_OP_SPELL_MODE:
        life.spell_flags.active = get_int_arg(0);
        break;
    // spellEnd().
    case ECL_OP_SPELL_END:
        g_Spellcard->end();
        life.spell_flags.active = 0;
        break;
    // spellTimeout(): no bonus decay.
    case ECL_OP_SPELL_TIMEOUT:
        g_Spellcard->flag_bits.no_bonus_decay = 1;
        break;
    // hideBossEffect(): removes the boss effect.
    case ECL_OP_HIDE_BOSS_EFFECT:
    {
        Spellcard *spellcard = g_Spellcard;
        spellcard->flag_bits.boss_effect_hidden = 1;
        delete_vm_and_clear(spellcard->boss_anm_id);
        break;
    }
    // spellTextAtBottom(on): the spell name at the bottom of the screen.
    case ECL_OP_SPELL_TEXT_AT_BOTTOM:
        g_Spellcard->flag_bits.text_at_bottom = get_int_arg(0);
        break;
    // flag8000000(on): ENEMY_FLAG_8000000.
    case ECL_OP_FLAG_8000000:
        flag_bits.flag_8000000 = get_int_arg(0);
        break;
    // laserOn(et): a line laser from the shooter's settings.
    case ECL_OP_LASER_ON:
    {
        ::new (&scratch.finite_slots.finite.line) LaserLineInner();
        LaserLineInner &params = scratch.finite_slots.finite.line;
        i32 slot = get_int_arg(0);
        const EnemyBulletShooter &shooter = bullet_props[slot];
        f32 origin_enabled = bullet_mgr_origins[slot].enabled;
        memcpy(params.ex, shooter.ex, sizeof(params.ex));
        Float3 position;
        if (origin_enabled > 0.9f)
        {
            position = Float3(bullet_mgr_origins[slot].xy.x + bullet_mgr_offsets[slot].x,
                              bullet_mgr_offsets[slot].y + bullet_mgr_origins[slot].xy.y, 0.0f);
        }
        else
        {
            position = bullet_mgr_offsets[slot] + final_pos.pos;
        }
        params.start_pos = position;
        i32 bullet_type = shooter.type;
        f32 ang_aim = shooter.ang_aim;
        params.bullet_type = bullet_type;
        u32 bullet_color = shooter.color;
        params.bullet_color = bullet_color;
        params.ang_aim = normalize_angle(ang_aim);
        params.speed = shooter.spd1;
        params.initial_length = shooter.laser_lengths.initial_length;
        const f32 arg_2 = shooter.laser_lengths.target_length;
        params.flags = shooter.flags | 1;
        const i32 shot_sfx = shooter.shot_sfx;
        params.target_length = arg_2;
        const f32 arg_3 = shooter.laser_lengths.end_distance;
        params.shot_sfx = shot_sfx;
        const i32 transform_sfx = shooter.shot_transform_sfx;
        params.end_distance = arg_3;
        const f32 arg_4 = shooter.laser_width;
        params.shot_transform_sfx = transform_sfx;
        params.width = arg_4;
        params.distance = shooter.distance;
        g_LaserManager->allocate_new_laser(LASER_LINE, &params);
        break;
    }
    // laserStOn(et, a): an infinite laser.
    case ECL_OP_LASER_ST_ON:
    {
        ::new (&scratch.infinite) LaserInfiniteInner();
        LaserInfiniteInner &params = scratch.infinite;
        i32 slot = get_int_arg(0);
        const EnemyBulletShooter &shooter = bullet_props[slot];
        const BulletOrigin &origin = bullet_mgr_origins[slot];
        const Float3 &offset = bullet_mgr_offsets[slot];
        f32 origin_enabled = origin.enabled;
        memcpy(params.ex, shooter.ex, sizeof(params.ex));
        Float3 position;
        if (origin_enabled > 0.9f)
        {
            position = Float3(origin.xy.x + offset.x, offset.y + origin.xy.y, 0.0f);
        }
        else
        {
            position = offset + final_pos.pos;
        }
        params.start_pos = position;
        i32 type = shooter.type;
        f32 ang_aim = shooter.ang_aim;
        params.type = type;
        i32 color = shooter.color;
        params.color = color;
        params.ang_aim = normalize_angle(ang_aim);
        params.start_time = shooter.laser_timing.start_time;
        params.expand_time = shooter.laser_timing.expand_time;
        params.speed = shooter.spd1;
        params.duration = shooter.laser_timing.duration;
        params.initial_length = shooter.laser_lengths.initial_length;
        params.shrink_time = shooter.laser_timing.shrink_time;
        params.flags = shooter.flags | 2;
        params.target_length = shooter.laser_lengths.target_length;
        const f32 arg_4 = shooter.laser_width;
        const i32 shot_sfx = shooter.shot_sfx;
        params.width = arg_4;
        const f32 distance = shooter.distance;
        params.shot_sfx = shot_sfx;
        const i32 transform_sfx = shooter.shot_transform_sfx;
        params.shot_transform_sfx = transform_sfx;
        params.distance = distance;
        params.laser_st_on_arg_1 = get_int_arg(1);
        g_LaserManager->allocate_new_laser(LASER_INFINITE, &params);
        break;
    }
    // laserBeamOn(et, id): create a beam laser from the shooter settings.
    case ECL_OP_LASER_BEAM_ON:
    {
        ::new (&scratch.finite_slots.finite.beam_slot.beam) LaserBeamInner();
        LaserBeamInner &params = scratch.finite_slots.finite.beam_slot.beam;
        i32 slot = get_int_arg(0);
        copy_ex_and_get_shot_origin(this, slot, &params.start_pos, params.ex);
        const EnemyBulletShooter &shooter = bullet_props[slot];
        const i32 color = shooter.color;
        const f32 ang_aim = shooter.ang_aim;
        params.color = color;
        params.ang_aim = normalize_angle(ang_aim);
        const i32 timing = shooter.laser_timing.start_time;
        params.width = shooter.laser_width;
        params.length = shooter.laser_lengths.end_distance;
        const f32 distance = shooter.distance;
        params.timing = timing;
        params.distance = distance;
        params.id = get_int_arg(1);
        g_LaserManager->allocate_new_laser(LASER_BEAM, &params);
        break;
    }
    // laserCuOn(et): a curvy laser.
    case ECL_OP_LASER_CU_ON:
    {
        ::new (&scratch.finite_slots.finite.curve) LaserCurveInner();
        LaserCurveInner &params = scratch.finite_slots.finite.curve;
        i32 slot = get_int_arg(0);
        const EnemyBulletShooter &shooter = bullet_props[slot];
        f32 origin_enabled = bullet_mgr_origins[slot].enabled;
        memcpy(params.ex, shooter.ex, sizeof(params.ex));
        const Float3 &offset = bullet_mgr_offsets[slot];
        Float3 position;
        if (origin_enabled > 0.9f)
        {
            position = Float3(bullet_mgr_origins[slot].xy.x + offset.x,
                              offset.y + bullet_mgr_origins[slot].xy.y, 0.0f);
        }
        else
        {
            position = offset + final_pos.pos;
        }
        params.start_pos = position;
        i32 type = shooter.type;
        f32 ang_aim = shooter.ang_aim;
        params.type = type;
        u32 color = shooter.color;
        params.color = color;
        params.ang_aim = normalize_angle(ang_aim);
        params.segment_count = shooter.laser_timing.start_time;
        params.creation_flags |= LASER_CURVE_CREATED_BY_ECL;
        const i32 shot_sfx = shooter.shot_sfx;
        const f32 speed = shooter.spd1;
        params.shot_sfx = shot_sfx;
        const i32 transform_sfx = shooter.shot_transform_sfx;
        params.speed = speed;
        const f32 arg_4 = shooter.laser_width;
        params.shot_transform_sfx = transform_sfx;
        params.width = arg_4;
        params.distance = shooter.distance;
        g_LaserManager->allocate_new_laser(LASER_CURVE, &params);
        break;
    }
    // laserStEnd(id): cancels every laser with the id.
    case ECL_OP_LASER_ST_END:
    {
        LaserDataInf *laser = g_LaserManager->find_by_id(get_int_arg(0), 0);
        while (laser != NULL)
        {
            laser->cancel(0, 0);
            laser->id = 0;
            laser = g_LaserManager->find_by_id(get_int_arg(0), 0);
        }
        break;
    }

    // laserOffset(id, x, y)
    case ECL_OP_LASER_OFFSET:
    {
        LaserDataInf *laser = g_LaserManager->find_by_id(get_int_arg(0), 0);
        Float3 position;
        position.x = get_float_arg(EclFloatArgIndex{1});
        position.y = get_float_arg(EclFloatArgIndex{2});
        if (laser != NULL)
        {
            position.z = 0.0f;
            laser->position = position;
        }
        break;
    }
    // laserTrajectory(id, x, y): infinite lasers only.
    case ECL_OP_LASER_TRAJECTORY:
    {
        LaserDataInf *laser = g_LaserManager->find_by_id(get_int_arg(0), 0);
        Float3 velocity;
        velocity.x = get_float_arg(EclFloatArgIndex{1});
        velocity.y = get_float_arg(EclFloatArgIndex{2});
        if (laser != NULL)
        {
            velocity.z = 0.0f;
            static_cast<LaserInfiniteInf *>(laser)->inner.velocity = velocity;
        }
        break;
    }
    // laserStLength(id, length)
    case ECL_OP_LASER_ST_LENGTH:
    {
        LaserDataInf *laser = g_LaserManager->find_by_id(get_int_arg(0), 0);
        if (laser != NULL)
        {
            laser->length = get_float_arg(EclFloatArgIndex{1});
        }
        break;
    }
    // laserStWidth(id, width)
    case ECL_OP_LASER_ST_WIDTH:
    {
        LaserDataInf *laser = g_LaserManager->find_by_id(get_int_arg(0), 0);
        if (laser != NULL)
        {
            laser->width = get_float_arg(EclFloatArgIndex{1});
        }
        break;
    }
    // laserStAngle(id, angle)
    case ECL_OP_LASER_ST_ANGLE:
    {
        LaserDataInf *laser = g_LaserManager->find_by_id(get_int_arg(0), 0);
        if (laser != NULL)
        {
            laser->angle = get_float_arg(EclFloatArgIndex{1});
        }
        break;
    }
    // laserStRotation(id, rotation): infinite lasers only.
    case ECL_OP_LASER_ST_ROTATION:
    {
        LaserDataInf *laser = g_LaserManager->find_by_id(get_int_arg(0), 0);
        if (laser != NULL)
        {
            static_cast<LaserInfiniteInf *>(laser)->inner.laser_st_rotation =
                get_float_arg(EclFloatArgIndex{1});
        }
        break;
    }
    // Beam-flag(id, value): the beam override stores the low bit; other
    // laser types inherit the no-op implementation.
    case ECL_OP_LASER_BEAM_FLAG:
    {
        LaserDataInf *laser = g_LaserManager->find_by_id(get_int_arg(0), 0);
        if (laser != NULL)
        {
            i32 value = get_int_arg(1);
            if (*reinterpret_cast<const void *const *>(laser) !=
                reinterpret_cast<const void *>(laser_infinite_vtable))
            {
                laser->set_beam_flag(value);
            }
        }
        break;
    }
    // etCancel(radius): cancel nearby bullets and lasers in mode 1.
    case ECL_OP_ET_CANCEL:
    {
        f32 radius = get_float_arg(EclFloatArgIndex{0});
        g_BulletManager->cancel_radius(&final_pos.pos, radius, 1);
        g_LaserManager->cancel_in_radius(&final_pos.pos, radius, 1, 1);
        break;
    }
    // hitboxRect(w, h): rectangular cancellation rotated with the enemy's
    // main animation.
    case ECL_OP_HITBOX_RECT:
    {
        planar.x = get_float_arg(EclFloatArgIndex{0});
        planar.y = get_float_arg(EclFloatArgIndex{1});
        AnmVm *main_vm = anm_ids[0].find_or_clear();
        g_BulletManager->cancel_rectangle_as_bomb(&final_pos.pos, &planar,
                                                  main_vm->rotation.z, 1);
        break;
    }
    // etClear(radius): same area, but no cancel items.
    case ECL_OP_ET_CLEAR:
    {
        f32 radius = get_float_arg(EclFloatArgIndex{0});
        g_BulletManager->cancel_radius(&final_pos.pos, radius, 0);
        g_LaserManager->cancel_in_radius(&final_pos.pos, radius, 0, 1);
        break;
    }
    // etCancel2(radius): use the bullet cancel-as-bomb path.
    case ECL_OP_ET_CANCEL2:
    {
        f32 radius = get_float_arg(EclFloatArgIndex{0});
        g_BulletManager->cancel_radius_as_bomb(&final_pos.pos, radius, 1);
        g_LaserManager->cancel_in_radius(&final_pos.pos, radius, 1, 1);
        break;
    }
    // etClear2(radius): protected-bullet variant without items.
    case ECL_OP_ET_CLEAR2:
    {
        f32 radius = get_float_arg(EclFloatArgIndex{0});
        g_BulletManager->cancel_radius_as_bomb(&final_pos.pos, radius, 0);
        g_LaserManager->cancel_in_radius(&final_pos.pos, radius, 0, 1);
        break;
    }
    // setChapter(chapter)
    case ECL_OP_SET_CHAPTER:
    {
        i32 chapter = get_int_arg(0);
        g_Globals.chapter = chapter;
        g_GameThread->chapter = chapter;
        own_chapter = chapter;
        chapter_count = 0;
        break;
    }
    // rankF3(var, a, b, c): the middle tier also reads a (so the binary has
    // two copies; written as two tiers, LTCG hoists the pointer call).
    case ECL_OP_RANK_F3:
        if (g_Globals.rank >= 512)
        {
            *get_float_arg_ptr(0) = get_float_arg(EclFloatArgIndex{2});
        }
        else if (g_Globals.rank >= -512)
        {
            *get_float_arg_ptr(0) = get_float_arg(EclFloatArgIndex{0});
        }
        else
        {
            *get_float_arg_ptr(0) = get_float_arg(EclFloatArgIndex{0});
        }
        break;
    // rankF5(var, a, b, c, d, e)
    case ECL_OP_RANK_F5:
        if (g_Globals.rank >= 600)
        {
            *get_float_arg_ptr(0) = get_float_arg(EclFloatArgIndex{4});
        }
        else if (g_Globals.rank >= 200)
        {
            *get_float_arg_ptr(0) = get_float_arg(EclFloatArgIndex{3});
        }
        else if (g_Globals.rank >= -200)
        {
            *get_float_arg_ptr(0) = get_float_arg(EclFloatArgIndex{2});
        }
        else if (g_Globals.rank >= -400)
        {
            *get_float_arg_ptr(0) = get_float_arg(EclFloatArgIndex{1});
        }
        else
        {
            *get_float_arg_ptr(0) = get_float_arg(EclFloatArgIndex{0});
        }
        break;
    // rankF2(var, low, high): low at rank -1024, high at rank 1024.
    case ECL_OP_RANK_F2:
    {
        f32 low = get_float_arg(EclFloatArgIndex{1});
        f32 high = get_float_arg(EclFloatArgIndex{2});
        *get_float_arg_ptr(0) = (high - low) * (g_Globals.rank + 1024.0f) / 2048.0f + low;
        break;
    }
    // rankI3(var, a, b, c): the middle tier also reads a, as in rankF3.
    case ECL_OP_RANK_I3:
        if (g_Globals.rank >= 512)
        {
            *get_int_arg_ptr(0) = get_int_arg(2);
        }
        else if (g_Globals.rank >= -512)
        {
            *get_int_arg_ptr(0) = get_int_arg(0);
        }
        else
        {
            *get_int_arg_ptr(0) = get_int_arg(0);
        }
        break;
    // rankI5(var, a, b, c, d, e)
    case ECL_OP_RANK_I5:
        if (g_Globals.rank >= 600)
        {
            *get_int_arg_ptr(0) = get_int_arg(4);
        }
        else if (g_Globals.rank >= 200)
        {
            *get_int_arg_ptr(0) = get_int_arg(3);
        }
        else if (g_Globals.rank >= -200)
        {
            *get_int_arg_ptr(0) = get_int_arg(2);
        }
        else if (g_Globals.rank >= -400)
        {
            *get_int_arg_ptr(0) = get_int_arg(1);
        }
        else
        {
            *get_int_arg_ptr(0) = get_int_arg(0);
        }
        break;
    // rankI2(var, low, high)
    case ECL_OP_RANK_I2:
    {
        i32 low = get_int_arg(1);
        i32 high = get_int_arg(2);
        *get_int_arg_ptr(0) = (high - low) * (g_Globals.rank + 1024) / 2048 + low;
        break;
    }
    // stars(count): the boss's star count on the HUD.
    case ECL_OP_STARS:
        g_Gui->boss_star_count = get_int_arg(0);
        break;
    // reset: cancels every laser.
    case ECL_OP_RESET:
        LaserManager::cancel_all();
        break;
    // bombShield(on, anm_script)
    case ECL_OP_BOMB_SHIELD:
        flag_bits.bombshield = get_int_arg(0);
        bombshield_on_anm_main = get_int_arg(1);
        flags_low &= ~(ENEMY_FLAG_BOMBSHIELD_UP | ENEMY_FLAG_NO_HURTBOX);
        bombshield_off_anm_main = anm_set_main;
        break;
    // enemyLimit(limit): the enemy limit.
    case ECL_OP_ENEMY_LIMIT:
        g_EnemyManager->inner.enemy_limit = get_int_arg(0);
        break;
    // gameSpeed(speed)
    case ECL_OP_GAME_SPEED:
        g_game_speed = get_float_arg(EclFloatArgIndex{0});
        break;
    // angleToPlayer(var, x, y)
    case ECL_OP_ANGLE_TO_PLAYER:
    {
        f32 player_x = g_Player->inner.pos.x;
        f32 player_y = g_Player->inner.pos.y;
        f32 x = get_float_arg(EclFloatArgIndex{1});
        f32 y = get_float_arg(EclFloatArgIndex{2});
        // Through the function-wide scratch: the original pushes the index
        // of get_float_arg_ptr before storing the angle. With a plain local
        // the store comes first and diffF's easy case merges into this tail.
        planar.x = zun_atan2f(player_y - y, player_x - x);
        *get_float_arg_ptr(0) = planar.x;
        break;
    }
    // diffWait(easy, normal, hard, lunatic): waits the given number of
    // frames for the current difficulty.
    case ECL_OP_DIFF_WAIT:
    {
        i32 easy = get_int_arg(0);
        i32 normal = get_int_arg(1);
        i32 hard = get_int_arg(2);
        i32 lunatic = get_int_arg(3);
        i32 wait;
        if (g_Globals.difficulty == DIFFICULTY_EASY)
        {
            wait = easy;
        }
        else if (g_Globals.difficulty == DIFFICULTY_NORMAL)
        {
            wait = normal;
        }
        else if (g_Globals.difficulty == DIFFICULTY_HARD)
        {
            wait = hard;
        }
        else
        {
            wait = lunatic;
        }
        full->context.current_context->time -= wait;
        break;
    }
    // fog(radius, color): replaces the enemy's fog; radius 0 removes it.
    case ECL_OP_FOG:
        if (fog.fog_ptr != NULL)
        {
            delete fog.fog_ptr;
        }
        fog.fog_ptr = NULL;
        fog.fog_radius = get_float_arg(EclFloatArgIndex{0});
        fog.cur_radius = 16.0f;
        fog.fog_color = get_int_arg(1);
        fog.wave_angle_x = 0.0f;
        fog.wave_angle_y = 0.0f;
        if (fog.fog_radius > 0.0f)
        {
            fog.fog_ptr = new Fog(0, 0x11, 0);
        }
        break;
    // callSTD(label): jumps the stage script.
    case ECL_OP_CALL_STD:
        g_Stage->jump_to_label(get_int_arg(0));
        break;
    // stageFog(time, method, color, begin, end): interpolates the stage
    // fog (camera sky) towards the given distances and color.
    case ECL_OP_STAGE_FOG:
    {
        i32 time = get_int_arg(0);
        InterpMode method = static_cast<InterpMode>(get_int_arg(1));
        ZunColor color;
        color.d3d = get_int_arg(2);
        CameraSky sky(
            get_float_arg(EclFloatArgIndex{3}), get_float_arg(EclFloatArgIndex{4}),
            color.b, color.g, color.r, color.a);
        g_Stage->inner.set_sky_interp(time, method, sky);
        break;
    }
    // magentaFlash(flag)
    case ECL_OP_MAGENTA_FLASH:
        flag_bits.magenta_flash = get_int_arg(0);
        break;
    // setKillGroup(value)
    case ECL_OP_SET_KILL_GROUP:
        kill_group = get_int_arg(0);
        break;
    // enmAlive(var, id)
    case ECL_OP_ENM_ALIVE:
    {
        i32 alive = g_EnemyManager->is_enemy_alive(get_int_arg(1));
        *get_int_arg_ptr(0) = alive;
        break;
    }
    // enmPos(var_x, var_y, id)
    case ECL_OP_ENM_POS:
    {
        EnemyInf *enemy = g_EnemyManager->find_enemy_by_id(get_int_arg(2));
        *get_float_arg_ptr(0) = enemy->enemy.final_pos.pos.x;
        *get_float_arg_ptr(1) = enemy->enemy.final_pos.pos.y;
        break;
    }
    // bossesInterrupt(index): makes the other bosses jump to their interrupt
    // index's subroutine, if it has a life threshold.
    case ECL_OP_BOSSES_INTERRUPT:
    {
        i32 index = get_int_arg(0);
        for (i32 i = 0; i < 3; i++)
        {
            EnemyInf *boss = g_EnemyManager->get_boss(i);
            if (i != own_boss_id && boss != NULL)
            {
                if (boss->enemy.interrupts[index].life >= 0 &&
                    boss->enemy.interrupts[index].sub_for_set_next != NULL)
                {
                    SptInf *boss_vm = boss;
                    boss_vm->free_all_async();
                    boss_vm->reset_run_context();
                    boss_vm->load_sub_by_name(boss->enemy.interrupts[index].sub_for_set_next);
                }
            }
        }
        break;
    }
    // enmCall(id, sub): restarts another enemy at the named subroutine.
    case ECL_OP_ENM_CALL:
    {
        EnemyInf *enemy = g_EnemyManager->find_enemy_by_id(get_int_arg(0));
        if (enemy != NULL)
        {
            enemy->free_all_async();
            enemy->reset_run_context();
            enemy->load_sub_by_name(instr->length_prefixed_string_arg(1).text);
        }
        break;
    }
    // enm324(var_x, var_y, id): enmPos that falls back to this enemy.
    case ECL_OP_ENM_POS_OR_SELF:
    {
        EnemyInf *enemy = g_EnemyManager->find_enemy_by_id(get_int_arg(2));
        if (enemy != NULL)
        {
            *get_float_arg_ptr(0) = enemy->enemy.final_pos.pos.x;
            *get_float_arg_ptr(1) = enemy->enemy.final_pos.pos.y;
        }
        else
        {
            *get_float_arg_ptr(0) = final_pos.pos.x;
            *get_float_arg_ptr(1) = final_pos.pos.y;
        }
        break;
    }
    // Set shared bullet bounce dimensions. Nonpositive width uses the
    // individual bullet's bounce rectangle instead.
    case ECL_OP_BULLET_BOUNCE_RECT_SIZE:
    {
        BulletManager *mgr = g_BulletManager;
        f32 width = get_float_arg(EclFloatArgIndex{0});
        f32 height = get_float_arg(EclFloatArgIndex{1});
        mgr->bounce_rect_size_override.width = width;
        mgr->bounce_rect_size_override.height = height;
        break;
    }
    // spec0(max_time, count, min_count): the season item drop.
    case ECL_OP_SPEC0:
        drop_season.max_time = get_int_arg(0);
        drop_season.bonus_timer.set_value(drop_season.max_time);
        drops.extra_counts[ITEM_SEASON - 1] = get_int_arg(1);
        drop_season.min_count = get_int_arg(2);
        break;
    // spec1(damage_per_drop)
    case ECL_OP_SPEC1:
        drop_season.damage_per_season_drop = get_int_arg(0);
        drop_season.damage_accounted_for_season_drops = life.total_damage_including_ignored;
        break;
    // anm340(id): sets flag 0x2000000 on another enemy.
    case ECL_OP_ENM_DELETE:
    {
        EnemyInf *enemy = g_EnemyManager->find_enemy_by_id(get_int_arg(0));
        if (enemy != NULL)
        {
            enemy->enemy.flags_low |= ENEMY_FLAG_DELETE;
        }
        break;
    }

    }
    return 0;
}
