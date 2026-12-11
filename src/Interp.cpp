#include <math.h>

#include "Interp.h"

// A zero vector that is never written (ExpHP:
// SEEMINGLY_CONST_ZERO_VEC_4d9dc4); interpolators take their unused bezier
// control points from it, and bullet code passes it by address.
// GLOBAL: TH16 0x4d9dc4
Float3 g_zero_vec;

// A parabola through (a, 0) rescaled to run from 0 to 1, so it dips below 0
// first.
static inline f32 ease_in_back(f32 x, f32 a)
{
    return ((x - a) * (x - a) / ((1.0f - a) * (1.0f - a)) - a * a / ((1.0f - a) * (1.0f - a))) /
           (1.0f - a * a / ((1.0f - a) * (1.0f - a)));
}

// Keep the piecewise quadratic and sine return expressions together;
// splitting them into assignments changes the generated result paths.
// FUNCTION: TH16 0x4033f0
HARNESS_CALLED f32 interp_common_methods(i32 mode, f32 time, f32 end_time)
{
    if (end_time == 0.0f)
    {
        return 1.0f;
    }
    f32 x = time / end_time;
    switch (mode)
    {
    case INTERP_EASE_IN_2:
        return x * x;
    case INTERP_EASE_OUT_2:
        return 1.0f - (1.0f - x) * (1.0f - x);
    case INTERP_EASE_IN_3:
        return x * x * x;
    case INTERP_EASE_OUT_3:
        return 1.0f - (1.0f - x) * (1.0f - x) * (1.0f - x);
    case INTERP_EASE_IN_4:
        return x * x * x * x;
    case INTERP_EASE_OUT_4:
        return 1.0f - (1.0f - x) * (1.0f - x) * (1.0f - x) * (1.0f - x);
    case INTERP_EASE_IN_OUT_2:
        x *= 2.0f;
        return x < 1.0f ? x * x * 0.5f
                        : (2.0f - (2.0f - x) * (2.0f - x)) * 0.5f;
    case INTERP_EASE_OUT_IN_2:
        x *= 2.0f;
        if (x < 1.0f)
        {
            x = 0.5f - (1.0f - x) * (1.0f - x) * 0.5f;
        }
        else
        {
            x = (x - 1.0f) * (x - 1.0f) * 0.5f + 0.5f;
        }
        return x;
    case INTERP_EASE_IN_OUT_3:
        x *= 2.0f;
        if (x < 1.0f)
        {
            x = x * x * x;
        }
        else
        {
            x = 2.0f - (2.0f - x) * (2.0f - x) * (2.0f - x);
        }
        return x * 0.5f;
    case INTERP_EASE_OUT_IN_3:
        x *= 2.0f;
        if (x < 1.0f)
        {
            x = 0.5f - (1.0f - x) * (1.0f - x) * (1.0f - x) * 0.5f;
        }
        else
        {
            x = (x - 1.0f) * (x - 1.0f) * (x - 1.0f) * 0.5f + 0.5f;
        }
        return x;
    case INTERP_EASE_IN_OUT_4:
        x *= 2.0f;
        if (x < 1.0f)
        {
            x = x * x * x * x;
        }
        else
        {
            x = 2.0f - (2.0f - x) * (2.0f - x) * (2.0f - x) * (2.0f - x);
        }
        return x * 0.5f;
    case INTERP_EASE_OUT_IN_4:
        x *= 2.0f;
        if (x < 1.0f)
        {
            x = 0.5f - (1.0f - x) * (1.0f - x) * (1.0f - x) * (1.0f - x) * 0.5f;
        }
        else
        {
            x = (x - 1.0f) * (x - 1.0f) * (x - 1.0f) * (x - 1.0f) * 0.5f + 0.5f;
        }
        return x;
    case INTERP_FORCE_INITIAL:
        return 0.0f;
    case INTERP_FORCE_FINAL:
        return 1.0f;
    case INTERP_EASE_OUT_SINE:
        return sinf(x * ZUN_PI * 0.5f);
    case INTERP_EASE_IN_SINE:
        return 1.0f - sinf(x * ZUN_PI * 0.5f + ZUN_PI / 2);
    case INTERP_EASE_IN_OUT_SINE:
        x *= 2.0f;
        if (x < 1.0f)
        {
            return sinf(x * ZUN_PI * 0.5f) * 0.5f;
        }
        return (1.0f - sinf(x * ZUN_PI * 0.5f)) * 0.5f + 0.5f;
    case INTERP_EASE_OUT_IN_SINE:
        x *= 2.0f;
        return x < 1.0f ? (1.0f - sinf(x * ZUN_PI * 0.5f + ZUN_PI / 2)) * 0.5f
                        : sinf((x - 1.0f) * ZUN_PI * 0.5f) * 0.5f + 0.5f;
    case INTERP_EASE_IN_BACK_A:
        return ease_in_back(x, 0.25f);
    case INTERP_EASE_IN_BACK_B:
        return ease_in_back(x, 0.3f);
    case INTERP_EASE_IN_BACK_C:
        return ease_in_back(x, 0.35f);
    case INTERP_EASE_IN_BACK_D:
        return ease_in_back(x, 0.38f);
    case INTERP_EASE_IN_BACK_E:
        return ease_in_back(x, 0.4f);
    case INTERP_EASE_OUT_BACK_A:
        return 1.0f - ease_in_back(1.0f - x, 0.25f);
    case INTERP_EASE_OUT_BACK_B:
        return 1.0f - ease_in_back(1.0f - x, 0.3f);
    case INTERP_EASE_OUT_BACK_C:
        return 1.0f - ease_in_back(1.0f - x, 0.35f);
    case INTERP_EASE_OUT_BACK_D:
        return 1.0f - ease_in_back(1.0f - x, 0.38f);
    case INTERP_EASE_OUT_BACK_E:
        return 1.0f - ease_in_back(1.0f - x, 0.4f);
    }
    return x;
}

// Retained by game callers. Forcing a linker root hides its register use
// from LTCG and adds an XMM reload when Bullet::run_ex continues after reset.
// FUNCTION: TH16 0x417180 NATURAL_LINK
void InterpFloat::reset()
{
    time.reset();
}

// FUNCTION: TH16 0x4171c0
HARNESS_CALLED f32 InterpFloat::step()
{
    if (end_time > 0)
    {
        time.tick();
        if (time.current >= end_time)
        {
            time.set(end_time);
            end_time = 0;
            if (method == INTERP_CONSTANT_VELOCITY || method == INTERP_CONSTANT_ACCEL)
            {
                return initial;
            }
            return goal;
        }
    }
    else if (end_time == 0)
    {
        if (method == INTERP_CONSTANT_VELOCITY || method == INTERP_CONSTANT_ACCEL)
        {
            return initial;
        }
        return goal;
    }
    if (method == INTERP_CONSTANT_VELOCITY)
    {
        // Constant velocity: goal is the step.
        initial += goal;
        current = initial;
        return current;
    }
    else if (method == INTERP_CONSTANT_ACCEL)
    {
        // Constant acceleration: goal is added to the step.
        initial += bezier_2;
        bezier_2 = bezier_2 + goal;
        // Copied as an integer (mov eax; mov) and current reloaded for the
        // return, as in the original; a float assignment forwards xmm0.
        *(i32 *)&current = *(i32 *)&initial;
        return current;
    }
    else if (method == INTERP_BEZIER)
    {
        // Cubic Hermite curve; the bezier fields are the tangents.
        f32 t = time.current_f / (f32)end_time;
        current = t * t * (3.0f - 2.0f * t) * goal + (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f) * initial +
                  (1.0f - t) * (1.0f - t) * t * bezier_1 + (t - 1.0f) * t * t * bezier_2;
        return current;
    }
    current = interp_common_methods(method, time.current_f, (f32)end_time) * (goal - initial) + initial;
    return current;
}

// Retained by the enemy ECL dispatcher, which preserves its duration
// across this call. Let LTCG see the actual callers.
// FUNCTION: TH16 0x425530 NATURAL_LINK
DECOMP_NOINLINE void InterpFloat2::reset_timer()
{
    time = 0;
}

// FUNCTION: TH16 0x406200
void InterpFloat3::reset_timer()
{
    time = 0;
}

// The ECL position interpolators preserve their position selection across
// this timer reset. Its only original caller is the enemy dispatcher.
// FUNCTION: TH16 0x425870 NATURAL_LINK
DECOMP_NOINLINE void InterpStrange1::reset_timer()
{
    time = 0;
}

// FUNCTION: TH16 0x4643b0
i32 InterpInt::step()
{
    if (end_time > 0)
    {
        time.tick();
        if (time.current >= end_time)
        {
            time.set(end_time);
            end_time = 0;
            if (method == INTERP_CONSTANT_VELOCITY || method == INTERP_CONSTANT_ACCEL)
            {
                return initial;
            }
            return goal;
        }
    }
    else if (end_time == 0)
    {
        if (method == INTERP_CONSTANT_VELOCITY || method == INTERP_CONSTANT_ACCEL)
        {
            return initial;
        }
        return goal;
    }
    if (method == INTERP_CONSTANT_VELOCITY)
    {
        initial += goal;
        current = initial;
        return current;
    }
    else if (method == INTERP_CONSTANT_ACCEL)
    {
        initial += bezier_2;
        bezier_2 = bezier_2 + goal;
        // Copied as an integer (mov eax; mov) and current reloaded for the
        // return, as in the original; a float assignment forwards xmm0.
        *(i32 *)&current = *(i32 *)&initial;
        return current;
    }
    else if (method == INTERP_BEZIER)
    {
        f32 t = time.current_f / (f32)end_time;
        current = t * t * (3.0f - 2.0f * t) * goal + (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f) * initial +
                  (1.0f - t) * (1.0f - t) * t * bezier_1 + (t - 1.0f) * t * t * bezier_2;
        return current;
    }
    current = interp_common_methods(method, time.current_f, (f32)end_time) * (goal - initial) + initial;
    return current;
}

// The fields are read through a local copy of this, as in InterpFloat3::step.
static __forceinline D3DXVECTOR2 interp_add_vec2_x_lhs(const D3DXVECTOR2 &a, const D3DXVECTOR2 &b)
{
    return D3DXVECTOR2(*(volatile const f32 *)&a.x + b.x, a.y + b.y);
}

// FUNCTION: TH16 0x463d40
HARNESS_CALLED D3DXVECTOR2 InterpFloat2::step()
{
    InterpFloat2 *self = this;
    if (self->end_time > 0)
    {
        self->time.tick_nested();
        if (self->time.current >= self->end_time)
        {
            self->time.set(self->end_time);
            self->end_time = 0;
            if (self->method == INTERP_CONSTANT_VELOCITY || self->method == INTERP_CONSTANT_ACCEL)
            {
                return self->initial;
            }
            return self->goal;
        }
    }
    else if (self->end_time == 0)
    {
        if (self->method == INTERP_CONSTANT_VELOCITY || self->method == INTERP_CONSTANT_ACCEL)
        {
            return self->initial;
        }
        return self->goal;
    }
    if (self->method == INTERP_CONSTANT_VELOCITY)
    {
        D3DXVECTOR2 tmp = self->initial;
        self->initial = self->goal + tmp;
        self->current = self->initial;
    }
    else if (self->method == INTERP_CONSTANT_ACCEL)
    {
        D3DXVECTOR2 tmp = self->initial;
        self->initial = interp_add_vec2_x_lhs(tmp, self->bezier_2);
        self->bezier_2 = self->bezier_2 + self->goal;
        self->current = self->initial;
    }
    else if (self->method == INTERP_BEZIER)
    {
        f32 t = self->time.current_f / (f32)self->end_time;
        f32 c_initial = (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f);
        f32 c_goal = t * t * (3.0f - 2.0f * t);
        f32 c_bezier_1 = (1.0f - t) * (1.0f - t) * t;
        f32 c_bezier_2 = (t - 1.0f) * t * t;
        self->current = self->initial * c_initial + self->goal * c_goal + self->bezier_1 * c_bezier_1 +
                        self->bezier_2 * c_bezier_2;
    }
    else
    {
        f32 duration = (f32)self->end_time;
        f32 frame = self->time.current_f;
        InterpMode method = self->method;
        f32 x = interp_common_methods(method, frame, duration);
        self->current = (self->goal - self->initial) * x + self->initial;
    }
    return D3DXVECTOR2(self->current.x, self->current.y);
}

// Advance the integer frame and return fractional time for one caller writeback.
static inline f32 advance_interp_time(ZunTimer &time)
{
    f32 *speed = time.speed();
    i32 cur = time.current;
    f32 value;
    time.previous = cur;
    if (speed == NULL || (*speed > 0.99f && *speed < 1.01f))
    {
        cur++;
        value = time.current_f + 1.0f;
    }
    else
    {
        value = time.current_f + *speed;
        cur = (i32)value;
    }
    time.current = cur;
    return value;
}

// The fields are read through a local copy of this: through this itself LTCG
// gave the bezier terms other registers (1.0f in xmm5, the original's xmm6)
// and took the operands of the adds in another order.
// The original writes fractional time before reloading end_time. The
// separate observable accesses preserve that order across LTCG.
// FUNCTION: TH16 0x406e10
D3DXVECTOR3 InterpFloat3::step()
{
    InterpFloat3 *self = this;
    i32 end_time;
    if (self->end_time > 0)
    {
        *(volatile f32 *)&self->time.current_f = advance_interp_time(self->time);
        end_time = *(volatile i32 *)&self->end_time;
        if (self->time.current >= end_time)
        {
            self->time.set(end_time);
            self->end_time = 0;
            if (self->method == INTERP_CONSTANT_VELOCITY || self->method == INTERP_CONSTANT_ACCEL)
            {
                return self->initial;
            }
            return self->goal;
        }
    }
    else if (self->end_time == 0)
    {
        if (self->method == INTERP_CONSTANT_VELOCITY || self->method == INTERP_CONSTANT_ACCEL)
        {
            return self->initial;
        }
        return self->goal;
    }
    else
    {
        end_time = self->end_time;
    }
    if (self->method == INTERP_CONSTANT_VELOCITY)
    {
        D3DXVECTOR3 tmp = self->initial;
        self->initial = self->goal + tmp;
        self->current = self->initial;
    }
    else if (self->method == INTERP_CONSTANT_ACCEL)
    {
        D3DXVECTOR3 tmp = self->initial;
        self->initial = tmp + self->bezier_2;
        self->bezier_2 = self->bezier_2 + self->goal;
        self->current = self->initial;
    }
    else if (self->method == INTERP_BEZIER)
    {
        f32 t = self->time.current_f / (f32)end_time;
        f32 c_initial = (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f);
        f32 c_goal = t * t * (3.0f - 2.0f * t);
        f32 c_bezier_1 = (1.0f - t) * (1.0f - t) * t;
        f32 c_bezier_2 = (t - 1.0f) * t * t;
        self->current = self->initial * c_initial + self->goal * c_goal + self->bezier_1 * c_bezier_1 +
                        self->bezier_2 * c_bezier_2;
    }
    else
    {
        f32 x = interp_common_methods(self->method, self->time.current_f, (f32)end_time);
        self->current = (self->goal - self->initial) * x + self->initial;
    }
    return self->current;
}

// The radial pair is returned as a vector value, as in the ordinary 2D step.
// The two original bodies differ only in their rebased curve call.
// FUNCTION: TH16 0x425570
HARNESS_CALLED D3DXVECTOR2 InterpFloat2::step_radial_dist()
{
    InterpFloat2 *self = this;
    if (self->end_time > 0)
    {
        self->time.tick_nested();
        if (self->time.current >= self->end_time)
        {
            self->time.set(self->end_time);
            self->end_time = 0;
            if (self->method == INTERP_CONSTANT_VELOCITY || self->method == INTERP_CONSTANT_ACCEL)
            {
                return self->initial;
            }
            return self->goal;
        }
    }
    else if (self->end_time == 0)
    {
        if (self->method == INTERP_CONSTANT_VELOCITY || self->method == INTERP_CONSTANT_ACCEL)
        {
            return self->initial;
        }
        return self->goal;
    }
    if (self->method == INTERP_CONSTANT_VELOCITY)
    {
        D3DXVECTOR2 tmp = self->initial;
        self->initial = self->goal + tmp;
        self->current = self->initial;
    }
    else if (self->method == INTERP_CONSTANT_ACCEL)
    {
        D3DXVECTOR2 tmp = self->initial;
        self->initial = interp_add_vec2_x_lhs(tmp, self->bezier_2);
        self->bezier_2 = self->bezier_2 + self->goal;
        self->current = self->initial;
    }
    else if (self->method == INTERP_BEZIER)
    {
        f32 t = self->time.current_f / (f32)self->end_time;
        f32 c_initial = (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f);
        f32 c_goal = t * t * (3.0f - 2.0f * t);
        f32 c_bezier_1 = (1.0f - t) * (1.0f - t) * t;
        f32 c_bezier_2 = (t - 1.0f) * t * t;
        self->current = self->initial * c_initial + self->goal * c_goal + self->bezier_1 * c_bezier_1 +
                        self->bezier_2 * c_bezier_2;
    }
    else
    {
        f32 duration = (f32)self->end_time;
        f32 frame = self->time.current_f;
        InterpMode method = self->method;
        f32 x = interp_common_methods(method, frame, duration);
        self->current = (self->goal - self->initial) * x + self->initial;
    }
    return D3DXVECTOR2(self->current.x, self->current.y);
}

// The per-axis loop is a do-while: as a for loop the constant acceleration
// case loaded bezier_2 before initial.
// TODO: recover the acceleration integer copy and returned Z load order.
// Earlier copy/store controls changed register allocation across the owner.
// FUNCTION: TH16 0x4258b0
D3DXVECTOR3 InterpStrange1::step()
{
    if (end_time > 0)
    {
        time.tick();
        if (time.current >= end_time)
        {
            time.set(end_time);
            end_time = 0;
            if (method_for_3d == INTERP_CONSTANT_VELOCITY || method_for_3d == INTERP_CONSTANT_ACCEL)
            {
                return initial;
            }
            return goal;
        }
    }
    else if (end_time == 0)
    {
        if (method_for_3d == INTERP_CONSTANT_VELOCITY || method_for_3d == INTERP_CONSTANT_ACCEL)
        {
            return initial;
        }
        return goal;
    }
    if (!(axis_flags & INTERP_STRANGE_PER_AXIS))
    {
        if (method_for_3d == INTERP_CONSTANT_VELOCITY)
        {
            D3DXVECTOR3 tmp = initial;
            initial = tmp + goal;
            current = initial;
        }
        else if (method_for_3d == INTERP_CONSTANT_ACCEL)
        {
            D3DXVECTOR3 tmp = initial;
            initial = bezier_2 + tmp;
            bezier_2 = goal + bezier_2;
            current = initial;
        }
        else if (method_for_3d == INTERP_BEZIER)
        {
            f32 t = time.current_f / (f32)end_time;
            f32 c_initial = (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f);
            f32 c_goal = t * t * (3.0f - 2.0f * t);
            f32 c_bezier_1 = (1.0f - t) * (1.0f - t) * t;
            f32 c_bezier_2 = (t - 1.0f) * t * t;
            current = initial * c_initial + goal * c_goal + bezier_1 * c_bezier_1 + bezier_2 * c_bezier_2;
        }
        else
        {
            f32 x = interp_common_methods(method_for_3d, time.current_f, (f32)end_time);
            current = (goal - initial) * x + initial;
        }
    }
    else
    {
        register i32 i = 0;
        do
        {
            if (methods_1d[i] == INTERP_CONSTANT_VELOCITY)
            {
                initial[i] = goal[i] + initial[i];
                current[i] = initial[i];
            }
            else if (methods_1d[i] == INTERP_CONSTANT_ACCEL)
            {
                // bezier_2 is the velocity here and goal the acceleration;
                // the new velocity is computed before current is set.
                initial[i] = bezier_2[i] + initial[i];
                f32 velocity = bezier_2[i] + goal[i];
                memcpy(&current[i], &initial[i], sizeof(f32));
                bezier_2[i] = velocity;
            }
            else if (methods_1d[i] == INTERP_BEZIER)
            {
                f32 t = time.current_f / (f32)end_time;
                current[i] = (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f) * initial[i] +
                             t * t * (3.0f - 2.0f * t) * goal[i] + (1.0f - t) * (1.0f - t) * t * bezier_1[i] +
                             (t - 1.0f) * t * t * bezier_2[i];
            }
            else
            {
                f32 x = interp_common_methods(methods_1d[i], time.current_f, (f32)end_time);
                current[i] = (goal[i] - initial[i]) * x + initial[i];
            }
        } while (++i < 3);
    }
    return current;
}

// The timer tick is tick_nested (the whole-frame step written twice), which
// keeps 1.0f in a register and merges the stores like the original.
// FUNCTION: TH16 0x464590
HARNESS_CALLED Int3 InterpInt3::step()
{
    if (end_time > 0)
    {
        time.tick_nested();
        if (time.current >= end_time)
        {
            time.set(end_time);
            end_time = 0;
            if (method == INTERP_CONSTANT_VELOCITY || method == INTERP_CONSTANT_ACCEL)
            {
                return initial;
            }
            return goal;
        }
    }
    else if (end_time == 0)
    {
        if (method == INTERP_CONSTANT_VELOCITY || method == INTERP_CONSTANT_ACCEL)
        {
            return initial;
        }
        return goal;
    }
    if (method == INTERP_CONSTANT_VELOCITY)
    {
        Int3 tmp = initial;
        initial = tmp + goal;
        current = initial;
    }
    else if (method == INTERP_CONSTANT_ACCEL)
    {
        Int3 tmp = initial;
        initial = tmp + bezier_2;
        bezier_2 = goal + bezier_2;
        current = initial;
    }
    else if (method == INTERP_BEZIER)
    {
        f32 t = time.current_f / (f32)end_time;
        f32 c_initial = (t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f);
        f32 c_goal = t * t * (3.0f - 2.0f * t);
        f32 c_bezier_1 = (1.0f - t) * (1.0f - t) * t;
        f32 c_bezier_2 = (t - 1.0f) * t * t;
        current = initial * c_initial + goal * c_goal + bezier_1 * c_bezier_1 + bezier_2 * c_bezier_2;
    }
    else
    {
        f32 x = interp_common_methods(method, time.current_f, (f32)end_time);
        current = (goal - initial) * x + initial;
    }
    return current;
}

// The alignment placeholder (decomp.h) gives the original's padded frame.
// FUNCTION: TH16 0x464080
HARNESS_CALLED ZunAngle InterpAngle::step()
{
    decomp_want_aligned_stack();
    if (end_time > 0)
    {
        time.tick();
        if (time.current >= end_time)
        {
            time.set(end_time);
            end_time = 0;
            if (method == INTERP_CONSTANT_VELOCITY || method == INTERP_CONSTANT_ACCEL)
            {
                return initial;
            }
            return goal;
        }
    }
    else if (end_time == 0)
    {
        if (method == INTERP_CONSTANT_VELOCITY || method == INTERP_CONSTANT_ACCEL)
        {
            return initial;
        }
        return goal;
    }
    if (method == INTERP_CONSTANT_VELOCITY)
    {
        ZunAngle tmp = initial;
        initial.value = wrap_angle(goal.value + tmp.value);
        current = initial;
        return current;
    }
    else if (method == INTERP_CONSTANT_ACCEL)
    {
        ZunAngle tmp = initial;
        initial.value = wrap_angle(bezier_2.value + tmp.value);
        bezier_2.value = wrap_angle(goal.value + bezier_2.value);
        current = initial;
        return current;
    }
    else if (method == INTERP_BEZIER)
    {
        f32 t = time.current_f / (f32)end_time;
        current = initial * ((t - 1.0f) * (t - 1.0f) * (2.0f * t + 1.0f))
                + goal * (t * t * (3.0f - 2.0f * t))
                + bezier_1 * ((1.0f - t) * (1.0f - t) * t)
                + bezier_2 * ((t - 1.0f) * t * t);
    }
    else
    {
        f32 x = interp_common_methods(method, time.current_f, (f32)end_time);
        current = (goal - initial) * x + initial;
    }
    return current;
}

// FUNCTION: TH16 0x464040
void InterpAngle::reset_time()
{
    time.reset();
}
