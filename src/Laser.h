#pragma once

#include <string.h>

#include "AnmVm.h"
#include "BulletManager.h"
#include "UpdateFunc.h"
#include "ZunMath.h"
#include "ZunTimer.h"
#include "decomp.h"
#include "types.h"

struct AnmLoaded;
struct RenderVertex144;

// LaserDataInf::state.
enum LaserState : i32
{
    // Cancelled: skipped by on_draw and removed on the next tick.
    LASER_STATE_CANCELLED = 1,
    LASER_STATE_ACTIVE = 2,
    // Infinite lasers: the thin warning line, then widening, then (after
    // ACTIVE) shrinking away.
    LASER_STATE_WARNING = 3,
    LASER_STATE_EXPANDING = 4,
    LASER_STATE_SHRINKING = 5,
};

// Kind is also a 32-bit field in every laser object. The concrete enum is
// defined after the subclasses and is used by the allocation dispatcher.
enum LaserKind : i32;

// ANGLE_ACCEL uses the first two scalar parameters as length and angle
// changes per frame. The remaining fields retain the shared EX-state layout.
struct LaserAngleAccelState
{
    ZunTimer timer;
    f32 length_delta;
    f32 angle_delta;
    f32 unused_floats[3];
    Float3 vector;
    i32 ints[5];
};
static_assert(sizeof(LaserAngleAccelState) == sizeof(BulletExState), "laser angular acceleration state size");
static_assert(offsetof(LaserAngleAccelState, length_delta) == 0x14, "laser length delta offset");
static_assert(offsetof(LaserAngleAccelState, angle_delta) == 0x18, "laser angle delta offset");

// Select default initialization of the array inside the union. Its timers
// initialize themselves; the enclosing laser clears scalar storage afterwards.
struct LaserTransformStateArray
{
    BulletExState states[0x12];

    LaserTransformStateArray()
    {
    }
};
static_assert(sizeof(LaserTransformStateArray) == 0x12 * sizeof(BulletExState), "laser state array size");

struct LaserTransformStates
{
    BulletExState speedup;
    BulletExState acceleration;
    LaserAngleAccelState angular_acceleration;
    BulletExState other[0x0f];
};
static_assert(sizeof(LaserTransformStates) == 0x12 * sizeof(BulletExState), "laser transform state size");
static_assert(offsetof(LaserTransformStates, angular_acceleration) == 2 * sizeof(BulletExState),
              "laser angular acceleration state slot");

// Base of every laser kind. The name is ZUN's, from RTTI. The base methods
// are almost all empty; the slot names follow ExpHP's zVTableLaser.
// VTABLE: TH16 0x492490
class LaserDataInf
{
  public:
    LaserDataInf *prev;
    LaserDataInf *next;
    // Set once the laser has ticked.
    u32 ticked : 1;
    // Nonzero once the laser is to be removed: LaserManager counts it up
    // and deletes the laser when it reaches 2.
    u32 pending_delete : 2;
    // While set, LaserManager only runs check_graze_or_kill on the laser
    // (like BULLET_FLAG_FROZEN).
    u32 frozen : 1;
    // BULLET_EX_FREEZE_SEGMENTS: keep curved-laser nodes stationary.
    u32 segments_frozen : 1;
    u32 flags_rest : 27;
    LaserState state;
    LaserKind kind;
    ZunTimer timer;
    // Grazes count every third frame of it.
    ZunTimer graze_timer;
    // Curvy lasers: time since the head left, in segments.
    ZunTimer segment_timer;
    Float3 position;
    // From position to the tip: (cos angle, sin angle) * length.
    Float3 tip_offset;
    f32 angle;
    // Length of the hitbox along the laser; infinite lasers grow it to
    // target_length.
    f32 hit_length;
    f32 width;
    f32 length;
    // Distance from the original origin to the current visible start. It
    // grows as the laser advances and is set when a hit clips its tail.
    f32 start_offset;
    i32 id;
    union
    {
        BulletExState ex_state[0x12];
        LaserTransformStateArray state_array;
        LaserTransformStates transform_states;
    };
    // As Bullet::ex_index and active_ex_flags.
    i32 ex_index;
    u32 ex_flags;
    i32 unk_59c;
    // 30 on creation; while it runs (or with BULLET_EX_OFFSCREEN) the laser
    // may be off screen.
    ZunTimer offscreen_grace;
    ZunTimer timer_5b4;
    // Immune to cancels while nonzero (BULLET_EX_INVULN).
    i32 ex_invuln_remaining_frames;
    // Index into g_bullet_types, and the color within it.
    i32 bullet_type;
    i32 bullet_color;

    LaserDataInf();

    // Point at the given distance along the laser (ExpHP: method_0).
    virtual void get_point(f32 distance, Float3 *out);
    // ExpHP: method_4.
    virtual void run_ex();
    // ECL 714: only beam lasers retain the low bit of this value.
    virtual void set_beam_flag(i32 value);
    // Sets the laser up from the parameters given to allocate_new_laser.
    virtual i32 initialize(void *params);
    // Nonzero when the laser is done.
    virtual i32 on_tick();
    virtual i32 on_draw();
    // Called right before LaserManager deletes the laser.
    virtual i32 on_destroy();
    // ExpHP: method_1c. Adds a damage value to g_LaserManager's
    // rect_damage_sum for each point of the laser inside a rotated
    // rectangle (only the infinite laser's version is called).
    virtual i32 sum_rect_damage(Float3 *pos, Float3 *size, f32 rect_angle, i32 unused, i32 skip_invuln, i32 *boss_hit);
    // The cancels: inside a rotated rectangle, inside a circle, or the
    // whole laser. mode is a BulletCancelMode for the items; with
    // skip_invuln set, a laser under BULLET_EX_INVULN is spared.
    virtual i32 cancel_as_bomb_rectangle(Float3 *center, Float3 *size, f32 rect_angle, i32 mode, i32 skip_invuln);
    virtual i32 cancel_as_bomb_circle(Float3 *center, f32 radius, i32 mode, i32 skip_invuln);
    virtual i32 cancel(i32 mode, i32 skip_invuln);
    virtual i32 method_2c(i32 a, i32 b, i32 c, i32 d);
    // ExpHP: method_30. 2 if a circle at pos touches the laser, else 0.
    virtual i32 touches_circle(Float3 *pos, f32 radius);
    virtual i32 check_graze_or_kill(i32 graze_only);
    // The et_ex steps (ExpHP: method_38 to method_60), as Bullet::step_ex_NN
    // for the BulletExType of the same name; BULLET_EX_ANGLE picks one of
    // three by its mode (ex_state[3].turn_progress.mode: 0, 1 or 4).
    virtual i32 step_ex_speedup();
    virtual i32 step_ex_accel();
    virtual i32 step_ex_angle_accel();
    virtual i32 step_ex_angle();
    virtual i32 step_ex_angle_mode_4();
    virtual i32 step_ex_angle_mode_1();
    virtual i32 step_ex_bounce();
    virtual i32 step_ex_wrap();
    virtual i32 method_58();
    virtual i32 method_5c();
    virtual i32 step_ex_offscreen();
    // Only LaserLineInf implements it, returning a heap copy of itself.
    virtual LaserDataInf *clone();

    void unlink()
    {
        prev->next = next;
        if (next != NULL)
        {
            next->prev = prev;
        }
    }
};

// Parameters of a straight laser. Layout from ExpHP (zLaserLineInner); his
// field names say which BulletManager shooter field each one comes from.
struct LaserLineInner
{
    D3DXVECTOR3 start_pos;
    f32 ang_aim;
    // ExpHP: __bmgr_00c__was_128, __bmgr_008__was_16.
    // The line grows from initial_length up to target_length. A positive
    // end_distance limits the distance of its tip from the starting point.
    f32 target_length;
    f32 initial_length;
    f32 end_distance;
    f32 width;
    // ExpHP: spd1.
    f32 speed;
    i32 bullet_type;
    i32 bullet_color;
    f32 distance;
    // Index of the first et_ex transform.
    i32 start_transform;
    u32 flags;
    BulletEx ex[0x12];
    i32 shot_sfx;
    i32 shot_transform_sfx;

    LaserLineInner()
    {
        memset(this, 0, sizeof(*this));
    }
};
static_assert(offsetof(LaserLineInner, target_length) == 0x10, "line target length offset");
static_assert(offsetof(LaserLineInner, initial_length) == 0x14, "line initial length offset");
static_assert(offsetof(LaserLineInner, end_distance) == 0x18, "line end distance offset");
static_assert(offsetof(LaserLineInner, width) == 0x1c, "line width offset");
static_assert(offsetof(LaserLineInner, ex) == 0x38, "LaserLineInner::ex");
static_assert(offsetof(LaserLineInner, shot_sfx) == 0x350, "LaserLineInner::shot_sfx");

// A straight laser that flies like a bullet (ECL laserOn, et_ex LASER).
// The name is ZUN's, from RTTI.
// VTABLE: TH16 0x492424
class LaserLineInf : public LaserDataInf
{
  public:
    LaserLineInner inner;
    AnmVm vm_92c;
    AnmVm vm_f28;
    AnmVm vm_1524;

    LaserLineInf();
    // The constructor as clone has it inlined; the real one is
    // DECOMP_NOINLINE for its other callers.
    struct InlineCtor
    {
    };
    __forceinline LaserLineInf(InlineCtor)
    {
    }

    virtual void get_point(f32 distance, Float3 *out);
    DECOMP_NOINLINE virtual void run_ex();
    virtual i32 initialize(void *params);
    virtual i32 on_tick();
    virtual i32 on_draw();
    virtual i32 on_destroy();
    virtual i32 sum_rect_damage(Float3 *pos, Float3 *size, f32 rect_angle, i32 unused, i32 skip_invuln, i32 *boss_hit);
    virtual i32 cancel_as_bomb_rectangle(Float3 *center, Float3 *size, f32 rect_angle, i32 mode, i32 skip_invuln);
    virtual i32 cancel_as_bomb_circle(Float3 *center, f32 radius, i32 mode, i32 skip_invuln);
    virtual i32 cancel(i32 mode, i32 skip_invuln);
    virtual i32 touches_circle(Float3 *pos, f32 radius);
    virtual i32 check_graze_or_kill(i32 graze_only);
    virtual i32 step_ex_accel();
    virtual i32 step_ex_angle();
    virtual i32 step_ex_bounce();
    virtual LaserDataInf *clone();

    // Sprite mapping callback 2 of the line laser VMs: the sprite of the
    // laser's color (ExpHP: AnmVm::on_sprite_set__2).
    static i32 __fastcall on_sprite_set(AnmVm *vm, i32 sprite);
};

// Parameters of an infinite laser, filled in by ECL before the laser is
// created. Layout from ExpHP (zLaserInfiniteInner); his field names say
// which BulletManager shooter field each one comes from.
struct LaserInfiniteInnerData
{
    D3DXVECTOR3 start_pos;
    // Moves the laser's origin each frame; set by ECL laserTrajectory (z
    // always 0).
    D3DXVECTOR3 velocity;
    f32 ang_aim;
    f32 laser_st_rotation;
    f32 target_length;
    f32 initial_length;
    f32 width;
    // ExpHP: spd1.
    f32 speed;
    // laserTiming: frames of the thin warning line, of widening, at full
    // width and of shrinking (LaserState).
    i32 start_time;
    i32 expand_time;
    i32 duration;
    i32 shrink_time;
    i32 shot_sfx;
    i32 shot_transform_sfx;
    i32 laser_st_on_arg_1;
    f32 distance;
    // Initial cursor into the 18-entry et_ex instruction sequence.
    i32 initial_ex_index;
    i32 type;
    i32 color;
    u32 flags;
    BulletEx ex[0x12];

};

// The embedded member's constructor is inlined at LaserInfiniteInf's
// initialization point; the ECL temporary has a distinct out-of-line type.
struct LaserInfiniteInnerInline : LaserInfiniteInnerData
{
    __forceinline LaserInfiniteInnerInline()
    {
        memset(this, 0, sizeof(*this));
        speed = 8.0f;
    }
};
struct LaserInfiniteInner : LaserInfiniteInnerData
{
    DECOMP_NOINLINE LaserInfiniteInner();
};
static_assert(offsetof(LaserInfiniteInnerData, target_length) == 0x20, "infinite laser target length offset");
static_assert(offsetof(LaserInfiniteInnerData, initial_length) == 0x24, "infinite laser initial length offset");
static_assert(offsetof(LaserInfiniteInnerData, width) == 0x28, "infinite laser width offset");
static_assert(offsetof(LaserInfiniteInnerData, initial_ex_index) == 0x50,
              "infinite laser et_ex cursor offset");
static_assert(sizeof(LaserInfiniteInnerData) == 0x378, "LaserInfiniteInnerData size");
static_assert(sizeof(LaserInfiniteInner) == sizeof(LaserInfiniteInnerData), "LaserInfiniteInner size");
static_assert(sizeof(LaserInfiniteInnerInline) == sizeof(LaserInfiniteInnerData), "LaserInfiniteInnerInline size");

// A laser fixed at its origin that warns, widens, stays and shrinks
// (ECL laserStOn). The name is ZUN's, from RTTI.
// VTABLE: TH16 0x4923b8
class LaserInfiniteInf : public LaserDataInf
{
  public:
    LaserInfiniteInnerInline inner;
    i32 unk_94c;
    AnmVm vm_950;
    AnmVm vm_f4c;

    LaserInfiniteInf();

    virtual void get_point(f32 distance, Float3 *out);
    virtual void run_ex();
    virtual i32 initialize(void *params);
    virtual i32 on_tick();
    virtual i32 on_draw();
    virtual i32 on_destroy();
    virtual i32 sum_rect_damage(Float3 *pos, Float3 *size, f32 rect_angle, i32 unused, i32 skip_invuln, i32 *boss_hit);
    virtual i32 cancel_as_bomb_rectangle(Float3 *center, Float3 *size, f32 rect_angle, i32 mode, i32 skip_invuln);
    virtual i32 cancel_as_bomb_circle(Float3 *center, f32 radius, i32 mode, i32 skip_invuln);
    virtual i32 cancel(i32 mode, i32 skip_invuln);
    virtual i32 touches_circle(Float3 *pos, f32 radius);
    virtual i32 check_graze_or_kill(i32 graze_only);
};

// Motion model of one curved-laser path node, as used by the et_ex handlers.
enum LaserCurveMotionMode : i32
{
    LASER_CURVE_MOTION_STRAIGHT = 0,
    LASER_CURVE_MOTION_ACCEL = 1,
    LASER_CURVE_MOTION_ANGLE_ACCEL = 2,
};

// One stretch of a curvy laser's path: its head follows the nodes in
// turn, and the segments retrace them.
struct LaserCurveNode
{
    LaserCurveNode *next;
    LaserCurveNode *prev;
    // The node's stretch of the curve in time (end 999999 for the last).
    f32 start_time;
    f32 end_time;
    // Straight motion, speed/velocity acceleration, or angular acceleration.
    LaserCurveMotionMode mode;
    Float3 velocity;
    Float3 start_pos;
    f32 angle;
    f32 speed;
    f32 speed_delta;
    f32 angle_delta;

    LaserCurveNode()
    {
    }

    // Copies field by field (a split-off laser copies the node list); the
    // implicit copy would be one block move.
    LaserCurveNode &operator=(const LaserCurveNode &other)
    {
        next = other.next;
        prev = other.prev;
        start_time = other.start_time;
        end_time = other.end_time;
        mode = other.mode;
        velocity = other.velocity;
        start_pos = other.start_pos;
        angle = other.angle;
        speed = other.speed;
        speed_delta = other.speed_delta;
        angle_delta = other.angle_delta;
        return *this;
    }

    // 0x438370. Steps a point of the curve back by one frame of this node's
    // motion (t is the node time, its fraction the part of the frame).
    void step_back(Float3 *out_pos, f32 *out_speed, f32 *out_angle, Float3 *pos, f32 speed, f32 angle, f32 t);
    // 0x437ee0. Where the node's motion is at the given time (from
    // start_time on), with its speed and angle there.
    void get_state(Float3 *out_pos, f32 *out_speed, f32 *out_angle, f32 time);
};

static_assert(offsetof(LaserCurveNode, mode) == 0x10, "curve node motion mode offset");
static_assert(sizeof(LaserCurveNode) == 0x3c, "curve node binary layout");

// Parameters of a curvy laser. Layout from ExpHP (zLaserCurveInner); his
// field names say which BulletManager shooter field each one comes from.
struct LaserCurveInner
{
    D3DXVECTOR3 start_pos;
    f32 ang_aim;
    f32 width;
    // ExpHP: spd1.
    f32 speed;
    i32 type;
    i32 color;
    // Number of segments (ExpHP: __bmgr_350).
    i32 segment_count;
    f32 distance;
    // Only ECL laserCuOn sets the low bit in this configuration word.
    u32 creation_flags;
    BulletEx ex[0x12];
    i32 shot_sfx;
    i32 shot_transform_sfx;
    // ECL et_ex cursor used to initialize a newly spawned curve laser.
    i32 initial_ex_index;
    // Set when a bomb splits a laser: the node list and time the new piece
    // continues from.
    LaserCurveNode *source_nodes;
    f32 source_time;

    LaserCurveInner()
    {
        memset(this, 0, sizeof(*this));
    }
};

enum LaserCurveCreationFlags
{
    LASER_CURVE_CREATED_BY_ECL = 1 << 0,
};
static_assert(offsetof(LaserCurveInner, creation_flags) == 0x28,
              "curve laser configuration flags offset");
static_assert(offsetof(LaserCurveInner, initial_ex_index) == 0x34c,
              "curve laser initial et_ex index offset");
static_assert(sizeof(LaserCurveInner) == 0x358, "curve laser parameter layout");

// One point of a curvy laser's body (LaserCurveInf::segments holds
// segment_count of them).
struct LaserCurveSegment
{
    Float3 pos;
    // Segment-local offset: zeroed on creation, with the first segment
    // initially carrying the curve's tip offset.
    Float3 offset;
    // Direction and length of the piece to the next point.
    f32 angle;
    f32 length;
};
static_assert(sizeof(LaserCurveSegment) == 0x20, "curve segment binary layout");

// A curvy laser: segment_count points that follow the head's path (ECL
// laserCuOn). The name is ZUN's, from RTTI.
// VTABLE: TH16 0x4922e0
class LaserCurveInf : public LaserDataInf
{
  public:
    LaserCurveInner inner;
    AnmVm vm_92c;
    AnmVm vm_f28;
    // Array of segment_count typed curve segments, owned by this laser.
    LaserCurveSegment *segments;
    // Two RenderVertex144 records per segment, rebuilt for drawing.
    RenderVertex144 *vertices;
    // Head of a list of heap nodes; never a real node itself.
    LaserCurveNode nodes;

    LaserCurveInf();

    virtual void get_point(f32 distance, Float3 *out);
    DECOMP_NOINLINE virtual void run_ex();
    virtual i32 initialize(void *params);
    virtual i32 on_tick();
    virtual i32 on_draw();
    virtual i32 on_destroy();
    virtual i32 sum_rect_damage(Float3 *pos, Float3 *size, f32 rect_angle, i32 unused, i32 skip_invuln, i32 *boss_hit);
    virtual i32 cancel_as_bomb_rectangle(Float3 *center, Float3 *size, f32 rect_angle, i32 mode, i32 skip_invuln);
    virtual i32 cancel_as_bomb_circle(Float3 *center, f32 radius, i32 mode, i32 skip_invuln);
    virtual i32 cancel(i32 mode, i32 skip_invuln);
    virtual i32 touches_circle(Float3 *pos, f32 radius);
    virtual i32 check_graze_or_kill(i32 graze_only);
    virtual i32 step_ex_accel();
    virtual i32 step_ex_angle_accel();
    virtual i32 step_ex_angle();
    DECOMP_NOINLINE virtual i32 step_ex_offscreen();

    HARNESS_CALLED LaserCurveNode *append_node(f32 value);

    // Sprite mapping callback 3: one sprite per color, from 0x20c on (ExpHP:
    // AnmVm::on_sprite_set__3).
    static i32 __fastcall on_sprite_set(AnmVm *vm, i32 sprite);
};

// Parameters of a beam laser (ECL 713).
struct LaserBeamInner
{
    D3DXVECTOR3 start_pos;
    u8 unk_c[0x18 - 0xc];
    f32 ang_aim;
    u8 unk_1c[4];
    // Third laserNew argument.
    f32 length;
    f32 width;
    // Instruction 713's second argument.
    i32 id;
    i32 color;
    f32 distance;
    // The shooter's laser_timing.start_time (also the beam timing).
    i32 timing;
    // Low bit written by ECL 714; its downstream meaning is still unknown.
    u32 ecl_beam_flag : 1;
    u32 flags_38_rest : 31;
    BulletEx ex[0x12];

    LaserBeamInner()
    {
        memset(this, 0, sizeof(*this));
    }
};

// A beam laser (ECL 713). The name is ZUN's, from RTTI.
// VTABLE: TH16 0x49234c
class LaserBeamInf : public LaserDataInf
{
  public:
    LaserBeamInner inner;
    AnmVm vm_928;
    i32 unk_f24;
    // Filled with the length on creation.
    f32 unk_f28[0x200];
    u8 unk_1728[0x1f28 - 0x1728];

    LaserBeamInf();

    virtual void get_point(f32 distance, Float3 *out);
    virtual void run_ex();
    // ECL 714: only beam lasers retain the low bit of this value.
    virtual void set_beam_flag(i32 value);
    virtual i32 initialize(void *params);
    virtual i32 on_tick();
    virtual i32 on_draw();
    virtual i32 on_destroy();
    virtual i32 sum_rect_damage(Float3 *pos, Float3 *size, f32 rect_angle, i32 unused, i32 skip_invuln, i32 *boss_hit);
    virtual i32 cancel(i32 mode, i32 skip_invuln);
    virtual i32 touches_circle(Float3 *pos, f32 radius);
};

enum LaserKind : i32
{
    LASER_LINE = 0,
    LASER_INFINITE = 1,
    LASER_CURVE = 2,
    LASER_BEAM = 3,
};
static_assert(sizeof(LaserKind) == sizeof(i32), "laser kind is a signed 32-bit field");
static_assert(sizeof(LaserState) == sizeof(i32), "laser state is a signed 32-bit field");

// Owns every live laser, kept in a list behind a dummy head.
struct LaserManager
{
    u32 unk_0;
    UpdateFunc *on_tick;
    UpdateFunc *on_draw;
    // Never used as a laser; memset clears even its vtable pointer.
    LaserDataInf list_head;
    LaserDataInf *list_tail;
    i32 list_length;
    // Id of the newest laser; ids start at 0x10000.
    i32 last_id;
    Float3 cancel_pos;
    Float3 cancel_pos_2;
    AnmLoaded *bullet_anm;
    // Summed by the sum_rect_damage variants: 18 to 22 for each point of a
    // laser inside their rectangle, by laser width. Nothing reads it.
    i32 rect_damage_sum;
    u8 unk_60c[4];

    LaserManager();
    ~LaserManager();
    static LaserManager *create();
    i32 initialize();
    void destroy_all();
    i32 on_tick_body();
    static i32 __fastcall on_tick_callback(LaserManager *mgr);
    static i32 __fastcall on_draw_callback(LaserManager *mgr);

    // These reach the manager through g_LaserManager; LTCG drops this.
    HARNESS_CALLED i32 allocate_new_laser(LaserKind kind, void *params);
    HARNESS_CALLED i32 cancel_in_rectangle(Float3 *center, Float3 *size, f32 angle, i32 mode, i32 skip_invuln);
    static i32 cancel_all();
    HARNESS_CALLED i32 cancel_in_radius(Float3 *pos, f32 radius, i32 mode, i32 skip_invuln);
    HARNESS_CALLED i32 clear_all(i32 mode, i32 skip_invuln);
    // 0x41aa40. The laser with the given id, NULL if there is none. The
    // second argument is the same at every call site; LTCG folded it.
    HARNESS_CALLED LaserDataInf *find_by_id(i32 id, i32 unused);

    // Shared rectangle cancellation; Marisa's bomb also inlines this traversal.
    __forceinline i32 cancel_in_rectangle_inline(Float3 *center, Float3 *size, f32 angle, i32 mode, i32 skip_invuln)
    {
        i32 cancelled = 0;
        LaserDataInf *laser = list_head.next;
        cancel_pos = *center;
        cancel_pos_2 = *size;
        while (laser != NULL)
        {
            LaserDataInf *next = laser->next;
            if (laser->state != LASER_STATE_CANCELLED && laser->ticked)
            {
                cancelled += laser->cancel_as_bomb_rectangle(center, size, angle, mode, skip_invuln);
            }
            laser = next;
        }
        return cancelled;
    }

    // cancel_in_radius as the season releases have it inlined, without the
    // count. Our build needs the __forceinline to agree.
    __forceinline i32 cancel_in_radius_inline(Float3 *pos, f32 radius, i32 mode, i32 skip_invuln)
    {
        i32 cancelled = 0;
        LaserDataInf *laser = list_head.next;
        cancel_pos = *pos;
        while (laser != NULL)
        {
            LaserDataInf *next = laser->next;
            if (laser->state != LASER_STATE_CANCELLED)
            {
                cancelled += laser->cancel_as_bomb_circle(pos, radius, mode, skip_invuln);
            }
            laser = next;
        }
        return cancelled;
    }

    void append(LaserDataInf *laser)
    {
        LaserDataInf *tail = list_tail;
        laser->prev = tail;
        tail->next = laser;
        list_length++;
        list_tail = laser;
    }

    void destroy(LaserDataInf *laser)
    {
        laser->on_destroy();
        list_length--;
        laser->unlink();
        if (list_tail == laser)
        {
            list_tail = laser->prev;
        }
        delete laser;
    }
};

extern LaserManager *g_LaserManager;
