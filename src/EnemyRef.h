#pragma once

#include "types.h"

class EnemyInf;

// An enemy referred to by id; 0 means none.
struct EnemyRef
{
    i32 id;

    EnemyInf *get();
};
static_assert(sizeof(EnemyRef) == sizeof(i32), "enemy reference extent");
