#include "ZunAngle.h"
#include "ZunMath.h"

// FUNCTION: TH16 0x4052e0
HARNESS_CALLED ZunAngle ZunAngle::operator+(f32 delta) const
{
    ZunAngle result;
    result.value = wrap_angle(value + delta);
    return result;
}

// FUNCTION: TH16 0x405340
HARNESS_CALLED ZunAngle::ZunAngle(f32 value)
{
    this->value = wrap_angle(value);
}

static __forceinline f32 shortest_angle_difference(f32 a, f32 b)
{
    if (a - b > ZUN_PI)
    {
        return a - (b + ZUN_2PI);
    }
    if (b - a > ZUN_PI)
    {
        return a - (b - ZUN_2PI);
    }
    return a - b;
}

// The shortest signed difference: a - b, taken the other way round the
// circle when that is shorter.
// FUNCTION: TH16 0x405390
HARNESS_CALLED ZunAngle ZunAngle::operator-(const ZunAngle &other) const
{
    ZunAngle result;
    result.value = wrap_angle(shortest_angle_difference(value, other.value));
    return result;
}

// FUNCTION: TH16 0x405420
HARNESS_CALLED ZunAngle &ZunAngle::operator+=(f32 delta)
{
    value = wrap_angle(value + delta);
    return *this;
}

// FUNCTION: TH16 0x405480
HARNESS_CALLED ZunAngle &ZunAngle::operator=(f32 value)
{
    this->value = wrap_angle(value);
    return *this;
}

// FUNCTION: TH16 0x4475f0
HARNESS_CALLED ZunAngle ZunAngle::operator*(f32 factor) const
{
    ZunAngle result;
    result.value = wrap_angle(value * factor);
    return result;
}

// FUNCTION: TH16 0x447650
HARNESS_CALLED ZunAngle ZunAngle::operator+(const ZunAngle &other) const
{
    ZunAngle result;
    result.value = wrap_angle(value + other.value);
    return result;
}
