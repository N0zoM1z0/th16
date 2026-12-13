#pragma once

#include <stdlib.h>
#include <time.h>

#include "decomp.h"
#include "types.h"

// scoreth16.dat's magic ("TH61") and version, and its sections' tags
// ('CR' per character, 'ST' for the status) and version.
constexpr u32 SCOREFILE_MAGIC = 0x31364854;
constexpr u16 SCOREFILE_VERSION = 2;
constexpr u16 SCOREFILE_SECTION_CHARA = 0x5243;
constexpr u16 SCOREFILE_SECTION_STATUS = 0x5453;
constexpr u16 SCOREFILE_SECTION_VERSION = 1;

// Capture history of one spell card. Index 0 is the main game, 1 spell
// practice.
struct ScorefileSpell
{
    char name[0x80];
    i32 captures[2];
    i32 attempts[2];
    i32 id;
    i32 difficulty;
    // Spell practice high score, divided by 10.
    i32 practice_score;
};

// One entry of a high score table. Packed so that the date does not make
// the sections 8-aligned.
#pragma pack(push, 4)
struct ScorefileScore
{
    // Divided by 10; the last digit is continues.
    u32 score;
    i8 stage;
    i8 continues;
    char name[9];
    u8 unk_f;
    __time64_t date;
    // Percent of frames lost.
    f32 slowdown;
    i32 subseason;
};
#pragma pack(pop)

// Stage practice record of one stage.
struct ScorefilePractice
{
    // Divided by 10, like the in-game score.
    u32 score;
    u8 cleared;
    // Nonzero once the stage can be practiced.
    u8 unlocked;
    u16 unk_6;
};

// Each section of scoreth16.dat starts with this header.
struct ScorefileSection
{
    // SCOREFILE_SECTION_CHARA or _STATUS, and SCOREFILE_SECTION_VERSION.
    u16 magic;
    u16 version;
    u32 checksum;
    u32 size;

    // Sum of the bytes after the checksum.
    u32 compute_checksum(i32 size);
};

// The header of scoreth16.dat, in front of the compressed sections.
struct ScorefileHeader
{
    // SCOREFILE_MAGIC and SCOREFILE_VERSION.
    u32 magic;
    u32 file_size;
    u16 version;
    u16 unk_a;
    // 0x100 in every file the game writes.
    u32 unk_c;
    u32 compressed_size;
    // Of the sections after decompression.
    u32 size;
};

#pragma pack(push, 4)
// One character section ('CR'); the fifth section aggregates all characters.
struct ScorefileChara
{
    ScorefileSection header;
    i32 character;
    // Per difficulty, best first.
    ScorefileScore scores[6][10];
    u8 unk_790[0x8d0 - 0x790];
    ScorefileSpell spells[0x77];
    i32 play_count;
    unsigned __int64 play_time;
    i32 play_counts[6];
    u8 unk_5178[4];
    i32 clears[5];
    u8 unk_5190[8];
    ScorefilePractice practices[5][8];
    u8 unk_52d8[0x5318 - 0x52d8];

    // 0x4493c0. The defaults of a new score file.
    void init();
    // 0x43e250. Puts the current game's score into the table of its
    // difficulty; returns the rank or -1.
    i32 insert_score();
};
static_assert(sizeof(ScorefileChara) == 0x5318, "ScorefileChara size");

// The status section ('ST'), at 0x19f80 in Scorefile.
struct ScorefileStatus
{
    ScorefileSection header;
    char name[10];
    // Per-ending flags and the seven following bytes initialized by unlock_all.
    union
    {
        u8 ending_flags[16];
        struct
        {
            u8 endings_seen[9];
            u8 unk_1f[7];
        };
    };
    u8 bgm_unlocked[0x22];
    unsigned __int64 play_time;
    u16 random[0x1ee];

    // 0x449720. The defaults of a new score file.
    void init();
};
static_assert(sizeof(ScorefileStatus) == 0x42c, "ScorefileStatus size");
#pragma pack(pop)
static_assert(offsetof(ScorefileChara, scores) == 0x10, "character score table offset");
static_assert(offsetof(ScorefileChara, spells) == 0x8d0, "character spell table offset");
static_assert(offsetof(ScorefileChara, play_count) == 0x5154, "character games played offset");
static_assert(offsetof(ScorefileChara, play_time) == 0x5158, "character time offset");
static_assert(offsetof(ScorefileChara, play_counts) == 0x5160, "character difficulty counts offset");
static_assert(offsetof(ScorefileChara, clears) == 0x517c, "character clears offset");
static_assert(offsetof(ScorefileChara, practices) == 0x5198, "character practice offset");
static_assert(offsetof(ScorefileStatus, name) == 0xc, "status player name offset");
static_assert(offsetof(ScorefileStatus, endings_seen) == 0x16, "status endings offset");
static_assert(offsetof(ScorefileStatus, bgm_unlocked) == 0x26, "status music offset");
static_assert(offsetof(ScorefileStatus, play_time) == 0x48, "status play time offset");
static_assert(offsetof(ScorefileStatus, random) == 0x50, "status filler offset");

// The live score file owns its encrypted file buffer and the decompressed
// sections, followed by five character sections and one status section.
#pragma pack(push, 4)
struct Scorefile
{
    ScorefileHeader *file;
    u8 *sections;
    ScorefileChara characters[5];
    union
    {
        ScorefileStatus status;
        // The menu's view of the name at the start of the status section.
        struct
        {
            ScorefileSection status_header;
            char last_replay_name[10];
        };
    };

    // 0x44a800. Whether the character cleared any of the main
    // difficulties. Not forced alive: the character select keeps edx
    // across it, which needs LTCG to see every caller.
    HARNESS_CALLED i32 has_cleared(i32 character);
    // has_cleared as LTCG inlined it into some callers.
    __forceinline i32 has_cleared_inline(i32 character)
    {
        if (characters[character].clears[0] != 0 || characters[character].clears[1] != 0 ||
            characters[character].clears[2] != 0 || characters[character].clears[3] != 0)
        {
            return 1;
        }
        return 0;
    }
    // Members that reach the score data through g_Scorefile; LTCG dropped
    // this. 0x44a850: whether any character cleared the main game.
    HARNESS_CALLED i32 any_cleared();
    // 0x44a8e0. Whether every character cleared the difficulty.
    HARNESS_CALLED i32 all_cleared(i32 difficulty);
    // 0x44a930. The title screen's unlock cheat.
    HARNESS_CALLED void unlock_all();

    // 0x4497e0 (ExpHP: sub_4497e0__reads_scorefile). Loads scoreth16.dat.
    Scorefile();
    // 0x449880. Checks the file read by the constructor and copies its
    // valid sections over the defaults, or starts a new file header.
    i32 load_sections();
    // Inlined into LoadingThread's destructor.
    ~Scorefile()
    {
        if (file != NULL)
        {
            free(file);
            file = NULL;
        }
        if (sections != NULL)
        {
            free(sections);
            sections = NULL;
        }
    }
};
#pragma pack(pop)

i32 scorefile_save();
static_assert(sizeof(Scorefile) == 0x1a3ac, "Scorefile size");
static_assert(offsetof(Scorefile, file) == 0, "score file buffer offset");
static_assert(offsetof(Scorefile, sections) == 4, "score section buffer offset");
static_assert(offsetof(Scorefile, characters) == 8, "score character sections offset");
static_assert(offsetof(Scorefile, status) == 0x19f80, "score status section offset");
static_assert(offsetof(Scorefile, last_replay_name) == 0x19f8c, "score name view offset");
static_assert(sizeof(ScorefileScore) == 0x20, "ScorefileScore size");
static_assert(offsetof(ScorefileSpell, practice_score) == 0x98, "ScorefileSpell::practice_score");
static_assert(sizeof(ScorefileSpell) == 0x9c, "ScorefileSpell size");
static_assert(sizeof(ScorefilePractice) == 8, "ScorefilePractice size");

extern Scorefile *g_Scorefile;
