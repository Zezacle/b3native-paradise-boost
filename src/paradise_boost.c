/* Paradise Boost 0.23: a boost type per car.
 *
 *   Stunt (Compact Type 1, COMP/CAR1):
 *     - the boost bar is always 2 segments (one extension: CB3Burn +0x30 = 1), whatever crashes and takedowns do
 *     - Drift boost x6, Air boost x3; Trading Paint, Rubbing and Slams earn no boost; a takedown fills half the bar;
 *       Oncoming, Prop Hits, Near Misses, Crash Escapes and boost starts as the game pays them; the game's catch-up
 *       bonus kept
 *     - a crash halves the boost in the bar (the game's own crash penalty replaced)
 *     - a green bar, flames included (the tyre tread keeps its own colour)
 *   Speed (Compact Type 3, COMP/CAR3):
 *     - the boost bar is always 1 segment (no extensions: +0x30 = 0)
 *     - boost earned as the game pays it, but a boost can only start with a full bar; one let go of early leaves the
 *       bar locked until it is full again. Not an interruption: the takedown camera (a boost stopped while it runs,
 *       or in the CAM_GRACE_SECONDS after it, is paused: boosting again in that time carries on with the same boost
 *       and its count). With the game's TAKEDOWN CAMERA option off there is no camera, and no pause.
 *     - earning at x1.00: the game's earning multiplier for a 1-segment bar (x0.67 in Score.cfg, shared by every car
 *       on its starting bar) is made up for in each payment, so a Speed car earns amount x (1 + catch-up bonus)
 *     - slams never steal a Speed car's boost; its own slams earn (and count towards a Burnout) half
 *     - its boost drains at 1 / 1.5 of the game's rate (CB3Burn +0x40, and +0x44 the least boost a start needs), so
 *       the 1-segment bar boosts about as long as 1.5 normal segments
 *     - while boosting nothing is earned: the mod counts what would have been, solo rewards (Air, Drift, Oncoming,
 *       Near Miss, Crash Escape) at x1.5 and its own slams at half; from 10 % of the bar left down to empty, as soon
 *       as 62.5 % of the bar's size (150 of 240) is counted the bar refills to full and the boost goes on: a Burnout (and a new
 *       count starts, for the next one). A boost that ends empty with enough counted refills the bar too.
 *     - a crash takes 30 % of the boost in the bar (the game's own crash penalty replaced)
 *     - near misses pay x1.5 while charging
 *     - signs (setting "Toasts"): BURNOUT! then BURNOUT X2, X3 ... for each further Burnout in the same boost, and
 *       BOOST READY when the bar fills
 *   Stunt signs: MAX DRIFT when a drift fills the bar.
 *   Aggression (Compact Type 2, COMP/CAR2):
 *     - Air, Drift, Near Miss and Oncoming boost x0.5; Slams, Trading Paint, Rubbing and Grinding x1.5; the rest, the
 *       bar's segments and crashes as the game has them
 *     - a dark red bar, flames included (the tyre tread keeps its own colour)
 *     - the bar grey while charging (the fire edge and over textures not drawn: the core stays); full and while
 *       boosting the game's own colours, the edge and over fading in over 200 ms when the bar fills
 *   Debug Mode writes these changes to the game's log; HUD Log shows the same lines on screen as they happen (all
 *   but the drift lines, which go to the log only).
 *   Points, messages and chains are never touched: only the boost in the bar.
 *
 * Which car drives which type (setting "Boost Types"): Off (the mod does nothing); Default reads
 * boost-types-default.ini (the mod's own, replaced by updates); Custom reads boost-types-custom.ini (the
 * player's own copy of the default file, renamed; never shipped; with none, Custom uses the default list); All Stunt,
 * All Speed or All Aggression give every car that type. Both files are read once at start: lines
 * "<car>=[<type>]" under [cars] (the brackets optional): the car by its SELECT CAR name with _ for spaces ("Compact_Type_1", any case; spaces
 * work too) or its file ("COMP/CAR1", "PVEH/COMP/CAR1.BGV", "COMPCAR1"); the type Stunt, Aggression or Speed, or
 * 1 (Stunt), 2 (Aggression), 3 (Speed); Normal or 0: the mod leaves that car alone (the game's own boost). With no default file (or one naming no car) Default falls back
 * on the prototype's Compact Types 1-3; Custom uses exactly what boost-types.ini names.
 * Time Attack and World Tour Burning Lap events (the stage logic CB3OfflineBurningLapLogic: its vtable, the logic's
 * first word, 0x004DEBC0) keep the game's own boost for every car.
 * SELECT CAR shows the type of the car on show, in its colour (Stunt green, Speed yellow, Aggression red), above the
 * car's name: the car select page (CB3CarSelectPage 0x01E94EF0) is the menu's current page (word 0x01E90430), the car
 * viewer's slot on show 0x01E8EBDE (0 / 1; its state 0x01E8EBD4 = 1 while it changes cars) and that slot's GtID at
 * 0x00522660 +0x131650 + slot x 0x2460 (tools/native/car_stats.h). Drawn with the mod kit's overlay text.
 * Debug Mode (default Off): Log Only writes each event to the game's log as "<what happened>: <what the mod did>";
 * Log + HUD shows the same lines on screen too.
 *   - The names: the game's string table (CB3Strings at 0x0051BA44: +0 its CGtArray, +8 the count, +0xC the
 *     pointers to UTF-16 strings) has the 67 player cars' names in a block starting "Compact Type 1"; the files map to
 *     it as src/b3launcher/showroom.cpp name_index has it: COMP, MSCL, CUPE, SPRT, SUPR CAR1-10 = 0..49, HSPC CAR20-23
 *     = 50..53, HEVY CAR36 = 54, HSPC CAR24-25 = 55..56, HEVY CAR1-10 = 57..66. A car's GtID is its class and file:
 *     "COMPCAR1". Names are matched at the first race (the strings are loaded by then).
 *
 * The game's code (gen/native/units, docs/modding/tuning-options.md "BOOST & SCORE"):
 *   - Each race car's boost bar is a CB3Burn at car +0x118C (its CB3Score +0xCC): +0x30 the extensions (0..3), +0x34
 *     the bar's size, +0x38 the boost in it, +0x3C the boost earned in all, +0x48 the earning multiplier for the
 *     bar's size, +0x4C (car +0x11D8) the catch-up bonus (CB3RaceCar::CalcRaceDistFromRaceCars 0x001515E0: metres
 *     behind the rival furthest ahead / 200, at most 8), +0x52 boosting, +0x53 asked to stop. Player 1's car:
 *     0x00522660 +0x12AD50.
 *   - CB3Burn::AddBurn 0x0014E2D0(burn, f12 amount) adds amount x (earning + bonus) x the mode's factor (x1 seen),
 *     capped at the size. Every reward goes through it, from: CalculateScoreForAir 0x00157FA0, CalculateScoreForDrift
 *     0x00157B00, OnTradePaint 0x00155910, DetectNonSlamTakedowns 0x00159DF0 (its only AddBurn is rubbing),
 *     CB3Score::OnSlam 0x00155580 (the attacker's AddBurn) and CB3OfflineSingleRaceLogic::OnTakedown 0x003899E0.
 *     The mod wraps each to know which reward is paying.
 *   - CB3Burn::StartBurn 0x0014DEF0(burn, physics) -> bool starts a boost (enough boost, the cool-down over); the
 *     player's controls call it while the button is held. CB3Burn::Update 0x0014E3A0(burn, car), every frame, drains
 *     a boost and ends it: at an empty bar or, once asked to stop (+0x53), after the shortest boost time. The
 *     player's controls (CB3PlayerCarPhysics::GetDrivingControls 0x001BD020) call StopBurn whenever the boost button
 *     reads as up, which it does in the takedown camera too; a slam's RemoveBurn stops a boost it empties. The mod
 *     refuses StartBurn for a Speed bar that is not full (unless a paused boost carries on), and watches Update for
 *     the end: an empty bar ran out; a bar with boost left was let go, or paused by the takedown camera.
 *   - CB3Burn::RemoveBurn 0x0014E250(burn, f12 amount) takes boost away (x the earning multiplier): a slam's victim
 *     (inside OnSlam) and some crashes. The mod skips it for a Speed bar inside OnSlam.
 *   - The flames: inside _Render, Gt2dRenderer::SetTexture 0x00219C90 picks each part's texture, then
 *     RenderSpritesTex 0x00219830 / RenderTriStripFlatTex 0x00218D00 / RenderTriStripGouraudTex 0x002187B0 draw it.
 *     The fire core uses mapBoostFireCoreTextures 0x00667100 (30), the edge mapBoostFireEdgeTextures 0x00667180
 *     (41), the over mapBoostFireOverTextures 0x00667230 (20); the heat haze (the bar's glowing fill) uses
 *     mpBoostBitsTexture. For a grey bar the mod skips the draws that follow a fire texture.
 *   - Player 1's takedowns: OnTakedown 0x003899E0(logic, victim, attacker) with the attacker player 1's car.
 *   - The takedown camera: CB3OfflineStageLogic::OnTakedown 0x003951A0 starts it only with the TAKEDOWN CAMERA option
 *     on (byte 0x004F507B, DRIVER DETAILS > SETTINGS > GAMEPLAY's first row, nonzero = on), through func_00395060(cam):
 *     slow motion, HUD mode 3, cam +0xE set while it runs. The mod notes the cam when it starts (option on) and reads
 *     +0xE to know when it has ended.
 *   - The draws' colours: a CGtV4d argument by value is a copy in guest memory whose address is the argument (the
 *     EE ABI for structs over 8 bytes): RenderSpritesTex / RenderTriStripFlatTex(a0 = &colour); the gouraud strip
 *     RenderTriStripGouraudTex(a0 &pos, a1 count, a2 xy, a3 uv, t0 colours[count]). The fade scales their alpha.
 *   - The bar's segments: Prepare 0x0014E500 (many calls while a race loads), AddSegment 0x0014E1C0, RemoveSegment
 *     0x0014E060, SetNumExtraBoostBarSegments 0x0014DFF0. A typed bar is set to its segments after each Prepare;
 *     AddSegment / RemoveSegment are skipped and SetNumExtraBoostBarSegments made to set its segments.
 *   - A crash: CB3OfflineSingleRaceLogic::OnCrashStart 0x00389AB0(logic, physics; physics +0x13F4 = the car).
 *   - Drifts: CalculateScoreForDrift (score +0x390 the drift's metres; Minimum Drift Speed 0x004E1480, Minimum Drift
 *     Distance 0x004E1484, Boost value per Drift metre 0x004E1488). Debug Mode logs each of player 1's drifts.
 *   - Crash mode (func_00131E40 on gGame 0x004EE040 nonzero) earns no boost: the mod leaves it alone.
 *   - The player's car: CB3MenuChoices (0x01E900B0) +0x80, a GtID (GtIDCompress 0x0021AEF0): "COMPCAR1", "COMPCAR3".
 *   - The bar's colours: C2dObjectBoostBar::_Render 0x001A6290(space, data) multiplies its fill and edge strips by six
 *     RGBA colours (CGtV4d at 0x004B7800 .. 0x004B7850, read at every draw) and everything it draws by the object's
 *     colour (space +0x10); the tread and the multiplier digits are drawn inside it by func_001A8180(space, ...),
 *     the flames' orange is in their textures. The mod writes the six colours for the bar's look, multiplies the
 *     object's colour by the look's tint for the draw, and puts the plain colour back for func_001A8180. The six
 *     colours are shared by every bar on screen.
 *
 *   - The signs (toasts): CB3ScoreBonus::OnEvent 0x00368EF0(bonus = score +0x124, event, value, mask, flag) makes an
 *     event pending (bonus +0x130 = score +0x254; a higher event number wins; +0x10 set); CB3HUDPrimaryMessage::
 *     UpdateMessage 0x003D8280(message; +0x24 its score) shows it: the event's entry in _kaEventMap 0x004CA950 gives
 *     its kind (look, animation, sound) and its string, fetched with CB3Strings::GetString 0x00271A00(table, id);
 *     then it clears the pending event. OnEvent also stamps the race time (bonus +0x138 = score +0x25C). The mod's
 *     signs are event 0x77 (PERFECT LAP's sign, string 0x804) raised with no value, their text from the mod's own
 *     guest memory while UpdateMessage draws them: the method the port uses for its TRAFFIC CHECK signs
 *     (tools/native/traffic_check.h). A sign is the mod's only while the pending 0x77 carries the stamp the mod's
 *     raise left, so a real Perfect Lap, a TRAFFIC CHECK sign or another mod's sign raised after it keeps its own
 *     text. The mod never raises over another waiting sign. The signs queue (one on screen at a time): the next is
 *     raised once the last was drawn and the slot is empty; one pushed aside
 *     before it was drawn (a higher sign) is raised again; one waiting over TOAST_STALE_SECONDS is dropped. The text
 *     goes into one of TOAST_BUFFERS rotating buffers, so a new text never changes a sign still on screen.
 *   - Debug Mode, once a run: the whole _kaEventMap (206 entries: event, kind, string id and its text) to the log.
 *
 * Determinism: guest memory and the game's own functions from hooks on the game's thread; replays play back exactly. */
#include "b3mod_api.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define ADD_BURN          0x0014E2D0u
#define START_BURN        0x0014DEF0u
#define BURN_UPDATE       0x0014E3A0u
#define BURN_PREPARE      0x0014E500u
#define BURN_ADD_SEGMENT  0x0014E1C0u
#define BURN_REMOVE_SEG   0x0014E060u
#define BURN_SET_SEGMENTS 0x0014DFF0u
#define CRASH_START       0x00389AB0u
#define BAR_RENDER        0x001A6290u
#define BAR_BACKGROUND    0x001A8180u
#define REMOVE_BURN       0x0014E250u
#define SET_TEXTURE       0x00219C90u
#define DRAW_SPRITES      0x00219830u
#define DRAW_STRIP_FLAT   0x00218D00u
#define DRAW_STRIP_GOURAUD 0x002187B0u
#define FIRE_TEXTURES     0x00667180u  /* mapBoostFireEdgeTextures (41) .. mapBoostFireOverTextures 0x00667230 (20);
                                          the core's 0x00667100 kept */
#define FIRE_TEXTURE_SPAN 0x100u
#define IS_CRASH_MODE     0x00131E40u
#define DRIFT_FN          0x00157B00u
#define G_GAME            0x004EE040u

#define G_MENU_CHOICES    0x01E900B0u
#define CHOICE_PLAYER_CAR 0x80u        /* u64 GtID */
#define PLAYER_CAR        (0x00522660u + 0x12AD50u)
#define PLAYER_BURN       (PLAYER_CAR + 0x118Cu)
#define PLAYER_SCORE      (PLAYER_CAR + 0x10C0u)
#define PHYS_CAR          0x13F4u
#define BURN_SIZE         0x34u
#define BURN_BOOST        0x38u
#define BURN_EARNED       0x3Cu
#define BURN_EARN_MULT    0x48u        /* + 0x4C: the catch-up bonus */
#define BURN_BOOSTING     0x52u
#define BURN_STOPPING     0x53u
#define SCORE_DRIFT_M     0x390u
#define G_DRIFT_MIN_MPH   0x004E1480u
#define G_DRIFT_MIN_M     0x004E1484u
#define G_DRIFT_PER_M     0x004E1488u

/* ---- the boost types ---- */

enum { TYPE_NONE, TYPE_STUNT, TYPE_SPEED, TYPE_AGGRESSION };
static const char* const kTypeName[] = {"no", "Stunt", "Speed", "Aggression"};
static const int kTypeSegments[] = {-1, 1, 0, -1};   /* the bar locked at this many extensions; -1 the game's */

/* the prototype's cars: used with no boost-types.ini (or one naming no car) */
static const struct { const char* gtid; int type; } kDefaultCars[] = {
    {"COMPCAR1", TYPE_STUNT},
    {"COMPCAR2", TYPE_AGGRESSION},
    {"COMPCAR3", TYPE_SPEED},
};
enum { ASSIGN_OFF, ASSIGN_DEFAULT, ASSIGN_CUSTOM, ASSIGN_STUNT, ASSIGN_SPEED, ASSIGN_AGGRESSION };   /* "Boost Types" */
#define DEFAULT_FILE     "boost-types-default.ini"
#define CONFIG_FILE      "boost-types-custom.ini"
#define CONFIG_MAX_BYTES 32768
#define MAX_ASSIGN       160
#define CAR_NAMES        67
#define CAR_NAME_CHARS   40
#define TIME_ATTACK_LOGIC_VT 0x004DEBC0u
#define G_GAME_STATE         0x0051BA88u  /* +0x1B4: the current stage logic */
#define OFF_STAGE_LOGIC      0x1B4u
#define G_MENU_PAGE          0x01E90430u
#define CAR_SELECT_PAGE      0x01E94EF0u
#define VIEWER_SLOT          0x01E8EBDEu
#define VIEWER_STATE         0x01E8EBD4u
#define VIEWER_CAR_IDS       (0x00522660u + 0x131650u)
#define VIEWER_CAR_STRIDE    0x2460u

enum { SRC_NONE, SRC_AIR, SRC_DRIFT, SRC_TRADE, SRC_RUB, SRC_SLAM, SRC_TAKEDOWN, SRC_ONCOMING, SRC_NEAR_MISS,
       SRC_PROP, SRC_ESCAPE, SRC_BOOST_START, SRC_TAILGATE, SRC_GRIND, SRC_LAP, SRC_COUNT };
static const struct { uint32_t fn; const char* name; } kSources[SRC_COUNT] = {
    {0, "other"},
    {0x00157FA0u, "Air"},
    {DRIFT_FN, "Drift"},
    {0x00155910u, "Trading Paint"},
    {0x00159DF0u, "Rubbing"},
    {0x00155580u, "Slam"},
    {0x003899E0u, "Takedown"},
    {0x00157D50u, "Oncoming"},
    {0x001598F0u, "Near Miss"},
    {0x00156EF0u, "Prop Hit"},
    {0x00159390u, "Crash Escape"},
    {0x00156E20u, "Boost Start"},
    {0x00158EB0u, "Tailgating"},
    {0x001576B0u, "Grinding"},
    {0x0015A1F0u, "Lap Bonus"},       /* Perfect Lap and Burnout Lap */
};
#define TAKEDOWN_FN 0x003899E0u

/* Stunt: x the reward, or (SRC_TAKEDOWN) a share of the bar's size */
static const float kStuntScale[SRC_COUNT] = {1.0f, 3.0f, 6.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
                                             1.0f, 1.0f, 1.0f};
/* Aggression: x the reward */
static const float kAggressionScale[SRC_COUNT] = {1.0f, 0.5f, 0.5f, 1.5f, 1.5f, 1.5f, 1.0f, 0.5f, 0.5f, 1.0f, 1.0f, 1.0f,
                                                  1.0f, 1.5f, 1.0f};
/* the reward multipliers of a type that scales rewards (Stunt, Aggression), or 0 */
static const float* pay_scale(int type) {
    return type == TYPE_STUNT ? kStuntScale : type == TYPE_AGGRESSION ? kAggressionScale : 0;
}
/* Speed: x what counts towards a Burnout while boosting (solo rewards up, its own slams halved) */
static const float kSpeedCount[SRC_COUNT] = {1.0f, 1.5f, 1.5f, 1.0f, 1.0f, 0.5f, 1.0f, 1.5f, 1.5f, 1.0f, 1.5f, 1.0f,
                                             1.0f, 1.0f, 1.0f};
#define STUNT_TAKEDOWN_SHARE 0.5f
#define STUNT_CRASH_KEEP     0.5f
/* Speed */
#define SPEED_BURNOUT_SHARE  0.625f    /* counted while boosting, as a share of the bar: a Burnout (150 of 240) */
#define FULL_EPSILON         0.5f      /* boost units: "full" */
#define EMPTY_EPSILON        0.01f     /* boost units: "empty" */
#define CAM_GRACE_SECONDS    1.5f      /* after the takedown camera ends: a paused boost may still carry on */
#define CAM_START_FN         0x00395060u
#define ON_EVENT             0x00368EF0u
#define UPDATE_MESSAGE       0x003D8280u
#define GET_STRING           0x00271A00u
#define SCORE_BONUS          0x124u
#define SCORE_PENDING_EVENT  0x254u     /* bonus +0x130 */
#define MESSAGE_SCORE        0x24u
#define SIGN_EVENT           0x77u      /* PERFECT LAP's sign */
#define SCORE_SIGN_STAMP     0x25Cu     /* bonus +0x138: the race time OnEvent stamped */
#define TOAST_STALE_SECONDS  3
#define TOAST_QUEUE          6
#define TOAST_BUFFERS        4
#define TOAST_CHARS          23         /* + its 0 */
#define EVENT_MAP            0x004CA950u
#define EVENT_MAP_COUNT      206
#define G_STRINGS            0x0051BA44u
#define SPEED_NEAR_MISS_PAY  1.5f
#define G_TAKEDOWN_CAMERA    0x004F507Bu
#define CAM_ACTIVE           0x0Eu
#define FIRE_FADE_VBLANKS    12u       /* 200 ms */
#define SPEED_BURNOUT_AT     0.10f     /* the Burnout check: boost down to this share of the bar */
#define SPEED_SLAM_SHARE     0.5f      /* a Speed car's own slams: half the reward */
#define SPEED_DRAIN_SLOWER   1.5f      /* a Speed boost drains this many times slower */
#define SPEED_CRASH_KEEP     0.7f      /* a crash: 30 % of the boost in the bar lost */
#define BURN_RATE            0x40u     /* float: boost drained per second while boosting */
#define BURN_MIN_START       0x44u     /* float: the least boost a start needs (rate x Minimum Boost Time) */

/* ---- the bar's looks ---- */

enum { LOOK_GAME, LOOK_GREEN, LOOK_GREY, LOOK_YELLOW, LOOK_RED };
#define BAR_COLOURS      0x004B7800u
#define BAR_COLOUR_COUNT 6
#define SPACE_COLOUR     0x10u         /* CGt2dObjectSpace +0x10: the object's colour */
static const float kLookTint[][3] = {
    {1.0f, 1.0f, 1.0f},                /* game */
    {0.45f, 1.0f, 0.45f},              /* green */
    {0.55f, 0.55f, 0.55f},             /* grey: dims the flames (their orange is in the textures) */
    {1.0f, 1.0f, 0.6f},                /* yellow (unused) */
    {0.75f, 0.22f, 0.2f},              /* dark red */
};

/* ---- state ---- */

static const B3ModApi* api;
static B3ModSelf* self;
static int race_type;                  /* player 1's type this race */
static char race_car_name[CAR_NAME_CHARS + 1];
/* the assignments: by GtID; a line naming a car by its name waits (key_name) until the names are read */
typedef struct { uint64_t id; int type; char key_name[CAR_NAME_CHARS + 1]; int line; } Assign;
typedef struct { const char* file; Assign list[MAX_ASSIGN]; int count, found; } AssignTable;
static AssignTable default_table, custom_table;   /* their files set in b3mod_main */
static int names_resolved;
static char car_names[CAR_NAMES][CAR_NAME_CHARS + 1];
static int have_car_names;
static int source = SRC_NONE;          /* the reward being paid right now */
static uint64_t last_prepare_vblank;
#define NEW_RACE_GAP_VBLANKS 120

static float game_colours[BAR_COLOUR_COUNT][4];
static int have_game_colours, look_now = LOOK_GAME;
static int tint_on;                    /* inside a tinted bar draw */
static float plain_colour[4];          /* the object's colour as the game gave it, for the tread */
static int hide_fire;                  /* inside a grey bar's draw: fire textures are not drawn */
static int skip_draw;                  /* the texture just set is a fire texture */
static uint32_t fire_textures[FIRE_TEXTURE_SPAN / 4];


static int speed_boosting;             /* a Speed boost under way (the mod's view) */
static int speed_paused;               /* stopped by the takedown camera: may carry on */
static float speed_counted;            /* boost earned while boosting, not paid */
static float speed_by_source[SRC_COUNT];
static int speed_said_locked, speed_said_ready, speed_said_slam, speed_checked;
static uint32_t cam_ptr;               /* player 1's takedown camera, once started this race */
static uint64_t cam_end_vblank;        /* when it was last seen ending (0: running or never) */
static float fire_fade = 1.0f;         /* inside a Speed bar's draw: the fire edge / over alpha (0 not drawn) */
static uint64_t ready_vblank;          /* when the Speed bar left grey */
static int last_look_drawn = LOOK_GAME;
static uint32_t toast_buffers;         /* TOAST_BUFFERS UTF-16 texts, the mod's guest memory */
static int toast_next_buffer;
static struct { char text[TOAST_CHARS + 1]; uint64_t vblank; } toast_queue[TOAST_QUEUE];
static int toast_queued;
static int toast_current;              /* a sign of ours raised and not yet seen gone */
static uint32_t toast_current_text, toast_current_stamp;
static char toast_current_words[TOAST_CHARS + 1];
static uint64_t toast_current_vblank;
static int toast_current_drawn, toast_drawing;
static int speed_chain;                /* Burnouts in the current boost */
static int stunt_said_max_drift;       /* this drift's MAX DRIFT shown */

static void toast_show(const char* words);

/* ---- helpers ---- */

static uint64_t gtid(const char* s) {  /* GtIDCompress 0x0021AEF0 */
    uint64_t v = 0;
    int i = 0;
    for (; i < 12 && s[i]; ++i) {
        char c = s[i];
        v *= 40;
        if (c == '_') v += 39;
        else if (c >= 'a') v += (uint64_t)(c - 0x54);
        else if (c >= 'A') v += (uint64_t)(c - 0x34);
        else if (c >= '0') v += (uint64_t)(c - 0x2D);
        else if (c == '/') v += 2;
        else if (c == '-') v += 1;
    }
    for (; i < 12; ++i) v *= 40;
    return v;
}

static void gtid_text(uint64_t v, char out[13]) {   /* GtIDUnCompress, for the log */
    int i;
    for (i = 11; i >= 0; --i) {
        unsigned d = (unsigned)(v % 40);
        v /= 40;
        out[i] = d == 0 ? ' ' : d == 1 ? '-' : d == 2 ? '/' : d <= 12 ? (char)('0' + d - 3)
               : d <= 38 ? (char)('A' + d - 13) : '_';
    }
    out[12] = 0;
    for (i = 11; i >= 0 && out[i] == ' '; --i) out[i] = 0;
}

static void set_hue(const float in[4], float out[4], float hue) {
    float r = in[0], g = in[1], b = in[2];
    float mx = r > g ? (r > b ? r : b) : (g > b ? g : b);
    float mn = r < g ? (r < b ? r : b) : (g < b ? g : b);
    float d = mx - mn, h = hue / 60.0f, f;
    int i = (int)h;
    out[3] = in[3];
    if (d <= 0.0f || mx <= 0.0f) { out[0] = r; out[1] = g; out[2] = b; return; }
    f = h - (float)i;
    switch (i % 6) {
    case 0: out[0] = mx; out[1] = mn + d * f; out[2] = mn; break;
    case 1: out[0] = mx - d * f; out[1] = mx; out[2] = mn; break;
    case 2: out[0] = mn; out[1] = mx; out[2] = mn + d * f; break;
    case 3: out[0] = mn; out[1] = mx - d * f; out[2] = mx; break;
    case 4: out[0] = mn + d * f; out[1] = mn; out[2] = mx; break;
    default: out[0] = mx; out[1] = mn; out[2] = mx - d * f; break;
    }
}

/* ---- the HUD log: the latest lines on screen, fading out ---- */
#define HUD_LINES        7
#define HUD_LINE_CHARS   72
#define HUD_SHOW_VBLANKS (8u * 60u)
#define HUD_FADE_VBLANKS (2u * 60u)
static char hud_text[HUD_LINES][HUD_LINE_CHARS + 1];
static uint64_t hud_when[HUD_LINES];
static int hud_next;

/* the stroke font has A-Z, 0-9, space and + - / . : ; */
static void hud_push(const char* text) {
    char* out = hud_text[hud_next];
    int n = 0, space = 0;
    for (; *text && n < HUD_LINE_CHARS; ++text) {
        char c = *text;
        const char* sub = 0;
        if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '+' || c == '-' || c == '/' || c == '.' ||
            c == ':' || c == ';') {
        } else if (c >= 'a' && c <= 'z') c = (char)(c - 32);
        else if (c == ',') c = ';';
        else if (c == '%') sub = " PCT";
        else if (c == '!') continue;
        else c = ' ';
        if (sub) { for (; *sub && n < HUD_LINE_CHARS; ++sub) out[n++] = *sub; space = 0; continue; }
        if (c == ' ') { if (space || n == 0) continue; space = 1; } else space = 0;
        out[n++] = c;
    }
    out[n] = 0;
    hud_when[hud_next] = api->vblank();
    hud_next = (hud_next + 1) % HUD_LINES;
}

/* the "Debug Mode" setting: 0 Off, 1 Log Only, 2 Log + HUD */
static int log_on(void) { return api->get_setting(self, "debug_mode") >= 1; }
static int hud_on(void) { return api->get_setting(self, "debug_mode") == 2; }

static int wants_lines(void) { return log_on(); }

static void say(const char* text) {
    if (log_on()) api->log(self, B3MOD_LOG_INFO, text);
    if (hud_on()) hud_push(text);
}

/* the log only (Debug Mode), never the HUD: the drift lines */
static void say_log(const char* text) {
    if (log_on()) api->log(self, B3MOD_LOG_INFO, text);
}

/* on_frame: the lines from the last 8 s, oldest at the top, at the left of the screen */
static void hud_draw(void* user) {
    uint64_t now = api->vblank();
    int k, shown = 0;
    const float x = 4.0f, size = 6.0f, step = 9.0f;
    float y;
    (void)user;
    if (!hud_on()) return;
    for (k = 0; k < HUD_LINES; ++k)
        if (hud_when[k] && now - hud_when[k] < HUD_SHOW_VBLANKS) shown++;
    if (!shown) return;
    y = 60.0f;
    api->quad(self, x - 4.0f, y - 4.0f, 452.0f, step * (float)shown + 6.0f, B3MOD_RGBA(0, 0, 0, 110), 0);
    for (k = 0; k < HUD_LINES; ++k) {
        int i = (hud_next + k) % HUD_LINES;          /* oldest first */
        uint64_t age;
        unsigned alpha = 235;
        if (!hud_when[i]) continue;
        age = now - hud_when[i];
        if (age >= HUD_SHOW_VBLANKS) continue;
        if (age > HUD_SHOW_VBLANKS - HUD_FADE_VBLANKS)
            alpha = (unsigned)(235u * (HUD_SHOW_VBLANKS - age) / HUD_FADE_VBLANKS);
        api->text(self, x, y, size, B3MOD_RGBA(255, 255, 255, alpha), hud_text[i]);
        y += step;
    }
}

static int rd(uint32_t a, void* v) { return api->read(self, a, v, 4); }
static int wr(uint32_t a, const void* v) { return api->write(self, a, v, 4); }
static int rd8(uint32_t a, uint8_t* v) { return api->read(self, a, v, 1); }

static int crash_mode(void) {
    B3ModRegs r;
    B3ModResult res;
    memset(&r, 0, sizeof r);
    memset(&res, 0, sizeof res);
    r.gpr[0] = G_GAME;
    return !api->call(self, IS_CRASH_MODE, &r, &res) || (res.v0 & 0xFF) != 0;
}

/* a Time Attack or Burning Lap event: the stage logic is CB3OfflineBurningLapLogic */
static int time_attack_event(void) {
    uint32_t state = 0, logic = 0, vt = 0;
    return rd(G_GAME_STATE, &state) && state && rd(state + OFF_STAGE_LOGIC, &logic) && logic && rd(logic, &vt) &&
           vt == TIME_ATTACK_LOGIC_VT;
}

/* the type of a bar: player 1's, with the mod on, the type found at this race's start */
static int type_of(uint32_t burn) {
    if (burn != PLAYER_BURN || api->get_setting(self, "boost_types") == ASSIGN_OFF) return TYPE_NONE;
    if (time_attack_event()) return TYPE_NONE;     /* Time Attack / Burning Lap: the game's boost */
    return race_type;
}

/* ---- the bar's looks ---- */

static void read_game_colours(void) {
    int k, nonzero = 0;
    if (have_game_colours) return;
    if (!api->read(self, BAR_COLOURS, game_colours, sizeof game_colours)) return;
    for (k = 0; k < BAR_COLOUR_COUNT; ++k)
        if (game_colours[k][0] != 0.0f || game_colours[k][1] != 0.0f || game_colours[k][2] != 0.0f) nonzero = 1;
    if (nonzero) have_game_colours = 1;
}

static void set_look(int look) {
    int k;
    read_game_colours();
    if (!have_game_colours || look == look_now) return;
    for (k = 0; k < BAR_COLOUR_COUNT; ++k) {
        const float* g = game_colours[k];
        float c[4];
        switch (look) {
        case LOOK_GREEN: set_hue(g, c, 120.0f); break;
        case LOOK_YELLOW: set_hue(g, c, 55.0f); break;
        case LOOK_RED:
            set_hue(g, c, 0.0f);
            c[0] *= 0.6f; c[1] *= 0.6f; c[2] *= 0.6f;   /* dark */
            break;
        case LOOK_GREY: {
            float l = 0.30f * g[0] + 0.59f * g[1] + 0.11f * g[2];
            c[0] = c[1] = c[2] = l;
            c[3] = g[3];
            break;
        }
        default: memcpy(c, g, sizeof c); break;
        }
        api->write(self, BAR_COLOURS + 16u * (uint32_t)k, c, 16);
    }
    look_now = look;
}

/* the look player 1's bar should have now */
static int wanted_look(void) {
    int type = type_of(PLAYER_BURN);
    uint8_t boosting = 0;
    float size = 0.0f, boost = 0.0f;
    if (api->get_setting(self, "colours") != 1) return LOOK_GAME;
    if (type == TYPE_STUNT) return LOOK_GREEN;
    if (type == TYPE_AGGRESSION) return LOOK_RED;
    if (type != TYPE_SPEED) return LOOK_GAME;
    rd8(PLAYER_BURN + BURN_BOOSTING, &boosting);
    if (boosting) return LOOK_GAME;
    rd(PLAYER_BURN + BURN_SIZE, &size);
    rd(PLAYER_BURN + BURN_BOOST, &boost);
    return boost >= size - FULL_EPSILON ? LOOK_GAME : LOOK_GREY;   /* full: the game's own */
}

/* C2dObjectBoostBar::_Render: the bar in its look; the object's colour tinted for the draw */
static void bar_render(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t colour = (uint32_t)regs->gpr[0] + SPACE_COLOUR;
    int look = wanted_look();
    float tinted[4];
    (void)user;
    set_look(look);
    if (look == LOOK_GAME && type_of(PLAYER_BURN) == TYPE_SPEED && last_look_drawn == LOOK_GREY)
        ready_vblank = api->vblank();             /* just filled: fade the layers in */
    if (look == LOOK_GAME && type_of(PLAYER_BURN) == TYPE_SPEED && ready_vblank &&
        api->vblank() - ready_vblank < FIRE_FADE_VBLANKS && api->read(self, FIRE_TEXTURES, fire_textures,
                                                                     sizeof fire_textures)) {
        /* full (or boosting straight away): the fade, in the game's colours */
        fire_fade = (float)(api->vblank() - ready_vblank) / (float)FIRE_FADE_VBLANKS;
        hide_fire = 1;
        skip_draw = 0;
        last_look_drawn = look;
        api->next(ctx, regs, result);
        hide_fire = skip_draw = 0;
        return;
    }
    if (look == LOOK_GAME || !api->read(self, colour, plain_colour, 16)) {
        last_look_drawn = look;
        api->next(ctx, regs, result);
        return;
    }
    tinted[0] = plain_colour[0] * kLookTint[look][0];
    tinted[1] = plain_colour[1] * kLookTint[look][1];
    tinted[2] = plain_colour[2] * kLookTint[look][2];
    tinted[3] = plain_colour[3];
    api->write(self, colour, tinted, 16);
    tint_on = 1;
    {
        uint64_t now = api->vblank();
        if (look == LOOK_GREY) fire_fade = 0.0f;
        else {
            if (last_look_drawn == LOOK_GREY) ready_vblank = now;   /* just filled: fade the layers in */
            fire_fade = ready_vblank && now - ready_vblank < FIRE_FADE_VBLANKS
                            ? (float)(now - ready_vblank) / (float)FIRE_FADE_VBLANKS : 1.0f;
        }
        last_look_drawn = look;
    }
    hide_fire = fire_fade < 1.0f && api->read(self, FIRE_TEXTURES, fire_textures, sizeof fire_textures);
    skip_draw = 0;
    api->next(ctx, regs, result);
    tint_on = hide_fire = skip_draw = 0;
    api->write(self, colour, plain_colour, 16);
}

/* func_001A8180, the tread and digits: drawn in the game's own colour */
static void bar_background(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t colour = (uint32_t)regs->gpr[0] + SPACE_COLOUR;
    float tinted[4];
    (void)user;
    if (!tint_on || !api->read(self, colour, tinted, 16)) { api->next(ctx, regs, result); return; }
    api->write(self, colour, plain_colour, 16);
    api->next(ctx, regs, result);
    api->write(self, colour, tinted, 16);
}

/* ---- boost rewards ---- */

static void source_wrap(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    int prev = source;
    source = (int)(intptr_t)user;
    api->next(ctx, regs, result);
    source = prev;
}

/* CB3Burn::AddBurn */
static void add_burn(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t burn = (uint32_t)regs->gpr[0];
    int type = type_of(burn);
    float amount;
    (void)user;
    memcpy(&amount, &regs->fpr[0], 4);

    if (type == TYPE_SPEED) {
        uint8_t boosting = 0;
        float m48 = 1.0f, m4c = 0.0f;
        rd(burn + BURN_EARN_MULT, &m48);
        rd(burn + BURN_EARN_MULT + 4u, &m4c);
        if (rd8(burn + BURN_BOOSTING, &boosting) && boosting) {   /* counted, not paid (at x1.00) */
            float add = amount * (1.0f + m4c) * kSpeedCount[source];
            speed_counted += add;
            speed_by_source[source] += add;
            return;
        }
        if (m48 + m4c > 0.0f && (m48 != 1.0f || source == SRC_SLAM || source == SRC_NEAR_MISS)) {
            B3ModRegs r = *regs;
            amount *= (1.0f + m4c) / (m48 + m4c) * (source == SRC_SLAM ? SPEED_SLAM_SHARE :
                                                     source == SRC_NEAR_MISS ? SPEED_NEAR_MISS_PAY : 1.0f);
            memcpy(&r.fpr[0], &amount, 4);
            api->next(ctx, &r, result);
            return;
        }
    }

    if (!pay_scale(type) || source == SRC_NONE) { api->next(ctx, regs, result); return; }

    if (type == TYPE_STUNT && source == SRC_TAKEDOWN) {   /* half the bar, whatever the game would pay */
        float size, boost, earned, add;
        if (rd(burn + BURN_SIZE, &size) && rd(burn + BURN_BOOST, &boost) && rd(burn + BURN_EARNED, &earned)) {
            char line[96];
            add = size * STUNT_TAKEDOWN_SHARE;
            earned += add;
            boost += add;
            if (boost > size) boost = size;
            wr(burn + BURN_BOOST, &boost);
            wr(burn + BURN_EARNED, &earned);
            snprintf(line, sizeof line, "Takedown: Stunt bar +%.0f (half the bar), now %.0f of %.0f", (double)add,
                     (double)boost, (double)size);
            say(line);
        }
        return;
    }
    if (pay_scale(type)[source] == 0.0f) return;   /* no boost from this reward */
    if (pay_scale(type)[source] != 1.0f) {
        B3ModRegs r = *regs;
        amount *= pay_scale(type)[source];
        memcpy(&r.fpr[0], &amount, 4);
        api->next(ctx, &r, result);
        return;
    }
    api->next(ctx, regs, result);
}

/* CB3OfflineSingleRaceLogic::OnTakedown: the takedown source, and the time of player 1's takedowns */
static void takedown_wrap(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    int prev = source;
    (void)user;
    source = SRC_TAKEDOWN;
    api->next(ctx, regs, result);
    source = prev;
}

/* "drift 54.3, takedown 341.2" */
static void counted_text(char* out, size_t n) {
    int k;
    size_t at = 0;
    out[0] = 0;
    for (k = 0; k < SRC_COUNT && at + 1 < n; ++k) {
        if (speed_by_source[k] <= 0.0f) continue;
        at += (size_t)snprintf(out + at, n - at, "%s%s %.1f", at ? ", " : "", kSources[k].name,
                               (double)speed_by_source[k]);
    }
    if (!out[0]) snprintf(out, n, "nothing");
}

/* the takedown camera running, or ended less than CAM_GRACE_SECONDS ago */
static int in_takedown_cam(void) {
    uint8_t active = 0;
    if (cam_ptr == 0) return 0;
    if (api->read(self, cam_ptr + CAM_ACTIVE, &active, 1) && active) { cam_end_vblank = 0; return 1; }
    if (cam_end_vblank == 0) cam_end_vblank = api->vblank();
    return api->vblank() - cam_end_vblank <= (uint64_t)(CAM_GRACE_SECONDS * 60.0f);
}

/* func_00395060: the takedown camera starts (the game only calls it with TAKEDOWN CAMERA on) */
static void cam_start(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t cam = (uint32_t)regs->gpr[0];
    uint32_t car_index = 0;
    uint8_t option = 0;
    (void)user;
    api->next(ctx, regs, result);
    api->read(self, G_TAKEDOWN_CAMERA, &option, 1);
    if (option == 0 || !rd(cam + 8u, &car_index) || car_index != 0) return;   /* player 1's (cam +0x8: its slot) */
    cam_ptr = cam;
    cam_end_vblank = 0;
}

/* ---- drifts ---- */

/* CB3Score::CalculateScoreForDrift: the drift source; for a Stunt car, MAX DRIFT when a drift fills the bar */
static void drift_wrap(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t score = (uint32_t)regs->gpr[0];
    int stunt = score == PLAYER_SCORE && type_of(PLAYER_BURN) == TYPE_STUNT;
    int prev = source;
    float bar0 = 0.0f;
    (void)user;
    if (stunt) rd(PLAYER_BURN + BURN_BOOST, &bar0);
    source = SRC_DRIFT;
    api->next(ctx, regs, result);
    source = prev;
    if (stunt) {
        float m_now = 0.0f, bar_now = 0.0f, size = 0.0f;
        rd(score + SCORE_DRIFT_M, &m_now);
        rd(PLAYER_BURN + BURN_BOOST, &bar_now);
        rd(PLAYER_BURN + BURN_SIZE, &size);
        if (m_now <= 0.0f) stunt_said_max_drift = 0;
        else if (!stunt_said_max_drift && bar0 < size - FULL_EPSILON && bar_now >= size - FULL_EPSILON) {
            toast_show("MAX DRIFT");
            say("Drift filled the Stunt bar: MAX DRIFT toast");
            stunt_said_max_drift = 1;
        }
    }
}

/* ---- the bar: segments, starting and ending a boost, crashes ---- */

static void set_segments(uint32_t burn, int n) {
    B3ModRegs r;
    B3ModResult res;
    memset(&r, 0, sizeof r);
    memset(&res, 0, sizeof res);
    r.gpr[0] = burn;
    r.gpr[1] = (uint64_t)n;
    api->call(self, BURN_SET_SEGMENTS, &r, &res);
}

static void burn_change_segment(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    int type = type_of((uint32_t)regs->gpr[0]);
    (void)user;
    if (kTypeSegments[type] >= 0) {
        return;                                    /* skipped: the bar keeps its size */
    }
    api->next(ctx, regs, result);
}

static void burn_set_segments(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t burn = (uint32_t)regs->gpr[0];
    int type = type_of(burn);
    (void)user;
    if (kTypeSegments[type] >= 0 && regs->gpr[1] != (uint64_t)kTypeSegments[type]) {
        B3ModRegs r = *regs;
        r.gpr[1] = (uint64_t)kTypeSegments[type];
        api->next(ctx, &r, result);
    } else {
        api->next(ctx, regs, result);
    }
    if (type == TYPE_SPEED) {                      /* the game just set the rate from its table: drain slower */
        float rate, least;
        if (rd(burn + BURN_RATE, &rate)) { rate /= SPEED_DRAIN_SLOWER; wr(burn + BURN_RATE, &rate); }
        if (rd(burn + BURN_MIN_START, &least)) { least /= SPEED_DRAIN_SLOWER; wr(burn + BURN_MIN_START, &least); }
    }
}

/* CB3Burn::StartBurn: a Speed bar boosts only when full */
static void start_burn(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t burn = (uint32_t)regs->gpr[0];
    uint8_t boosting = 0;
    float size = 0.0f, boost = 0.0f;
    (void)user;
    if (type_of(burn) != TYPE_SPEED || (rd8(burn + BURN_BOOSTING, &boosting) && boosting)) {
        api->next(ctx, regs, result);
        return;
    }
    rd(burn + BURN_SIZE, &size);
    rd(burn + BURN_BOOST, &boost);
    if (speed_paused && in_takedown_cam() && boost > EMPTY_EPSILON) {   /* carry on after the takedown camera */
        api->next(ctx, regs, result);
        if ((result->v0 & 0xFF) != 0) {
            speed_paused = 0;
            speed_boosting = 1;
            say("Boost pressed after the takedown camera: Speed boost carries on, count kept");
        }
        return;
    }
    if (boost < size - FULL_EPSILON) {             /* charging: no boost */
        if (!speed_said_locked) {
            char line[80];
            snprintf(line, sizeof line, "Boost pressed at %.0f of %.0f: refused, a Speed bar boosts only when full",
                     (double)boost, (double)size);
            say(line);
            speed_said_locked = 1;
        }
        result->v0 = 0;
        return;
    }
    api->next(ctx, regs, result);
    if ((result->v0 & 0xFF) != 0) {
        speed_boosting = 1;
        speed_paused = 0;
        speed_checked = 0;
        speed_chain = 0;
        speed_counted = 0.0f;
        memset(speed_by_source, 0, sizeof speed_by_source);
        speed_said_ready = 0;
        say("Boost pressed on a full bar: Speed boost started, counting for a Burnout");
    }
}

/* CB3Burn::Update: the end of a Speed boost (ran out: maybe a Burnout; let go early: locked until full) */
static void burn_update(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t burn = (uint32_t)regs->gpr[0];
    uint8_t was_boosting = 0, boosting = 0;
    float size = 0.0f, boost = 0.0f;
    char line[320];
    (void)user;
    if (type_of(burn) != TYPE_SPEED) { api->next(ctx, regs, result); return; }
    rd8(burn + BURN_BOOSTING, &was_boosting);
    api->next(ctx, regs, result);
    rd8(burn + BURN_BOOSTING, &boosting);
    rd(burn + BURN_SIZE, &size);
    rd(burn + BURN_BOOST, &boost);

    /* the Burnout check: from 10 % left of a boost still going, every frame down to empty */
    if (boosting && speed_boosting && boost <= size * SPEED_BURNOUT_AT) {
        float need = size * SPEED_BURNOUT_SHARE;
        char counted[160];
        if (speed_counted >= need) {
            float earned = 0.0f;
            counted_text(counted, sizeof counted);
            rd(burn + BURN_EARNED, &earned);
            earned += size - boost;
            wr(burn + BURN_BOOST, &size);
            wr(burn + BURN_EARNED, &earned);
            speed_chain++;
            snprintf(line, sizeof line, "Burnout x%d: %.0f of %.0f counted (%s): bar refilled, boost goes on",
                     speed_chain, (double)speed_counted, (double)need, counted);
            say(line);
            if (speed_chain == 1) toast_show("BURNOUT!");
            else { char words[24]; snprintf(words, sizeof words, "BURNOUT X%d", speed_chain); toast_show(words); }
            speed_counted = 0.0f;                  /* a new count, for the next Burnout */
            memset(speed_by_source, 0, sizeof speed_by_source);
            speed_checked = 0;
        } else if (!speed_checked) {
            counted_text(counted, sizeof counted);
            snprintf(line, sizeof line, "Boost at 10 %% left: %.0f of %.0f counted (%s), still counting",
                     (double)speed_counted, (double)need, counted);
            say(line);
            speed_checked = 1;
        }
    }
    if (was_boosting && !boosting && speed_boosting) {
        float need = size * SPEED_BURNOUT_SHARE;
        char counted[160];
        speed_boosting = 0;
        counted_text(counted, sizeof counted);
        if (boost <= EMPTY_EPSILON) {              /* it ran out */
            if (speed_counted >= need) {               /* reached on the last frame: the bar refills */
                float earned = 0.0f;
                rd(burn + BURN_EARNED, &earned);
                earned += size;
                wr(burn + BURN_BOOST, &size);
                wr(burn + BURN_EARNED, &earned);
                speed_chain++;
                snprintf(line, sizeof line, "Burnout x%d as the boost ran out: %.0f of %.0f counted (%s): bar refilled",
                         speed_chain, (double)speed_counted, (double)need, counted);
                if (speed_chain == 1) toast_show("BURNOUT!");
                else { char words[24]; snprintf(words, sizeof words, "BURNOUT X%d", speed_chain); toast_show(words); }
            } else {
                snprintf(line, sizeof line, "Boost ran out: no Burnout, %.0f of %.0f counted (%s)",
                         (double)speed_counted, (double)need, counted);
            }
            speed_counted = 0.0f;
            memset(speed_by_source, 0, sizeof speed_by_source);
        } else if (in_takedown_cam()) {            /* the takedown camera: paused, the count kept */
            speed_paused = 1;
            snprintf(line, sizeof line, "Takedown camera stopped the boost at %.0f of %.0f: paused, %.0f counted kept",
                     (double)boost, (double)size, (double)speed_counted);
        } else {
            snprintf(line, sizeof line, "Boost let go or cut short at %.0f of %.0f: bar locked until full, %.0f counted lost",
                     (double)boost, (double)size, (double)speed_counted);
            speed_counted = 0.0f;
            memset(speed_by_source, 0, sizeof speed_by_source);
        }
        say(line);
        speed_said_locked = 0;
    }
    if (speed_paused && !in_takedown_cam()) {      /* not carried on in time: an interruption after all */
        snprintf(line, sizeof line, "Paused boost not carried on after the camera: bar locked until full, %.0f counted lost",
                 (double)speed_counted);
        say(line);
        speed_paused = 0;
        speed_counted = 0.0f;
        memset(speed_by_source, 0, sizeof speed_by_source);
    }
    if (!boosting && boost >= size - FULL_EPSILON && !speed_said_ready) {
        say("Speed bar full: boost ready, BOOST READY toast");
        toast_show("BOOST READY");
        speed_said_ready = 1;
        speed_said_locked = 0;
    }
}

/* ---- the signs (toasts) ---- */

/* queue a sign; the pump raises it when the slot is free */
static void toast_show(const char* words) {
    int k;
    if (!toast_buffers || api->get_setting(self, "toast") != 1) return;
    if (toast_queued == TOAST_QUEUE) {             /* full: the oldest goes */
        for (k = 1; k < TOAST_QUEUE; ++k) toast_queue[k - 1] = toast_queue[k];
        toast_queued--;
    }
    snprintf(toast_queue[toast_queued].text, sizeof toast_queue[0].text, "%s", words);
    toast_queue[toast_queued].vblank = api->vblank();
    toast_queued++;
}

static void toast_pop(void) {
    int k;
    for (k = 1; k < toast_queued; ++k) toast_queue[k - 1] = toast_queue[k];
    if (toast_queued) toast_queued--;
}

/* raise the sign event on player 1's bonus; 1: accepted (pending) */
static int toast_raise(void) {
    B3ModRegs r;
    B3ModResult res;
    memset(&r, 0, sizeof r);
    memset(&res, 0, sizeof res);
    r.gpr[0] = PLAYER_SCORE + SCORE_BONUS;
    r.gpr[1] = SIGN_EVENT;
    return api->call(self, ON_EVENT, &r, &res) && (res.v0 & 0xFF) != 0;   /* no value, no mode flags */
}

/* the pending sign is ours: event 0x77 with the stamp our raise left */
static int toast_is_ours(void) {
    uint32_t event = 0, stamp = 0;
    return toast_current && rd(PLAYER_SCORE + SCORE_PENDING_EVENT, &event) && event == SIGN_EVENT &&
           rd(PLAYER_SCORE + SCORE_SIGN_STAMP, &stamp) && stamp == toast_current_stamp;
}

/* every VBlank: follow the current sign, raise the next */
static void toast_pump(void* user) {
    uint64_t now = api->vblank();
    (void)user;
    if (toast_current && !toast_is_ours()) {       /* gone: drawn, or pushed aside before it was */
        if (!toast_current_drawn && now - toast_current_vblank <= (uint64_t)TOAST_STALE_SECONDS * 60u &&
            toast_queued < TOAST_QUEUE) {          /* pushed aside: again, first */
            int k;
            for (k = toast_queued; k > 0; --k) toast_queue[k] = toast_queue[k - 1];
            snprintf(toast_queue[0].text, sizeof toast_queue[0].text, "%s", toast_current_words);
            toast_queue[0].vblank = toast_current_vblank;
            toast_queued++;
        }
        toast_current = 0;
    }
    while (toast_queued && now - toast_queue[0].vblank > (uint64_t)TOAST_STALE_SECONDS * 60u) toast_pop();
    if (toast_current || !toast_queued || !toast_buffers) return;
    {
        uint32_t text = toast_buffers + (uint32_t)toast_next_buffer * (TOAST_CHARS + 1) * 2u;
        uint16_t utf16[TOAST_CHARS + 1];
        int i;
        for (i = 0; i < TOAST_CHARS && toast_queue[0].text[i]; ++i) utf16[i] = (uint16_t)(unsigned char)toast_queue[0].text[i];
        utf16[i] = 0;
        {
            uint32_t waiting = 0;                  /* another sign waiting: never replace it, wait for it */
            if (rd(PLAYER_SCORE + SCORE_PENDING_EVENT, &waiting) && waiting != 0) return;
        }
        if (!toast_raise()) return;                /* refused (a crash, the mode): next VBlank */
        api->write(self, text, utf16, (uint32_t)(i + 1) * 2u);
        toast_next_buffer = (toast_next_buffer + 1) % TOAST_BUFFERS;
        toast_current = 1;
        toast_current_text = text;
        toast_current_drawn = 0;
        toast_current_vblank = toast_queue[0].vblank;
        snprintf(toast_current_words, sizeof toast_current_words, "%s", toast_queue[0].text);
        rd(PLAYER_SCORE + SCORE_SIGN_STAMP, &toast_current_stamp);
        toast_pop();
    }
}

/* CB3HUDPrimaryMessage::UpdateMessage: our sign drawn with our text */
static void update_message(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t score = 0;
    (void)user;
    if (!toast_current || !rd((uint32_t)regs->gpr[0] + MESSAGE_SCORE, &score) || score != PLAYER_SCORE ||
        !toast_is_ours()) {
        api->next(ctx, regs, result);
        return;
    }
    toast_drawing = 1;
    api->next(ctx, regs, result);
    toast_drawing = 0;
    if (!toast_is_ours()) toast_current_drawn = 1;   /* the game took it: on screen */
}

/* CB3Strings::GetString: our sign's text while UpdateMessage draws our sign */
static void get_string(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    (void)user;
    if (toast_drawing) { result->v0 = toast_current_text; return; }
    api->next(ctx, regs, result);
}

/* CB3Burn::RemoveBurn: a slam never steals a Speed car's boost */
static void remove_burn(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    (void)user;
    if (source == SRC_SLAM && type_of((uint32_t)regs->gpr[0]) == TYPE_SPEED) {
        if (!speed_said_slam) { say("Slammed by a rival: no boost taken from the Speed bar"); speed_said_slam = 1; }
        return;                                    /* skipped */
    }
    api->next(ctx, regs, result);
}

/* Gt2dRenderer::SetTexture: inside a grey bar's draw, note whether the texture is a fire texture */
static void set_texture(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    (void)user;
    if (hide_fire) {
        uint32_t tex = (uint32_t)regs->gpr[0];
        size_t i;
        skip_draw = 0;
        for (i = 0; tex != 0 && i < sizeof fire_textures / sizeof fire_textures[0]; ++i)
            if (fire_textures[i] == tex) { skip_draw = 1; break; }
    }
    api->next(ctx, regs, result);
}

/* the 2D draws of a fire edge / over texture inside a Speed bar's draw: not drawn while grey, faded in after */
#define MAX_STRIP 64
static void draw_call(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    int gouraud = (int)(intptr_t)user;
    if (!hide_fire || !skip_draw) { api->next(ctx, regs, result); return; }
    if (fire_fade <= 0.0f) return;
    if (!gouraud) {                                /* a0: the address of the flat colour */
        uint32_t at = (uint32_t)regs->gpr[0];
        float c[4], keep;
        if (!api->read(self, at, c, 16)) { api->next(ctx, regs, result); return; }
        keep = c[3];
        c[3] *= fire_fade;
        api->write(self, at, c, 16);
        api->next(ctx, regs, result);
        c[3] = keep;
        api->write(self, at, c, 16);
    } else {                                       /* t0: the colours, a1 of them */
        uint32_t at = (uint32_t)regs->gpr[4];
        int n = (int)regs->gpr[1], k;
        float keep[MAX_STRIP][4], c[MAX_STRIP][4];
        if (n <= 0 || n > MAX_STRIP || !api->read(self, at, keep, (uint32_t)n * 16u)) { api->next(ctx, regs, result); return; }
        memcpy(c, keep, (size_t)n * 16u);
        for (k = 0; k < n; ++k) c[k][3] *= fire_fade;
        api->write(self, at, c, (uint32_t)n * 16u);
        api->next(ctx, regs, result);
        api->write(self, at, keep, (uint32_t)n * 16u);
    }
}

/* CB3OfflineSingleRaceLogic::OnCrashStart: a Stunt car keeps half the boost it had, a Speed car 70 % */
static void crash_start(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t car = 0;
    float before = 0.0f, after;
    int stunt;
    (void)user;
    int type = TYPE_NONE;
    stunt = rd((uint32_t)regs->gpr[1] + PHYS_CAR, &car) && car == PLAYER_CAR &&
            ((type = type_of(PLAYER_BURN)) == TYPE_STUNT || type == TYPE_SPEED) &&
            rd(PLAYER_BURN + BURN_BOOST, &before);
    api->next(ctx, regs, result);
    if (stunt) {
        char line[80];
        after = before * (type == TYPE_STUNT ? STUNT_CRASH_KEEP : SPEED_CRASH_KEEP);
        wr(PLAYER_BURN + BURN_BOOST, &after);
        snprintf(line, sizeof line, "Crash: %s boost %s, %.0f to %.0f", kTypeName[type],
                 type == TYPE_STUNT ? "halved" : "cut by 30 %", (double)before, (double)after);
        say(line);
    }
}

/* ---- which car drives which type ---- */

static void lower_trim(const char* in, char* out, size_t n) {
    size_t k = 0;
    int space = 0;
    for (; *in == ' ' || *in == '\t'; ++in) {}
    for (; *in && k + 1 < n; ++in) {
        char c = *in;
        if (c == '\t' || c == '_') c = ' ';           /* Compact_Type_1 = Compact Type 1 */
        if (c == ' ') { if (space) continue; space = 1; } else space = 0;
        out[k++] = (char)(c >= 'A' && c <= 'Z' ? c + 32 : c);
    }
    while (k && out[k - 1] == ' ') k--;
    out[k] = 0;
}

static const char* const kClassFolders[] = {"COMP", "MSCL", "CUPE", "SPRT", "SUPR"};

/* name index 0..66 -> "COMPCAR1" (showroom.cpp name_index, inverted) */
static void index_id(int i, char* out, size_t n) {
    if (i < 50) snprintf(out, n, "%sCAR%d", kClassFolders[i / 10], i % 10 + 1);
    else if (i <= 53) snprintf(out, n, "HSPCCAR%d", 20 + (i - 50));
    else if (i == 54) snprintf(out, n, "HEVYCAR36");
    else if (i <= 56) snprintf(out, n, "HSPCCAR%d", 24 + (i - 55));
    else snprintf(out, n, "HEVYCAR%d", i - 56);
}

/* "COMP/CAR1", "PVEH/COMP/CAR1.BGV", "compcar1" -> "COMPCAR1"; 0: not a car file */
static int key_id(const char* key, char* out, size_t n) {
    char up[64];
    size_t k = 0, j = 0;
    for (; key[k] && j + 1 < sizeof up; ++k) {
        char c = key[k];
        if (c == ' ') continue;
        up[j++] = (char)(c >= 'a' && c <= 'z' ? c - 32 : c);
    }
    up[j] = 0;
    {
        char* p = up;
        char* dot;
        if (strncmp(p, "PVEH/", 5) == 0) p += 5;
        if ((dot = strstr(p, ".BGV")) != 0) *dot = 0;
        if (strlen(p) >= 9 && p[4] == '/' && strncmp(p + 5, "CAR", 3) == 0) {
            snprintf(out, n, "%.4s%s", p, p + 5);
            return 1;
        }
        if (strlen(p) >= 8 && strncmp(p + 4, "CAR", 3) == 0 && p[7] >= '0' && p[7] <= '9') {
            snprintf(out, n, "%.12s", p);
            return 1;
        }
    }
    return 0;
}

/* a type's name or number; TYPE_NONE for Normal / 0 (the game's boost); -1: not a type */
static int type_named(const char* v) {
    char t[24];
    size_t n;
    lower_trim(v, t, sizeof t);
    n = strlen(t);
    if (n >= 2 && t[0] == '[' && t[n - 1] == ']') {   /* [Aggression]: the brackets go */
        char u[24];
        memcpy(u, t + 1, n - 2);
        u[n - 2] = 0;
        lower_trim(u, t, sizeof t);
    }
    if (strcmp(t, "normal") == 0 || strcmp(t, "0") == 0) return TYPE_NONE;
    if (strcmp(t, "stunt") == 0 || strcmp(t, "1") == 0) return TYPE_STUNT;
    if (strcmp(t, "aggression") == 0 || strcmp(t, "2") == 0) return TYPE_AGGRESSION;
    if (strcmp(t, "speed") == 0 || strcmp(t, "3") == 0) return TYPE_SPEED;
    return -1;
}

static void add_assign(AssignTable* t, uint64_t id, const char* key_name, int type, int line) {
    int k;
    for (k = 0; k < t->count; ++k) {               /* the same car again: the later line wins */
        if ((id && t->list[k].id == id) || (key_name && key_name[0] && strcmp(t->list[k].key_name, key_name) == 0)) {
            char msg[128];
            snprintf(msg, sizeof msg, "%s line %d: the car of line %d again, line %d wins", t->file, line,
                     t->list[k].line, line);
            api->log(self, B3MOD_LOG_WARN, msg);
            t->list[k].type = type;
            t->list[k].line = line;
            return;
        }
    }
    if (t->count == MAX_ASSIGN) return;
    t->list[t->count].id = id;
    t->list[t->count].type = type;
    t->list[t->count].line = line;
    snprintf(t->list[t->count].key_name, sizeof t->list[0].key_name, "%s", key_name ? key_name : "");
    t->count++;
}

/* a boost types file, at start */
static void read_config(AssignTable* t) {
    static char text[CONFIG_MAX_BYTES + 1];
    int64_t size = api->data_size(self, t->file), got;
    char* p;
    int line_no = 0, in_cars = 0;
    if (size < 0) {
        char msg[96];
        snprintf(msg, sizeof msg, "no %s in the mod's folder%s", t->file,
                 t == &custom_table ? ": Custom uses the default list" : ": Default uses Compact Types 1-3");
        api->log(self, B3MOD_LOG_INFO, msg);
        return;
    }
    t->found = 1;
    if (size > CONFIG_MAX_BYTES) size = CONFIG_MAX_BYTES;
    got = api->read_data(self, t->file, 0, text, (uint64_t)size);
    if (got < 0) return;
    text[got] = 0;
    for (p = text; *p;) {
        char* end = p;
        char* eq;
        char line[160];
        size_t len;
        while (*end && *end != '\n') end++;
        len = (size_t)(end - p);
        if (len >= sizeof line) len = sizeof line - 1;
        memcpy(line, p, len);
        line[len] = 0;
        p = *end ? end + 1 : end;
        line_no++;
        if (len && line[len - 1] == '\r') line[--len] = 0;
        {
            char tl[160];
            lower_trim(line, tl, sizeof tl);
            if (!tl[0] || tl[0] == '#' || tl[0] == ';') continue;
            if (tl[0] == '[') { in_cars = strncmp(tl, "[cars]", 6) == 0; continue; }
        }
        if (!in_cars || (eq = strchr(line, '=')) == 0) continue;
        *eq = 0;
        {
            char id[24], key[CAR_NAME_CHARS + 1], msg[160];
            int type = type_named(eq + 1);
            if (type < 0) {
                snprintf(msg, sizeof msg, "%s line %d: \"%.40s\" is not Normal, Stunt, Aggression or Speed (0-3): ignored", t->file,
                         line_no, eq + 1);
                api->log(self, B3MOD_LOG_WARN, msg);
                continue;
            }
            if (key_id(line, id, sizeof id)) add_assign(t, gtid(id), 0, type, line_no);
            else {
                lower_trim(line, key, sizeof key);
                if (key[0]) add_assign(t, 0, key, type, line_no);
            }
        }
    }
}

/* the 67 car names from the game's strings: the block starting "Compact Type 1" */
static void read_car_names(void) {
    uint32_t table_obj = 0, count = 0, ptrs = 0, k;
    if (have_car_names) return;
    if (!rd(G_STRINGS, &table_obj) || !table_obj || !rd(table_obj + 8u, &count) || !rd(table_obj + 12u, &ptrs) || !ptrs)
        return;
    for (k = 0; k + CAR_NAMES <= count; ++k) {
        uint32_t at = 0;
        uint16_t ch[16];
        static const char want[] = "Compact Type 1";
        int i, same = 1;
        if (!rd(ptrs + 4u * k, &at) || !at || !api->read(self, at, ch, sizeof ch)) continue;
        for (i = 0; i < 14; ++i) if (ch[i] != (uint16_t)want[i]) { same = 0; break; }
        if (!same || ch[14] != 0) continue;
        for (i = 0; i < CAR_NAMES; ++i) {
            uint16_t name[CAR_NAME_CHARS];
            int c;
            car_names[i][0] = 0;
            if (!rd(ptrs + 4u * (k + (uint32_t)i), &at) || !at || !api->read(self, at, name, sizeof name)) continue;
            for (c = 0; c < CAR_NAME_CHARS && name[c]; ++c) car_names[i][c] = name[c] < 128 ? (char)name[c] : '?';
            car_names[i][c] = 0;
            while (c && car_names[i][c - 1] == ' ') car_names[i][--c] = 0;
        }
        have_car_names = 1;
        return;
    }
}

/* a table's names matched to cars; 1: it names a car */
static int resolve_table(AssignTable* t) {
    int k, i, named = 0;
    char msg[160], id[24];
    for (k = 0; k < t->count; ++k) {
        if (!t->list[k].id) {
            for (i = 0; i < CAR_NAMES; ++i) {
                char n[CAR_NAME_CHARS + 1];
                lower_trim(car_names[i], n, sizeof n);
                if (strcmp(n, t->list[k].key_name) == 0) { index_id(i, id, sizeof id); t->list[k].id = gtid(id); break; }
            }
            if (!t->list[k].id) {
                snprintf(msg, sizeof msg, "%s line %d: \"%s\" is not a car: ignored", t->file, t->list[k].line,
                         t->list[k].key_name);
                api->log(self, B3MOD_LOG_WARN, msg);
                continue;
            }
        }
        named++;
    }
    if (t->found) {
        int typed = 0;
        for (k = 0; k < t->count; ++k) if (t->list[k].id && t->list[k].type != TYPE_NONE) typed++;
        snprintf(msg, sizeof msg, "%s read: %d car%s listed, %d with a boost type", t->file, named,
                 named == 1 ? "" : "s", typed);
        say_log(msg);
    }
    return named;
}

/* the first race: names matched to cars */
static void resolve_config(void) {
    if (names_resolved) return;
    read_car_names();
    if (!have_car_names) return;                   /* the strings not there yet: the next race */
    names_resolved = 1;
    if (!resolve_table(&default_table) && default_table.found)
        api->log(self, B3MOD_LOG_WARN, DEFAULT_FILE " names no car: Default uses Compact Types 1-3");
    resolve_table(&custom_table);
}

/* a car's name for the log: the game's, or its file */
static void car_display_name(uint64_t car, char* out, size_t n) {
    char text[13], id[24];
    int i;
    gtid_text(car, text);
    snprintf(out, n, "%s", text[0] ? text : "(no car)");
    if (!have_car_names) return;
    for (i = 0; i < CAR_NAMES; ++i) {
        index_id(i, id, sizeof id);
        if (strcmp(id, text) == 0 && car_names[i][0]) { snprintf(out, n, "%s", car_names[i]); return; }
    }
}

/* ---- a new race ---- */

static int table_type(const AssignTable* t, uint64_t car, int* named) {
    int i;
    *named = 0;
    for (i = 0; i < t->count; ++i) {
        if (!t->list[i].id) continue;
        (*named)++;
        if (t->list[i].id == car) return t->list[i].type;
    }
    return TYPE_NONE;
}

/* the type a car drives under the "Boost Types" setting (not counting the event) */
static int type_for_car(uint64_t car) {
    int i, named = 0, mode = api->get_setting(self, "boost_types"), type;
    if (mode == ASSIGN_OFF || !car) return TYPE_NONE;
    if (mode == ASSIGN_STUNT) return TYPE_STUNT;
    if (mode == ASSIGN_SPEED) return TYPE_SPEED;
    if (mode == ASSIGN_AGGRESSION) return TYPE_AGGRESSION;
    if (mode == ASSIGN_CUSTOM && custom_table.found) return table_type(&custom_table, car, &named);
    type = table_type(&default_table, car, &named);   /* Default */
    if (named) return type;
    for (i = 0; i < (int)(sizeof kDefaultCars / sizeof kDefaultCars[0]); ++i)
        if (car == gtid(kDefaultCars[i].gtid)) return kDefaultCars[i].type;
    return TYPE_NONE;
}

static int race_is_time_attack;

static void find_race_type(void) {
    uint64_t car = 0;
    race_type = TYPE_NONE;
    race_car_name[0] = 0;
    resolve_config();
    race_is_time_attack = time_attack_event();
    if (crash_mode() || !api->read(self, G_MENU_CHOICES + CHOICE_PLAYER_CAR, &car, 8)) return;
    car_display_name(car, race_car_name, sizeof race_car_name);
    race_type = type_for_car(car);
}

/* ---- SELECT CAR: the type of the car on show ---- */

/* the label's place on the 640 x 448 screen: its right edge on the car name's (x 587), just above it */
#define SELECT_LABEL_RIGHT 587.0f
#define SELECT_LABEL_SIZE  10.4f   /* 80 % of the first try's 13 */
#define SELECT_LABEL_TOP   314.6f  /* its foot where the first try's was */
#define SELECT_SHADOW_X    0.65f   /* ~2 px at 1377 px high: the white copy's offset, left */
#define SELECT_SHADOW_Y    0.33f   /* ~1 px, up */

/* the port's stroke font's width for capitals (src/b3replay/glyphdraw.cpp letter() and text(): each letter's width x
 * the size, and between letters the stroke (0.16 x size) + 0.24 x size) */
static float stroke_text_width(const char* text, float size) {
    static const float kWidth[26] = {0.68f, 0.56f, 0.6f, 0.6f, 0.52f, 0.5f, 0.64f, 0.6f, 0.0f, 0.48f, 0.6f, 0.48f, 0.76f,
                                     0.62f, 0.7f, 0.56f, 0.7f, 0.6f, 0.58f, 0.6f, 0.6f, 0.66f, 0.9f, 0.62f, 0.64f, 0.58f};
    float w = 0.0f;
    int n = 0;
    for (; *text; ++text, ++n) {
        char c = *text;
        w += (c >= 'A' && c <= 'Z' ? kWidth[c - 'A'] : 0.35f) * size;
        if (n) w += 0.40f * size;
    }
    return w;
}

static void car_select_draw(void* user) {
    uint32_t page = 0;
    int8_t slot = -1;
    int32_t state = 0;
    uint64_t car = 0;
    int type;
    static const char* const label[] = {"", "STUNT", "SPEED", "AGGRESSION"};
    static const uint32_t colour[] = {0, B3MOD_RGBA(80, 230, 90, 255), B3MOD_RGBA(250, 215, 40, 255),
                                      B3MOD_RGBA(235, 45, 40, 255)};
    (void)user;
    if (!rd(G_MENU_PAGE, &page) || page != CAR_SELECT_PAGE) return;
    if (!api->read(self, VIEWER_SLOT, &slot, 1) || slot < 0 || slot > 1) return;
    if (!rd(VIEWER_STATE, &state) || state == 1) return;           /* changing cars */
    if (!api->read(self, VIEWER_CAR_IDS + VIEWER_CAR_STRIDE * (uint32_t)slot, &car, 8)) return;
    resolve_config();
    type = type_for_car(car);
    if (type == TYPE_NONE) return;
    {
        const float size = SELECT_LABEL_SIZE;
        const float x = SELECT_LABEL_RIGHT - stroke_text_width(label[type], size);
        api->text(self, x, SELECT_LABEL_TOP, size, colour[type], label[type]);   /* the colour, underneath */
        api->text(self, x - SELECT_SHADOW_X, SELECT_LABEL_TOP - SELECT_SHADOW_Y, size, B3MOD_RGBA(255, 255, 255, 255),
                  label[type]);                                              /* white on top: a coloured shadow */
    }
}

/* CB3Burn::Prepare */
static void burn_prepare(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t burn = (uint32_t)regs->gpr[0];
    uint64_t now = api->vblank();
    int new_race, type;
    (void)user;
    api->next(ctx, regs, result);
    if (burn != PLAYER_BURN) return;
    new_race = last_prepare_vblank == 0 || now - last_prepare_vblank > NEW_RACE_GAP_VBLANKS;
    last_prepare_vblank = now;
    find_race_type();
    type = type_of(burn);
    if (kTypeSegments[type] >= 0) set_segments(burn, kTypeSegments[type]);   /* every Prepare resets the bar */
    if (!new_race) return;

    speed_boosting = speed_paused = 0;
    speed_counted = 0.0f;
    memset(speed_by_source, 0, sizeof speed_by_source);
    speed_said_locked = speed_said_ready = speed_said_slam = speed_checked = 0;
    cam_ptr = 0;
    cam_end_vblank = 0;
    toast_queued = toast_current = toast_drawing = 0;
    speed_chain = stunt_said_max_drift = 0;
    ready_vblank = 0;
    last_look_drawn = LOOK_GAME;
    set_look(type == TYPE_NONE ? LOOK_GAME : wanted_look());
    if (race_is_time_attack && api->get_setting(self, "boost_types") != ASSIGN_OFF) {
        char line[96];
        snprintf(line, sizeof line, "Race start, Time Attack or Burning Lap: the game's own boost for %s",
                 race_car_name[0] ? race_car_name : "every car");
        say(line);
    } else if (type != TYPE_NONE) {
        char line[160];
        snprintf(line, sizeof line, "Race start: %s drives the %s boost type", race_car_name, kTypeName[type]);
        say(line);
    } else if (wants_lines()) {
        char line[96];
        snprintf(line, sizeof line, "Race start: %s keeps the game's boost%s",
                 race_car_name[0] ? race_car_name : "your car", crash_mode() ? " (Crash mode)" : "");
        say(line);
    }
}

B3MOD_DECLARE_VERSION()

B3MOD_EXPORT int b3mod_main(const B3ModApi* a, B3ModSelf* s) {
    static const char* const assign_values[] = {"Off", "Default", "Custom", "All Stunt", "All Speed", "All Aggression"};
    static const char* const debug_values[] = {"Off", "Log Only", "Log + HUD"};
    B3ModSetting assign = {sizeof(B3ModSetting), B3MOD_SETTING_CHOICE, "boost_types", "Boost Types",
                           "Default: the mod's list. Custom: copy boost-types-default.ini, rename it boost-types-custom.ini, edit it. All: one type.",
                           assign_values, 6, ASSIGN_DEFAULT};
    B3ModSetting colours = {sizeof(B3ModSetting), B3MOD_SETTING_TOGGLE, "colours", "Boost Bar Colors",
                            "Recolors the Boost Bar to signify current car's Boost Type.", 0, 0, 1};
    B3ModSetting toast = {sizeof(B3ModSetting), B3MOD_SETTING_TOGGLE, "toast", "Toasts",
                          "Displays Toasts for Boost Ready, Burnouts, Burnout Chains and Max Drift.", 0, 0, 1};
    B3ModSetting debug = {sizeof(B3ModSetting), B3MOD_SETTING_CHOICE, "debug_mode", "Debug Mode",
                          "The mod's changes in the game's log (Log Only), and on screen too (Log + HUD).",
                          debug_values, 3, 0};
    uint32_t fns[] = {ADD_BURN, START_BURN, BURN_UPDATE, BURN_PREPARE, BURN_ADD_SEGMENT, BURN_REMOVE_SEG,
                      BURN_SET_SEGMENTS, CRASH_START, BAR_RENDER, BAR_BACKGROUND, IS_CRASH_MODE, REMOVE_BURN,
                      SET_TEXTURE, DRAW_SPRITES, DRAW_STRIP_FLAT, DRAW_STRIP_GOURAUD, CAM_START_FN, ON_EVENT,
                      UPDATE_MESSAGE, GET_STRING};
    size_t i;
    int k;
    api = a;
    self = s;
    for (i = 0; i < sizeof fns / sizeof fns[0]; ++i)
        if (!api->has_function(self, fns[i])) goto missing;
    for (k = 1; k < SRC_COUNT; ++k)
        if (!api->has_function(self, kSources[k].fn)) goto missing;
    default_table.file = DEFAULT_FILE;
    custom_table.file = CONFIG_FILE;
    read_config(&default_table);
    read_config(&custom_table);

    if (!api->add_setting(self, &assign) || !api->add_setting(self, &colours) || !api->add_setting(self, &toast) ||
        !api->add_setting(self, &debug))
        return 2;
    toast_buffers = api->alloc(self, (uint32_t)TOAST_BUFFERS * (TOAST_CHARS + 1) * 2u, 16);
    if (!toast_buffers) api->log(self, B3MOD_LOG_WARN, "no guest memory for the signs: no toasts");
    for (k = 1; k < SRC_COUNT; ++k)
        if (k != SRC_DRIFT && k != SRC_TAKEDOWN && !api->wrap(self, kSources[k].fn, source_wrap, (void*)(intptr_t)k))
            return 3;
    if (!api->wrap(self, DRIFT_FN, drift_wrap, 0)) return 3;
    if (!api->wrap(self, TAKEDOWN_FN, takedown_wrap, 0)) return 3;
    if (!api->wrap(self, ADD_BURN, add_burn, 0)) return 4;
    if (!api->wrap(self, START_BURN, start_burn, 0)) return 5;
    if (!api->wrap(self, BURN_UPDATE, burn_update, 0)) return 6;
    if (!api->wrap(self, BURN_PREPARE, burn_prepare, 0)) return 7;
    if (!api->wrap(self, BURN_ADD_SEGMENT, burn_change_segment, 0)) return 8;
    if (!api->wrap(self, BURN_REMOVE_SEG, burn_change_segment, 0)) return 9;
    if (!api->wrap(self, BURN_SET_SEGMENTS, burn_set_segments, 0)) return 10;
    if (!api->wrap(self, CRASH_START, crash_start, 0)) return 11;
    if (!api->wrap(self, BAR_RENDER, bar_render, 0)) return 12;
    if (!api->wrap(self, BAR_BACKGROUND, bar_background, 0)) return 13;
    if (!api->wrap(self, REMOVE_BURN, remove_burn, 0)) return 14;
    if (!api->wrap(self, SET_TEXTURE, set_texture, 0)) return 15;
    if (!api->wrap(self, DRAW_SPRITES, draw_call, (void*)(intptr_t)0)) return 16;
    if (!api->wrap(self, DRAW_STRIP_FLAT, draw_call, (void*)(intptr_t)0)) return 17;
    if (!api->wrap(self, DRAW_STRIP_GOURAUD, draw_call, (void*)(intptr_t)1)) return 18;
    if (!api->wrap(self, CAM_START_FN, cam_start, 0)) return 20;
    if (!api->wrap(self, UPDATE_MESSAGE, update_message, 0)) return 21;
    if (!api->wrap(self, GET_STRING, get_string, 0)) return 22;
    if (!api->on_frame(self, hud_draw, 0)) return 19;
    if (!api->on_vblank(self, toast_pump, 0)) return 23;
    if (!api->on_frame(self, car_select_draw, 0)) return 24;
    return 0;

missing:
    api->log(self, B3MOD_LOG_ERROR, "a boost function is not native in this port version");
    return 1;
}
