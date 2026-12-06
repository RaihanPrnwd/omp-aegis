#if defined _omp_aegis_included
	#endinput
#endif
#define _omp_aegis_included

/**
 * ============================================================================
 * omp_aegis v1.0.0 - 4-Layer Fortress Anti-Cheat for open.mp & SA:MP
 * Powered by:
 *   - oscar-broman/samp-weapon-config (Required: server-side combat/HP/hit validation)
 *   - katursis/Pawn.RakNet            (Required: deep pre-engine packet & RPC firewall)
 *   - Pottus/ColAndreas               (Required: 3D raycast wallshot, noclip, water-walk,
 *                                      & ground-height airbreak/fly detection)
 *   - oscar-broman/SKY                (Optional/SA:MP: C++ rate limit, sync bug patches,
 *                                      invalid-packet timeout & instant sync freeze)
 *
 * Maintainer: RaihanPrnwd
 * Repository: https://github.com/RaihanPrnwd/omp-aegis
 * License: MIT
 *
 * Usage:
 *   // On open.mp:
 *   #include <open.mp>
 *   #include <Pawn.RakNet>
 *   #include <colandreas>
 *   #include <weapon-config>
 *   #include <omp_aegis>
 *
 *   // On SA:MP 0.3.7 / 0.3.DL (with SKY C++ hardening):
 *   #include <a_samp>
 *   #include <Pawn.RakNet>
 *   #include <SKY>
 *   #include <colandreas>
 *   #include <weapon-config>
 *   #include <omp_aegis>
 * ============================================================================
 */

#if !defined _INC_open_mp && !defined _samp_included
	#tryinclude <open.mp>
	#if !defined _INC_open_mp
		#tryinclude <a_samp>
	#endif
	#if !defined _INC_open_mp && !defined _samp_included
		#error [omp_aegis] Please include <open.mp> or <a_samp> before <omp_aegis>.
	#endif
#endif

#if !defined PAWNRAKNET_INC_
	#tryinclude <Pawn.RakNet>
	#if !defined PAWNRAKNET_INC_
		#error [omp_aegis] <Pawn.RakNet> (github.com/katursis/Pawn.RakNet) is REQUIRED. Include it before <omp_aegis>.
	#endif
#endif

#if defined AEGIS_USE_SKY && !defined _INC_SKY
	#tryinclude <SKY>
	#if !defined _INC_SKY
		#error [omp_aegis] AEGIS_USE_SKY was defined, but <SKY> (github.com/oscar-broman/SKY) could not be found.
	#endif
#endif

#if !defined _INC_WEAPON_CONFIG
	#tryinclude <weapon-config>
	#if !defined _INC_WEAPON_CONFIG
		#error [omp_aegis] <weapon-config> (github.com/oscar-broman/samp-weapon-config) is REQUIRED. Include it before <omp_aegis>.
	#endif
#endif

#if !defined _colandreas_included
	#tryinclude <colandreas>
	#if !defined _colandreas_included
		#error [omp_aegis] <colandreas> (github.com/Pottus/ColAndreas) is REQUIRED. Include it before <omp_aegis>.
	#endif
#endif

// ----------------------------------------------------------------------------
// Configuration Defaults (override before #include <omp_aegis>)
// ----------------------------------------------------------------------------

#if !defined AEGIS_VERSION
	#define AEGIS_VERSION                       "1.0.0"
#endif

#if !defined AEGIS_MAX_PING
	#define AEGIS_MAX_PING                      (350)
#endif

#if !defined AEGIS_DEFAULT_GRACE_MS
	#define AEGIS_DEFAULT_GRACE_MS              (2000)
#endif

#if !defined AEGIS_SYNC_INTERVAL_MS
	#define AEGIS_SYNC_INTERVAL_MS              (200)
#endif

#if !defined AEGIS_STRIKE_DECAY_MS
	#define AEGIS_STRIKE_DECAY_MS               (30000)
#endif

#if !defined AEGIS_KICK_DELAY_MS
	#define AEGIS_KICK_DELAY_MS                 (150)
#endif

#if !defined AEGIS_ONFOOT_MAX_SPEED
	#define AEGIS_ONFOOT_MAX_SPEED              (0.75)
#endif

#if !defined AEGIS_VEH_MAX_SPEED
	#define AEGIS_VEH_MAX_SPEED                 (2.85)
#endif

#if !defined AEGIS_AIRCRAFT_MAX_SPEED
	#define AEGIS_AIRCRAFT_MAX_SPEED            (3.90)
#endif

#if !defined AEGIS_TELEPORT_ONFOOT_DIST
	#define AEGIS_TELEPORT_ONFOOT_DIST          (35.0)
#endif

#if !defined AEGIS_TELEPORT_VEH_DIST
	#define AEGIS_TELEPORT_VEH_DIST             (110.0)
#endif

#if !defined AEGIS_CAR_TROLL_MAX_DIST
	#define AEGIS_CAR_TROLL_MAX_DIST            (22.0)
#endif

#if !defined AEGIS_CAR_TROLL_MAX_VEL
	#define AEGIS_CAR_TROLL_MAX_VEL             (1.65)
#endif

#if !defined AEGIS_CAR_TROLL_MAX_ANGVEL
	#define AEGIS_CAR_TROLL_MAX_ANGVEL          (5.0)
#endif

#if !defined AEGIS_AIM_MIN_DOT
	#define AEGIS_AIM_MIN_DOT                   (0.65)
#endif

#if !defined AEGIS_MAX_PACKETS_PER_SEC
	#define AEGIS_MAX_PACKETS_PER_SEC           (180)
#endif

#if !defined AEGIS_MAX_RPCS_PER_SEC
	#define AEGIS_MAX_RPCS_PER_SEC              (45)
#endif

#if !defined AEGIS_FAKE_KILL_WINDOW_MS
	#define AEGIS_FAKE_KILL_WINDOW_MS           (4000)
#endif

#if !defined AEGIS_WORLD_BOUND
	#define AEGIS_WORLD_BOUND                   (19500.0)
#endif

// SKY C++ Anti-Abuse Defaults (active when <SKY> is included)
#if !defined AEGIS_SKY_INVALID_THRESHOLD
	#define AEGIS_SKY_INVALID_THRESHOLD         (5)
#endif

#if !defined AEGIS_SKY_INVALID_TIMEOUT_MS
	#define AEGIS_SKY_INVALID_TIMEOUT_MS        (30000)
#endif

#if !defined AEGIS_SKY_RATE_LIMIT_MAX
	#define AEGIS_SKY_RATE_LIMIT_MAX            (180)
#endif

#if !defined AEGIS_SKY_RATE_LIMIT_WINDOW_MS
	#define AEGIS_SKY_RATE_LIMIT_WINDOW_MS      (1000)
#endif

#if !defined AEGIS_SKY_DISABLE_SYNC_BUGS
	#define AEGIS_SKY_DISABLE_SYNC_BUGS         (1)
#endif

#if !defined AEGIS_SKY_ALLOW_KNIFE_SYNC
	#define AEGIS_SKY_ALLOW_KNIFE_SYNC          (0)
#endif

// ColAndreas 3D Collision Defaults
#if !defined AEGIS_COL_WORLD_ZERO_ONLY
	#define AEGIS_COL_WORLD_ZERO_ONLY           (1)
#endif

#if !defined AEGIS_COL_AIRBREAK_HEIGHT
	#define AEGIS_COL_AIRBREAK_HEIGHT           (4.5)
#endif

#if !defined AEGIS_COL_WALLSHOT_MIN_DIST
	#define AEGIS_COL_WALLSHOT_MIN_DIST         (6.0)
#endif

#if !defined AEGIS_COL_WALLSHOT_MARGIN
	#define AEGIS_COL_WALLSHOT_MARGIN           (1.75)
#endif

// ----------------------------------------------------------------------------
// Enumerations & Constants
// ----------------------------------------------------------------------------

enum AEGIS_CHEAT
{
	AEGIS_CHEAT_MONEY = 0,
	AEGIS_CHEAT_HEALTH_SPOOF,
	AEGIS_CHEAT_ARMOUR_SPOOF,
	AEGIS_CHEAT_WEAPON,
	AEGIS_CHEAT_AMMO,
	AEGIS_CHEAT_RAPID_FIRE,
	AEGIS_CHEAT_SILENT_AIM,
	AEGIS_CHEAT_AIMBOT,
	AEGIS_CHEAT_DAMAGE_SPOOF,
	AEGIS_CHEAT_TELEPORT,
	AEGIS_CHEAT_AIRBREAK,
	AEGIS_CHEAT_SPEED_HACK,
	AEGIS_CHEAT_JETPACK,
	AEGIS_CHEAT_VEHICLE_REPAIR,
	AEGIS_CHEAT_VEHICLE_JACK,
	AEGIS_CHEAT_CAR_TROLL,
	AEGIS_CHEAT_TRAILER_TROLL,
	AEGIS_CHEAT_INVISIBLE,
	AEGIS_CHEAT_FAKE_KILL,
	AEGIS_CHEAT_DIALOG_SPOOF,
	AEGIS_CHEAT_PACKET_FLOOD,
	AEGIS_CHEAT_CRASHER,
	AEGIS_CHEAT_SPECTATE_HACK,
	AEGIS_CHEAT_WALLSHOT,
	AEGIS_CHEAT_NOCLIP,
	AEGIS_CHEAT_WATER_WALK
};

#define AEGIS_CHEAT_COUNT                       (26)

#if AEGIS_CHEAT_COUNT > 32
	#error [omp_aegis] AEGIS_CHEAT_COUNT exceeds 32-bit per-player bitmask capacity.
#endif

enum AEGIS_ACTION
{
	AEGIS_ACTION_NONE = 0,
	AEGIS_ACTION_WARN,
	AEGIS_ACTION_REVERT,
	AEGIS_ACTION_KICK,
	AEGIS_ACTION_BAN
};

// ----------------------------------------------------------------------------
// Custom Callback Forwards
// ----------------------------------------------------------------------------

/**
 * Called whenever Aegis detects a cheat violation.
 * Return 0 from your gamemode to suppress Aegis's automatic action (revert/kick/ban).
 * Return 1 (or omit the callback) to allow Aegis's configured action to proceed.
 */
forward OnAegisCheatDetected(playerid, AEGIS_CHEAT:cheat, strikes, maxStrikes, const details[]);
forward Aegis_DeferredAction(playerid, action, cheat);

// ----------------------------------------------------------------------------
// Static Lookup Tables
// ----------------------------------------------------------------------------

static const s_AegisCheatName[AEGIS_CHEAT_COUNT][28] =
{
	"Money Hack",
	"Health Spoof",
	"Armour Spoof",
	"Weapon Hack",
	"Ammo Hack",
	"Rapid Fire",
	"Silent Aim / Invalid Hit",
	"Aimbot / ProAim Cone",
	"Damage Spoof",
	"Teleport Hack",
	"Airbreak / Fly Hack",
	"Speed Hack",
	"Jetpack Hack",
	"Vehicle Repair Hack",
	"Vehicle Jack / Warp",
	"Car Troll / Magnet",
	"Trailer Troll / Crasher",
	"Invisibility / Ghost Sync",
	"Fake Kill / Death Flood",
	"Dialog Spoof",
	"Packet / RPC Flood",
	"Crasher / Malformed Packet",
	"Spectate Hack",
	"Wallshot / Shoot-Through",
	"Noclip / Wall-Walk",
	"Water Walk / Drive-On-Water"
};

// Accurate GTA:SA weapon slot map for weapon IDs 0..46
static const WEAPON_SLOT:s_AegisWeaponSlot[47] =
{
	WEAPON_SLOT_UNARMED,       // 0  Fist
	WEAPON_SLOT_UNARMED,       // 1  Brass Knuckles
	WEAPON_SLOT_MELEE,         // 2  Golf Club
	WEAPON_SLOT_MELEE,         // 3  Nite Stick
	WEAPON_SLOT_MELEE,         // 4  Knife
	WEAPON_SLOT_MELEE,         // 5  Baseball Bat
	WEAPON_SLOT_MELEE,         // 6  Shovel
	WEAPON_SLOT_MELEE,         // 7  Pool Cue
	WEAPON_SLOT_MELEE,         // 8  Katana
	WEAPON_SLOT_MELEE,         // 9  Chainsaw
	WEAPON_SLOT_GIFT,          // 10 Purple Dildo
	WEAPON_SLOT_GIFT,          // 11 Dildo
	WEAPON_SLOT_GIFT,          // 12 Vibrator
	WEAPON_SLOT_GIFT,          // 13 Silver Vibrator
	WEAPON_SLOT_GIFT,          // 14 Flowers
	WEAPON_SLOT_GIFT,          // 15 Cane
	WEAPON_SLOT_EXPLOSIVES,    // 16 Grenade
	WEAPON_SLOT_EXPLOSIVES,    // 17 Teargas
	WEAPON_SLOT_EXPLOSIVES,    // 18 Molotov
	WEAPON_SLOT_UNKNOWN,       // 19 Unused
	WEAPON_SLOT_UNKNOWN,       // 20 Unused
	WEAPON_SLOT_UNKNOWN,       // 21 Unused
	WEAPON_SLOT_PISTOL,        // 22 9mm
	WEAPON_SLOT_PISTOL,        // 23 Silenced 9mm
	WEAPON_SLOT_PISTOL,        // 24 Desert Eagle
	WEAPON_SLOT_SHOTGUN,       // 25 Shotgun
	WEAPON_SLOT_SHOTGUN,       // 26 Sawnoff
	WEAPON_SLOT_SHOTGUN,       // 27 Combat Shotgun
	WEAPON_SLOT_MACHINE_GUN,   // 28 Micro SMG
	WEAPON_SLOT_MACHINE_GUN,   // 29 MP5
	WEAPON_SLOT_ASSAULT_RIFLE, // 30 AK-47
	WEAPON_SLOT_ASSAULT_RIFLE, // 31 M4
	WEAPON_SLOT_MACHINE_GUN,   // 32 Tec-9
	WEAPON_SLOT_LONG_RIFLE,    // 33 Country Rifle
	WEAPON_SLOT_LONG_RIFLE,    // 34 Sniper Rifle
	WEAPON_SLOT_ARTILLERY,     // 35 RPG
	WEAPON_SLOT_ARTILLERY,     // 36 HS Rocket
	WEAPON_SLOT_ARTILLERY,     // 37 Flamethrower
	WEAPON_SLOT_ARTILLERY,     // 38 Minigun
	WEAPON_SLOT_EXPLOSIVES,    // 39 Satchel Charge
	WEAPON_SLOT_DETONATOR,     // 40 Detonator
	WEAPON_SLOT_EQUIPMENT,     // 41 Spraycan
	WEAPON_SLOT_EQUIPMENT,     // 42 Fire Extinguisher
	WEAPON_SLOT_EQUIPMENT,     // 43 Camera
	WEAPON_SLOT_GADGET,        // 44 Night Vision
	WEAPON_SLOT_GADGET,        // 45 Thermal Goggles
	WEAPON_SLOT_GADGET         // 46 Parachute
};

// Conservative minimum interval (ms) between bullets for bullet-firing weapons
static const s_AegisMinShotMs[47] =
{
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0,
	105, // 22 Colt 45
	155, // 23 Silenced 9mm
	210, // 24 Deagle
	520, // 25 Shotgun
	125, // 26 Sawnoff
	185, // 27 Combat Shotgun
	42,  // 28 Micro SMG
	62,  // 29 MP5
	72,  // 30 AK-47
	72,  // 31 M4
	42,  // 32 Tec-9
	480, // 33 Country Rifle
	520, // 34 Sniper Rifle
	0, 0, 0,
	15,  // 38 Minigun
	0, 0, 0, 0, 0, 0, 0, 0
};

// ----------------------------------------------------------------------------
// Per-Cheat Policy Configuration
// ----------------------------------------------------------------------------

static stock bool:s_AegisEnabled[AEGIS_CHEAT_COUNT] = { true, ... };

static stock AEGIS_ACTION:s_AegisAction[AEGIS_CHEAT_COUNT] =
{
	AEGIS_ACTION_REVERT, // MONEY
	AEGIS_ACTION_WARN,   // HEALTH_SPOOF (weapon-config enforces server HP)
	AEGIS_ACTION_WARN,   // ARMOUR_SPOOF (weapon-config enforces server armour)
	AEGIS_ACTION_KICK,   // WEAPON
	AEGIS_ACTION_KICK,   // AMMO
	AEGIS_ACTION_KICK,   // RAPID_FIRE
	AEGIS_ACTION_KICK,   // SILENT_AIM
	AEGIS_ACTION_KICK,   // AIMBOT
	AEGIS_ACTION_KICK,   // DAMAGE_SPOOF
	AEGIS_ACTION_KICK,   // TELEPORT
	AEGIS_ACTION_KICK,   // AIRBREAK
	AEGIS_ACTION_KICK,   // SPEED_HACK
	AEGIS_ACTION_KICK,   // JETPACK
	AEGIS_ACTION_REVERT, // VEHICLE_REPAIR
	AEGIS_ACTION_KICK,   // VEHICLE_JACK
	AEGIS_ACTION_REVERT, // CAR_TROLL
	AEGIS_ACTION_KICK,   // TRAILER_TROLL
	AEGIS_ACTION_KICK,   // INVISIBLE
	AEGIS_ACTION_KICK,   // FAKE_KILL
	AEGIS_ACTION_KICK,   // DIALOG_SPOOF
	AEGIS_ACTION_KICK,   // PACKET_FLOOD
	AEGIS_ACTION_BAN,    // CRASHER
	AEGIS_ACTION_KICK,   // SPECTATE_HACK
	AEGIS_ACTION_KICK,   // WALLSHOT
	AEGIS_ACTION_KICK,   // NOCLIP
	AEGIS_ACTION_KICK    // WATER_WALK
};

static stock s_AegisMaxStrikes[AEGIS_CHEAT_COUNT] =
{
	2, // MONEY
	3, // HEALTH_SPOOF
	3, // ARMOUR_SPOOF
	1, // WEAPON
	3, // AMMO
	3, // RAPID_FIRE
	3, // SILENT_AIM
	4, // AIMBOT
	2, // DAMAGE_SPOOF
	2, // TELEPORT
	3, // AIRBREAK
	3, // SPEED_HACK
	1, // JETPACK
	2, // VEHICLE_REPAIR
	2, // VEHICLE_JACK
	2, // CAR_TROLL
	1, // TRAILER_TROLL
	2, // INVISIBLE
	2, // FAKE_KILL
	1, // DIALOG_SPOOF
	2, // PACKET_FLOOD
	1, // CRASHER
	1, // SPECTATE_HACK
	3, // WALLSHOT
	3, // NOCLIP
	3  // WATER_WALK
};

// ----------------------------------------------------------------------------
// Authoritative Player & Vehicle State
// ----------------------------------------------------------------------------

enum E_AEGIS_PLAYER
{
	bool:eAegisExempt,
	bool:eAegisSpectating,
	bool:eAegisControllable,
	bool:eAegisHasJetpack,
	bool:eAegisInModShop,
	bool:eAegisPendingKick,
	bool:eAegisQuarantined,

	eAegisCheatDisabledMask,
	eAegisMoney,
	eAegisActiveDialog,

	Float:eAegisPosX,
	Float:eAegisPosY,
	Float:eAegisPosZ,
	eAegisLastSyncTick,
	eAegisGraceUntil,

	// Weapon & shot state
	WEAPON:eAegisSpawnWep[3],
	eAegisSpawnAmmo[3],
	WEAPON:eAegisLastShotWep,
	eAegisLastShotTick,
	eAegisLastShotAmmo,
	eAegisFrozenAmmoCount,

	// Cached AimSync camera vectors (for Aimbot/ProAim cone check)
	Float:eAegisCamPosX,
	Float:eAegisCamPosY,
	Float:eAegisCamPosZ,
	Float:eAegisCamFrontX,
	Float:eAegisCamFrontY,
	Float:eAegisCamFrontZ,
	eAegisAimTick,

	// Vehicle entry authorization
	eAegisEnterVehId,
	eAegisEnterVehTick,
	eAegisAuthVehId,
	Float:eAegisLastFootX,
	Float:eAegisLastFootY,
	Float:eAegisLastFootZ,

	// Airbreak, Noclip, Water-Walk & Fake-Kill counters
	eAegisAirTicks,
	eAegisNoclipTicks,
	eAegisWaterWalkTicks,
	eAegisLastDeathTick,
	eAegisDeathBurst,

	// Sliding-window flood counters
	eAegisPktWinTick,
	eAegisPktCount,
	eAegisRpcWinTick,
	eAegisRpcCount
};

static stock s_AegisPlayer[MAX_PLAYERS][E_AEGIS_PLAYER];
static stock WEAPON:s_AegisWeapons[MAX_PLAYERS][13];
static stock s_AegisAmmo[MAX_PLAYERS][13];
static stock s_AegisStrikes[MAX_PLAYERS][AEGIS_CHEAT_COUNT];
static stock s_AegisLastStrikeTick[MAX_PLAYERS][AEGIS_CHEAT_COUNT];

// Authoritative vehicle state (1..MAX_VEHICLES)
static stock Float:s_AegisVehHealth[MAX_VEHICLES] = { 1000.0, ... };
static stock Float:s_AegisVehPosX[MAX_VEHICLES];
static stock Float:s_AegisVehPosY[MAX_VEHICLES];
static stock Float:s_AegisVehPosZ[MAX_VEHICLES];
static stock s_AegisVehGraceUntil[MAX_VEHICLES];
static stock bool:s_AegisColReady = false;

// ----------------------------------------------------------------------------
// Internal Helpers
// ----------------------------------------------------------------------------

static stock bool:Aegis_IsInvalidFloat(Float:v, Float:bound = AEGIS_WORLD_BOUND)
{
	return (v != v) || (v > bound) || (v < -bound);
}

static stock bool:Aegis_IsInvalidVec3(Float:x, Float:y, Float:z, Float:bound = AEGIS_WORLD_BOUND)
{
	return Aegis_IsInvalidFloat(x, bound) ||
	       Aegis_IsInvalidFloat(y, bound) ||
	       Aegis_IsInvalidFloat(z, bound);
}

static stock bool:Aegis_IsInvalidQuat(Float:q0, Float:q1, Float:q2, Float:q3)
{
	if (Aegis_IsInvalidFloat(q0, 2.0) || Aegis_IsInvalidFloat(q1, 2.0) ||
	    Aegis_IsInvalidFloat(q2, 2.0) || Aegis_IsInvalidFloat(q3, 2.0))
	{
		return true;
	}
	new Float:normSq = q0 * q0 + q1 * q1 + q2 * q2 + q3 * q3;
	if (normSq > 0.0001 && (normSq < 0.25 || normSq > 2.25))
	{
		return true;
	}
	return false;
}

static stock bool:Aegis_IsValidPlayer(playerid)
{
	return (playerid >= 0 && playerid < MAX_PLAYERS && IsPlayerConnected(playerid) && !IsPlayerNPC(playerid));
}

static stock bool:Aegis_IsCheckActive(playerid, AEGIS_CHEAT:cheat)
{
	new c = _:cheat;
	if (playerid < 0 || playerid >= MAX_PLAYERS || c < 0 || c >= AEGIS_CHEAT_COUNT)
	{
		return false;
	}
	return s_AegisEnabled[c] &&
	       !s_AegisPlayer[playerid][eAegisExempt] &&
	       !(s_AegisPlayer[playerid][eAegisCheatDisabledMask] & (1 << c));
}

static stock bool:Aegis_IsInGrace(playerid)
{
	return (GetTickCount() - s_AegisPlayer[playerid][eAegisGraceUntil]) < 0;
}

static stock Aegis_GrantGrace(playerid, ms = AEGIS_DEFAULT_GRACE_MS)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS)
	{
		return;
	}
	new target = GetTickCount() + ms;
	if ((target - s_AegisPlayer[playerid][eAegisGraceUntil]) > 0)
	{
		s_AegisPlayer[playerid][eAegisGraceUntil] = target;
	}
}

static stock bool:Aegis_IsAircraftModel(modelid)
{
	switch (modelid)
	{
		case 417, 425, 447, 460, 464, 465, 469, 476, 487, 488,
		     497, 501, 511, 512, 513, 519, 520, 548, 553, 563,
		     577, 592, 593:
			return true;
	}
	return false;
}

static stock bool:Aegis_IsWaterVehicleModel(modelid)
{
	switch (modelid)
	{
		case 417, 430, 446, 447, 452, 453, 454, 460, 472, 473,
		     484, 493, 539, 595:
			return true;
	}
	return false;
}

static stock bool:Aegis_CanUseColAndreas(playerid)
{
	if (!s_AegisColReady || GetPlayerInterior(playerid) != 0)
	{
		return false;
	}
	#if AEGIS_COL_WORLD_ZERO_ONLY
		if (GetPlayerVirtualWorld(playerid) != 0)
		{
			return false;
		}
	#endif
	return true;
}

static stock Aegis_InitSubsystems()
{
	s_AegisColReady = (CA_Init() != 0);
	if (!s_AegisColReady)
	{
		print("[omp_aegis] WARNING: CA_Init() returned 0 (missing ColAndreas.cadb?). 3D collision checks disabled.");
	}
	#if defined _INC_SKY
		SetMaxInvalidPacketsThreshold(AEGIS_SKY_INVALID_THRESHOLD);
		SetInvalidPacketTimeout(AEGIS_SKY_INVALID_TIMEOUT_MS);
		SetPacketRateLimit(AEGIS_SKY_RATE_LIMIT_MAX, AEGIS_SKY_RATE_LIMIT_WINDOW_MS);
		SetDisableSyncBugs(AEGIS_SKY_DISABLE_SYNC_BUGS);
		SetKnifeSync(AEGIS_SKY_ALLOW_KNIFE_SYNC);
	#endif
}

static stock bool:Aegis_IsBulletWeapon(WEAPON:weaponid)
{
	new w = _:weaponid;
	return (w >= 22 && w <= 34) || (w == 38);
}

static stock bool:Aegis_IsSwimOrFallAnim(animid)
{
	if ((animid >= 1538 && animid <= 1544) ||
	    (animid >= 958 && animid <= 979) ||
	    (animid >= 1130 && animid <= 1134) ||
	    animid == 1208)
	{
		return true;
	}
	return false;
}

static stock Aegis_SetQuarantineInternal(playerid, bool:toggle)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS)
	{
		return;
	}
	s_AegisPlayer[playerid][eAegisQuarantined] = toggle;
	#if defined _INC_SKY
		if (IsPlayerConnected(playerid))
		{
			FreezeSyncPacket(playerid, E_ALL_SYNC, toggle);
			SetKeySyncBlocked(playerid, toggle ? 1 : 0);
		}
	#endif
}

static stock bool:Aegis_CheckPacketRate(playerid)
{
	if (s_AegisPlayer[playerid][eAegisQuarantined])
	{
		return false;
	}
	if (!Aegis_IsCheckActive(playerid, AEGIS_CHEAT_PACKET_FLOOD))
	{
		return true;
	}
	new now = GetTickCount();
	if ((now - s_AegisPlayer[playerid][eAegisPktWinTick]) >= 1000)
	{
		s_AegisPlayer[playerid][eAegisPktWinTick] = now;
		s_AegisPlayer[playerid][eAegisPktCount] = 1;
		return true;
	}
	s_AegisPlayer[playerid][eAegisPktCount]++;
	if (s_AegisPlayer[playerid][eAegisPktCount] > AEGIS_MAX_PACKETS_PER_SEC)
	{
		new details[48];
		format(details, sizeof(details), "packets/s=%d", s_AegisPlayer[playerid][eAegisPktCount]);
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_PACKET_FLOOD, details);
		return false;
	}
	return true;
}

static stock bool:Aegis_CheckRpcRate(playerid, rpcid)
{
	if (s_AegisPlayer[playerid][eAegisQuarantined])
	{
		return false;
	}
	if (!Aegis_IsCheckActive(playerid, AEGIS_CHEAT_PACKET_FLOOD))
	{
		return true;
	}
	new now = GetTickCount();
	if ((now - s_AegisPlayer[playerid][eAegisRpcWinTick]) >= 1000)
	{
		s_AegisPlayer[playerid][eAegisRpcWinTick] = now;
		s_AegisPlayer[playerid][eAegisRpcCount] = 1;
		return true;
	}
	s_AegisPlayer[playerid][eAegisRpcCount]++;
	if (s_AegisPlayer[playerid][eAegisRpcCount] > AEGIS_MAX_RPCS_PER_SEC)
	{
		new details[48];
		format(details, sizeof(details), "rpc=%d rate/s=%d", rpcid, s_AegisPlayer[playerid][eAegisRpcCount]);
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_PACKET_FLOOD, details);
		return false;
	}
	return true;
}

static stock Aegis_SetServerWeapon(playerid, WEAPON:weaponid, ammo)
{
	new w = _:weaponid;
	if (w < 0 || w >= sizeof(s_AegisWeaponSlot))
	{
		return;
	}
	new slot = _:s_AegisWeaponSlot[w];
	if (slot < 0 || slot >= 13)
	{
		return;
	}
	if (s_AegisWeapons[playerid][slot] == weaponid)
	{
		s_AegisAmmo[playerid][slot] += ammo;
	}
	else
	{
		s_AegisWeapons[playerid][slot] = weaponid;
		s_AegisAmmo[playerid][slot] = ammo;
	}
	if (s_AegisAmmo[playerid][slot] < 0)
	{
		s_AegisAmmo[playerid][slot] = 0;
	}
}

static stock Aegis_ClearServerWeapons(playerid)
{
	for (new s = 0; s < 13; s++)
	{
		s_AegisWeapons[playerid][s] = WEAPON_FIST;
		s_AegisAmmo[playerid][s] = 0;
	}
}

static stock Aegis_GrantVehicleWeapon(playerid, modelid)
{
	switch (modelid)
	{
		case 596, 597, 598, 599:
			Aegis_SetServerWeapon(playerid, WEAPON_SHOTGUN, 5);
		case 457:
			Aegis_SetServerWeapon(playerid, WEAPON_GOLFCLUB, 1);
		default:
		{
			if (Aegis_IsAircraftModel(modelid))
			{
				Aegis_SetServerWeapon(playerid, WEAPON_PARACHUTE, 1);
			}
		}
	}
}

static stock Aegis_SyncPlayerPosCache(playerid)
{
	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);
	s_AegisPlayer[playerid][eAegisPosX] = x;
	s_AegisPlayer[playerid][eAegisPosY] = y;
	s_AegisPlayer[playerid][eAegisPosZ] = z;
	s_AegisPlayer[playerid][eAegisLastSyncTick] = GetTickCount();
}

static stock Aegis_RevertState(playerid, AEGIS_CHEAT:cheat)
{
	switch (cheat)
	{
		case AEGIS_CHEAT_MONEY:
		{
			ResetPlayerMoney(playerid);
			GivePlayerMoney(playerid, s_AegisPlayer[playerid][eAegisMoney]);
		}
		case AEGIS_CHEAT_WEAPON, AEGIS_CHEAT_AMMO:
		{
			ResetPlayerWeapons(playerid);
			for (new s = 1; s < 13; s++)
			{
				if (s_AegisWeapons[playerid][s] != WEAPON_FIST && s_AegisAmmo[playerid][s] > 0)
				{
					GivePlayerWeapon(playerid, s_AegisWeapons[playerid][s], s_AegisAmmo[playerid][s]);
				}
			}
		}
		case AEGIS_CHEAT_JETPACK:
		{
			new Float:x, Float:y, Float:z;
			GetPlayerPos(playerid, x, y, z);
			SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
			SetPlayerPos(playerid, x, y, z + 0.5);
			Aegis_GrantGrace(playerid, 1500);
		}
		case AEGIS_CHEAT_TELEPORT, AEGIS_CHEAT_AIRBREAK, AEGIS_CHEAT_SPEED_HACK, AEGIS_CHEAT_NOCLIP, AEGIS_CHEAT_WATER_WALK:
		{
			SetPlayerPos(
				playerid,
				s_AegisPlayer[playerid][eAegisPosX],
				s_AegisPlayer[playerid][eAegisPosY],
				s_AegisPlayer[playerid][eAegisPosZ]
			);
			Aegis_GrantGrace(playerid, 1500);
		}
		case AEGIS_CHEAT_VEHICLE_REPAIR:
		{
			new vid = GetPlayerVehicleID(playerid);
			if (vid > 0 && vid < MAX_VEHICLES && IsValidVehicle(vid))
			{
				SetVehicleHealth(vid, s_AegisVehHealth[vid]);
			}
		}
		case AEGIS_CHEAT_VEHICLE_JACK:
		{
			RemovePlayerFromVehicle(playerid);
			Aegis_GrantGrace(playerid, 1500);
		}
	}
}

static stock Aegis_ReportViolation(playerid, AEGIS_CHEAT:cheat, const details[])
{
	new c = _:cheat;
	if (c < 0 || c >= AEGIS_CHEAT_COUNT)
	{
		return 0;
	}
	if (!Aegis_IsCheckActive(playerid, cheat) || s_AegisPlayer[playerid][eAegisPendingKick])
	{
		return 0;
	}

	new now = GetTickCount();
	if (s_AegisStrikes[playerid][c] > 0 &&
	    (now - s_AegisLastStrikeTick[playerid][c]) > AEGIS_STRIKE_DECAY_MS)
	{
		s_AegisStrikes[playerid][c] = 0;
	}

	s_AegisStrikes[playerid][c]++;
	s_AegisLastStrikeTick[playerid][c] = now;

	new strikes = s_AegisStrikes[playerid][c];
	new maxStrikes = s_AegisMaxStrikes[c];
	new allowAction = 1;

	if (funcidx("OnAegisCheatDetected") != -1)
	{
		allowAction = CallLocalFunction("OnAegisCheatDetected", "iiiis", playerid, c, strikes, maxStrikes, details);
	}

	if (!allowAction)
	{
		return 1;
	}

	new AEGIS_ACTION:action = s_AegisAction[c];
	if (action == AEGIS_ACTION_REVERT)
	{
		Aegis_RevertState(playerid, cheat);
	}
	else if (strikes >= maxStrikes)
	{
		if (action == AEGIS_ACTION_KICK || action == AEGIS_ACTION_BAN)
		{
			// Instantly quarantine sync (Pawn.RakNet + SKY FreezeSyncPacket) before deferred kick/ban
			Aegis_SetQuarantineInternal(playerid, true);
			s_AegisPlayer[playerid][eAegisPendingKick] = true;
			SetTimerEx("Aegis_DeferredAction", AEGIS_KICK_DELAY_MS, false, "iii", playerid, _:action, c);
		}
	}
	else if (action == AEGIS_ACTION_KICK || action == AEGIS_ACTION_BAN)
	{
		Aegis_RevertState(playerid, cheat);
	}
	return 1;
}

public Aegis_DeferredAction(playerid, action, cheat)
{
	if (!IsPlayerConnected(playerid))
	{
		return 0;
	}

	new AEGIS_ACTION:act = AEGIS_ACTION:action;
	if (act == AEGIS_ACTION_BAN)
	{
		new reason[64];
		if (cheat >= 0 && cheat < AEGIS_CHEAT_COUNT)
		{
			format(reason, sizeof(reason), "[Aegis] %s", s_AegisCheatName[cheat]);
		}
		else
		{
			format(reason, sizeof(reason), "[Aegis] Cheat Detected");
		}
		BanEx(playerid, reason);
	}
	else if (act == AEGIS_ACTION_KICK)
	{
		Kick(playerid);
	}
	return 1;
}

// ----------------------------------------------------------------------------
// Public Configuration & Inspection API
// ----------------------------------------------------------------------------

stock Aegis_SetCheatEnabled(AEGIS_CHEAT:cheat, bool:enabled)
{
	new c = _:cheat;
	if (c < 0 || c >= AEGIS_CHEAT_COUNT)
	{
		return 0;
	}
	s_AegisEnabled[c] = enabled;
	return 1;
}

stock bool:Aegis_IsCheatEnabled(AEGIS_CHEAT:cheat)
{
	new c = _:cheat;
	if (c < 0 || c >= AEGIS_CHEAT_COUNT)
	{
		return false;
	}
	return s_AegisEnabled[c];
}

stock Aegis_SetPlayerCheatEnabled(playerid, AEGIS_CHEAT:cheat, bool:enabled)
{
	new c = _:cheat;
	if (playerid < 0 || playerid >= MAX_PLAYERS || c < 0 || c >= AEGIS_CHEAT_COUNT)
	{
		return 0;
	}
	if (enabled)
	{
		s_AegisPlayer[playerid][eAegisCheatDisabledMask] &= ~(1 << c);
	}
	else
	{
		s_AegisPlayer[playerid][eAegisCheatDisabledMask] |= (1 << c);
	}
	return 1;
}

stock bool:Aegis_IsPlayerCheatEnabled(playerid, AEGIS_CHEAT:cheat)
{
	return Aegis_IsCheckActive(playerid, cheat);
}

stock Aegis_ResetPlayerCheatToggles(playerid)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS)
	{
		return 0;
	}
	s_AegisPlayer[playerid][eAegisCheatDisabledMask] = 0;
	return 1;
}

stock Aegis_SetCheatAction(AEGIS_CHEAT:cheat, AEGIS_ACTION:action)
{
	new c = _:cheat;
	if (c < 0 || c >= AEGIS_CHEAT_COUNT)
	{
		return 0;
	}
	s_AegisAction[c] = action;
	return 1;
}

stock AEGIS_ACTION:Aegis_GetCheatAction(AEGIS_CHEAT:cheat)
{
	new c = _:cheat;
	if (c < 0 || c >= AEGIS_CHEAT_COUNT)
	{
		return AEGIS_ACTION_NONE;
	}
	return s_AegisAction[c];
}

stock Aegis_SetCheatMaxStrikes(AEGIS_CHEAT:cheat, strikes)
{
	new c = _:cheat;
	if (c < 0 || c >= AEGIS_CHEAT_COUNT || strikes < 1)
	{
		return 0;
	}
	s_AegisMaxStrikes[c] = strikes;
	return 1;
}

stock Aegis_GetCheatMaxStrikes(AEGIS_CHEAT:cheat)
{
	new c = _:cheat;
	if (c < 0 || c >= AEGIS_CHEAT_COUNT)
	{
		return 0;
	}
	return s_AegisMaxStrikes[c];
}

stock Aegis_SetPlayerExempt(playerid, bool:exempt)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS)
	{
		return 0;
	}
	s_AegisPlayer[playerid][eAegisExempt] = exempt;
	return 1;
}

stock bool:Aegis_IsPlayerExempt(playerid)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS)
	{
		return false;
	}
	return s_AegisPlayer[playerid][eAegisExempt];
}

stock Aegis_QuarantinePlayer(playerid, bool:toggle)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS)
	{
		return 0;
	}
	Aegis_SetQuarantineInternal(playerid, toggle);
	return 1;
}

stock bool:Aegis_IsPlayerQuarantined(playerid)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS)
	{
		return false;
	}
	return s_AegisPlayer[playerid][eAegisQuarantined];
}

stock bool:Aegis_IsSkyActive()
{
	#if defined _INC_SKY
		return true;
	#else
		return false;
	#endif
}

stock bool:Aegis_IsColAndreasReady()
{
	return s_AegisColReady;
}

stock Aegis_ConfigureSky(invalidThreshold, invalidTimeoutMs, rateMax, rateWindowMs, bool:disableSyncBugs = true, bool:allowKnifeSync = false)
{
	#if defined _INC_SKY
		SetMaxInvalidPacketsThreshold(invalidThreshold);
		SetInvalidPacketTimeout(invalidTimeoutMs);
		SetPacketRateLimit(rateMax, rateWindowMs);
		SetDisableSyncBugs(disableSyncBugs ? 1 : 0);
		SetKnifeSync(allowKnifeSync ? 1 : 0);
		return 1;
	#else
		#pragma unused invalidThreshold, invalidTimeoutMs, rateMax, rateWindowMs, disableSyncBugs, allowKnifeSync
		return 0;
	#endif
}

stock Aegis_SetPlayerGrace(playerid, ms)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS || ms < 0)
	{
		return 0;
	}
	Aegis_GrantGrace(playerid, ms);
	return 1;
}

stock Aegis_GetPlayerStrikes(playerid, AEGIS_CHEAT:cheat)
{
	new c = _:cheat;
	if (playerid < 0 || playerid >= MAX_PLAYERS || c < 0 || c >= AEGIS_CHEAT_COUNT)
	{
		return 0;
	}
	return s_AegisStrikes[playerid][c];
}

stock Aegis_ResetPlayerStrikes(playerid)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS)
	{
		return 0;
	}
	for (new i = 0; i < AEGIS_CHEAT_COUNT; i++)
	{
		s_AegisStrikes[playerid][i] = 0;
		s_AegisLastStrikeTick[playerid][i] = 0;
	}
	return 1;
}

stock Aegis_GetCheatName(AEGIS_CHEAT:cheat, output[], size = sizeof(output))
{
	new c = _:cheat;
	if (c < 0 || c >= AEGIS_CHEAT_COUNT)
	{
		output[0] = EOS;
		return 0;
	}
	format(output, size, "%s", s_AegisCheatName[c]);
	return 1;
}

stock Aegis_GetPlayerMoney(playerid)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS)
	{
		return 0;
	}
	return s_AegisPlayer[playerid][eAegisMoney];
}

stock Aegis_SetCbugAllowed(bool:allowed, playerid = INVALID_PLAYER_ID)
{
	SetCbugAllowed(allowed, playerid);
	return 1;
}

stock Aegis_ResetPlayer(playerid)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS)
	{
		return 0;
	}
	Aegis_SetQuarantineInternal(playerid, false);
	static const empty[E_AEGIS_PLAYER];
	s_AegisPlayer[playerid] = empty;
	s_AegisPlayer[playerid][eAegisControllable] = true;
	s_AegisPlayer[playerid][eAegisActiveDialog] = -1;
	s_AegisPlayer[playerid][eAegisEnterVehId] = INVALID_VEHICLE_ID;
	s_AegisPlayer[playerid][eAegisAuthVehId] = INVALID_VEHICLE_ID;
	Aegis_ClearServerWeapons(playerid);
	Aegis_ResetPlayerStrikes(playerid);
	return 1;
}

// ----------------------------------------------------------------------------
// Layer 1: Deep Pawn.RakNet Pre-Engine Packet & RPC Firewall
// (10 Sync Packet Handlers + 9 RPC Handlers - zero collision @aegis namespace)
// ----------------------------------------------------------------------------

#define AEGIS_IPACKET(%0,%1,%2) PR_Handler<PR_INCOMING_PACKET,ip>:%0@aegis(%1,%2)
#define AEGIS_IRPC(%0,%1,%2)    PR_Handler<PR_INCOMING_RPC,ir>:%0@aegis(%1,%2)
#define AEGIS_ORPC(%0,%1,%2)    PR_Handler<PR_OUTGOING_RPC,or>:%0@aegis(%1,%2)

// 1. ID_PLAYER_SYNC (207)
AEGIS_IPACKET(207, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (!Aegis_CheckPacketRate(playerid))
	{
		return 0;
	}

	new data[PR_OnFootSync];
	BS_IgnoreBits(bs, 8);
	BS_ReadOnFootSync(bs, data);
	BS_ResetReadPointer(bs);

	if (s_AegisPlayer[playerid][eAegisExempt])
	{
		return 1;
	}

	if (Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_position])) ||
	    Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_velocity]), 150.0) ||
	    Aegis_IsInvalidQuat(PR_EXPAND_ARR4(data[PR_quaternion])) ||
	    data[PR_weaponId] < 0 || data[PR_weaponId] > 46)
	{
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "malformed OnFootSync");
		return 0;
	}

	new surfId = data[PR_surfingVehicleId];
	if (surfId != 0)
	{
		if (Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_surfingOffsets]), 50.0))
		{
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "surf offset crasher");
			return 0;
		}
		if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_INVISIBLE) &&
		    surfId > 0 && surfId < MAX_VEHICLES &&
		    !IsValidVehicle(surfId))
		{
			new details[48];
			format(details, sizeof(details), "invalid surfVeh=%d", surfId);
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_INVISIBLE, details);
			return 0;
		}
	}

	if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_JETPACK) &&
	    data[PR_specialAction] == _:SPECIAL_ACTION_USEJETPACK &&
	    !s_AegisPlayer[playerid][eAegisHasJetpack] &&
	    !Aegis_IsInGrace(playerid))
	{
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_JETPACK, "packet jetpack spoof");
		return 0;
	}

	if (WC_IsPlayerSpawned(playerid) && !IsPlayerDying(playerid) && !Aegis_IsInGrace(playerid))
	{
		if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_ARMOUR_SPOOF))
		{
			new Float:srvArm = WC_GetPlayerArmour(playerid);
			if (float(data[PR_armour]) > srvArm + 15.0 && data[PR_armour] <= 100)
			{
				new details[64];
				format(details, sizeof(details), "pktArmour=%d wcArmour=%.1f", data[PR_armour], srvArm);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_ARMOUR_SPOOF, details);
			}
		}
	}

	return 1;
}

// 2. ID_VEHICLE_SYNC (200)
AEGIS_IPACKET(200, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (!Aegis_CheckPacketRate(playerid))
	{
		return 0;
	}

	new data[PR_InCarSync];
	BS_IgnoreBits(bs, 8);
	BS_ReadInCarSync(bs, data);
	BS_ResetReadPointer(bs);

	if (s_AegisPlayer[playerid][eAegisExempt])
	{
		return 1;
	}

	if (Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_position])) ||
	    Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_velocity]), 150.0) ||
	    Aegis_IsInvalidQuat(PR_EXPAND_ARR4(data[PR_quaternion])) ||
	    Aegis_IsInvalidFloat(data[PR_vehicleHealth], 10000.0) ||
	    Aegis_IsInvalidFloat(data[PR_trainSpeed], 250.0) ||
	    data[PR_weaponId] < 0 || data[PR_weaponId] > 46 ||
	    data[PR_vehicleId] <= 0 || data[PR_vehicleId] >= MAX_VEHICLES ||
	    !IsValidVehicle(data[PR_vehicleId]))
	{
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "malformed InCarSync");
		return 0;
	}

	if (data[PR_trailerId] != 0 &&
	    (data[PR_trailerId] == data[PR_vehicleId] || data[PR_trailerId] >= MAX_VEHICLES || !IsValidVehicle(data[PR_trailerId])))
	{
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "invalid trailerId");
		return 0;
	}

	return 1;
}

// 3. ID_PASSENGER_SYNC (211)
AEGIS_IPACKET(211, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (!Aegis_CheckPacketRate(playerid))
	{
		return 0;
	}

	new data[PR_PassengerSync];
	BS_IgnoreBits(bs, 8);
	BS_ReadPassengerSync(bs, data);
	BS_ResetReadPointer(bs);

	if (s_AegisPlayer[playerid][eAegisExempt])
	{
		return 1;
	}

	if (Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_position])) ||
	    data[PR_seatId] < 0 || data[PR_seatId] > 8 ||
	    data[PR_weaponId] < 0 || data[PR_weaponId] > 46 ||
	    data[PR_vehicleId] <= 0 || data[PR_vehicleId] >= MAX_VEHICLES ||
	    !IsValidVehicle(data[PR_vehicleId]))
	{
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "malformed PassengerSync");
		return 0;
	}

	return 1;
}

// 4. ID_UNOCCUPIED_SYNC (209)
AEGIS_IPACKET(209, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (!Aegis_CheckPacketRate(playerid))
	{
		return 0;
	}

	new data[PR_UnoccupiedSync];
	BS_IgnoreBits(bs, 8);
	BS_ReadUnoccupiedSync(bs, data);
	BS_ResetReadPointer(bs);

	if (s_AegisPlayer[playerid][eAegisExempt])
	{
		return 1;
	}

	new vid = data[PR_vehicleId];
	if (vid <= 0 || vid >= MAX_VEHICLES || !IsValidVehicle(vid) ||
	    Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_position])) ||
	    Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_velocity]), 100.0) ||
	    Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_angularVelocity]), 50.0) ||
	    Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_roll]), 5.0) ||
	    Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_direction]), 5.0))
	{
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "malformed UnoccupiedSync");
		return 0;
	}

	new bool:vehInGrace = (GetTickCount() - s_AegisVehGraceUntil[vid]) < 0;
	if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_CAR_TROLL) && !vehInGrace && !Aegis_IsInGrace(playerid))
	{
		new Float:velMag = VectorSize(data[PR_velocity][0], data[PR_velocity][1], data[PR_velocity][2]);
		new Float:angMag = VectorSize(data[PR_angularVelocity][0], data[PR_angularVelocity][1], data[PR_angularVelocity][2]);
		if (velMag > AEGIS_CAR_TROLL_MAX_VEL || angMag > AEGIS_CAR_TROLL_MAX_ANGVEL)
		{
			new details[64];
			format(details, sizeof(details), "pkt veh=%d vel=%.2f ang=%.2f", vid, velMag, angMag);
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_CAR_TROLL, details);
			return 0;
		}
	}

	return 1;
}

// 5. ID_TRAILER_SYNC (210) - Blocks Trailer Crasher / Slap / Magnet
AEGIS_IPACKET(210, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (!Aegis_CheckPacketRate(playerid))
	{
		return 0;
	}

	new data[PR_TrailerSync];
	BS_IgnoreBits(bs, 8);
	BS_ReadTrailerSync(bs, data);
	BS_ResetReadPointer(bs);

	if (s_AegisPlayer[playerid][eAegisExempt])
	{
		return 1;
	}

	new tid = data[PR_trailerId];
	if (tid <= 0 || tid >= MAX_VEHICLES || !IsValidVehicle(tid) ||
	    Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_position])) ||
	    Aegis_IsInvalidQuat(PR_EXPAND_ARR4(data[PR_quaternion])) ||
	    Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_velocity]), 100.0) ||
	    Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_angularVelocity]), 50.0))
	{
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "malformed TrailerSync");
		return 0;
	}

	if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_TRAILER_TROLL) && !Aegis_IsInGrace(playerid))
	{
		new Float:velMag = VectorSize(data[PR_velocity][0], data[PR_velocity][1], data[PR_velocity][2]);
		new Float:angMag = VectorSize(data[PR_angularVelocity][0], data[PR_angularVelocity][1], data[PR_angularVelocity][2]);
		if (velMag > AEGIS_VEH_MAX_SPEED || angMag > AEGIS_CAR_TROLL_MAX_ANGVEL)
		{
			new details[64];
			format(details, sizeof(details), "trailer=%d vel=%.2f ang=%.2f", tid, velMag, angMag);
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_TRAILER_TROLL, details);
			return 0;
		}
	}

	return 1;
}

// 6. ID_AIM_SYNC (203)
AEGIS_IPACKET(203, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (s_AegisPlayer[playerid][eAegisQuarantined])
	{
		return 0;
	}

	new data[PR_AimSync];
	BS_IgnoreBits(bs, 8);
	BS_ReadAimSync(bs, data);
	BS_ResetReadPointer(bs);

	if (!s_AegisPlayer[playerid][eAegisExempt])
	{
		if (Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_camPos])) ||
		    Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_camFrontVec]), 2.5) ||
		    Aegis_IsInvalidFloat(data[PR_aimZ], 5.0))
		{
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "malformed AimSync");
			return 0;
		}
	}

	s_AegisPlayer[playerid][eAegisCamPosX] = data[PR_camPos][0];
	s_AegisPlayer[playerid][eAegisCamPosY] = data[PR_camPos][1];
	s_AegisPlayer[playerid][eAegisCamPosZ] = data[PR_camPos][2];
	s_AegisPlayer[playerid][eAegisCamFrontX] = data[PR_camFrontVec][0];
	s_AegisPlayer[playerid][eAegisCamFrontY] = data[PR_camFrontVec][1];
	s_AegisPlayer[playerid][eAegisCamFrontZ] = data[PR_camFrontVec][2];
	s_AegisPlayer[playerid][eAegisAimTick] = GetTickCount();
	return 1;
}

// 7. ID_BULLET_SYNC (206)
AEGIS_IPACKET(206, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (s_AegisPlayer[playerid][eAegisQuarantined])
	{
		return 0;
	}

	new data[PR_BulletSync];
	BS_IgnoreBits(bs, 8);
	BS_ReadBulletSync(bs, data);
	BS_ResetReadPointer(bs);

	if (s_AegisPlayer[playerid][eAegisExempt])
	{
		return 1;
	}

	if (Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_origin])) ||
	    Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_hitPos])) ||
	    Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_offsets]), 500.0) ||
	    data[PR_hitType] < 0 || data[PR_hitType] > 4 ||
	    !Aegis_IsBulletWeapon(WEAPON:data[PR_weaponId]) ||
	    (data[PR_hitType] == _:BULLET_HIT_TYPE_PLAYER && data[PR_hitId] == playerid))
	{
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "malformed BulletSync");
		return 0;
	}

	if (WC_IsPlayerSpawned(playerid) && !Aegis_IsInGrace(playerid) && GetPlayerPing(playerid) <= AEGIS_MAX_PING)
	{
		new Float:px, Float:py, Float:pz;
		GetPlayerPos(playerid, px, py, pz);
		new Float:origDist = VectorSize(data[PR_origin][0] - px, data[PR_origin][1] - py, data[PR_origin][2] - pz);
		if (origDist > 15.0)
		{
			new details[64];
			format(details, sizeof(details), "bulletOriginDist=%.1f", origDist);
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_SILENT_AIM, details);
			return 0;
		}
	}

	return 1;
}

// 8. ID_WEAPONS_UPDATE (204) - Inspects ALL 13 Weapon Slots at Packet Level!
AEGIS_IPACKET(204, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (s_AegisPlayer[playerid][eAegisQuarantined])
	{
		return 0;
	}

	new data[PR_WeaponsUpdate];
	BS_IgnoreBits(bs, 8);
	BS_ReadWeaponsUpdate(bs, data);
	BS_ResetReadPointer(bs);

	if (s_AegisPlayer[playerid][eAegisExempt] || !WC_IsPlayerSpawned(playerid) || Aegis_IsInGrace(playerid))
	{
		return 1;
	}

	new details[80];
	for (new s = 0; s < PR_MAX_WEAPON_SLOTS; s++)
	{
		if (!data[PR_slotUpdated][s])
		{
			continue;
		}

		new wep = data[PR_slotWeaponId][s];
		new ammo = data[PR_slotWeaponAmmo][s];

		if (wep < 0 || wep > 46)
		{
			format(details, sizeof(details), "pkt slot=%d invalidWep=%d", s, wep);
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, details);
			return 0;
		}

		if (wep > 0)
		{
			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_WEAPON) && s_AegisWeapons[playerid][s] != WEAPON:wep)
			{
				format(details, sizeof(details), "pkt slot=%d wep=%d expected=%d", s, wep, _:s_AegisWeapons[playerid][s]);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_WEAPON, details);
				return 0;
			}
			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_AMMO) && Aegis_IsBulletWeapon(WEAPON:wep) && ammo <= 32767)
			{
				if (ammo > s_AegisAmmo[playerid][s] + 1)
				{
					format(details, sizeof(details), "pkt slot=%d wep=%d ammo=%d srv=%d", s, wep, ammo, s_AegisAmmo[playerid][s]);
					Aegis_ReportViolation(playerid, AEGIS_CHEAT_AMMO, details);
					return 0;
				}
			}
		}
	}

	return 1;
}

// 9. ID_STATS_UPDATE (205) - Instant Packet-Level Money Check
AEGIS_IPACKET(205, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (s_AegisPlayer[playerid][eAegisQuarantined])
	{
		return 0;
	}

	new data[PR_StatsUpdate];
	BS_IgnoreBits(bs, 8);
	BS_ReadStatsUpdate(bs, data);
	BS_ResetReadPointer(bs);

	if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_MONEY) &&
	    !s_AegisPlayer[playerid][eAegisExempt] &&
	    WC_IsPlayerSpawned(playerid) &&
	    !Aegis_IsInGrace(playerid))
	{
		if (data[PR_money] > s_AegisPlayer[playerid][eAegisMoney])
		{
			new details[64];
			format(details, sizeof(details), "pktMoney=%d server=%d", data[PR_money], s_AegisPlayer[playerid][eAegisMoney]);
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_MONEY, details);
			return 0;
		}
	}

	return 1;
}

// 10. ID_SPECTATOR_SYNC (212)
AEGIS_IPACKET(212, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (s_AegisPlayer[playerid][eAegisQuarantined])
	{
		return 0;
	}

	new data[PR_SpectatingSync];
	BS_IgnoreBits(bs, 8);
	BS_ReadSpectatingSync(bs, data);
	BS_ResetReadPointer(bs);

	if (s_AegisPlayer[playerid][eAegisExempt])
	{
		return 1;
	}

	if (Aegis_IsInvalidVec3(PR_EXPAND_ARR3(data[PR_position])))
	{
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "malformed SpectatorSync");
		return 0;
	}

	if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_SPECTATE_HACK) &&
	    !s_AegisPlayer[playerid][eAegisSpectating] &&
	    WC_IsPlayerSpawned(playerid) &&
	    !Aegis_IsInGrace(playerid))
	{
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_SPECTATE_HACK, "unauthorized SpectatorSync");
		return 0;
	}

	return 1;
}

// RPC 61 (Outgoing): Track authoritative ShowPlayerDialog ID
AEGIS_ORPC(61, playerid, BitStream:bs)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		new dialogId;
		BS_ReadInt16(bs, dialogId);
		BS_ResetReadPointer(bs);
		s_AegisPlayer[playerid][eAegisActiveDialog] = dialogId;
	}
	return 1;
}

// RPC 62 (Incoming): Block spoofed DialogResponse before OnDialogResponse
AEGIS_IRPC(62, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (!Aegis_CheckRpcRate(playerid, 62))
	{
		return 0;
	}

	new dialogId;
	BS_ReadInt16(bs, dialogId);
	BS_ResetReadPointer(bs);

	new expected = s_AegisPlayer[playerid][eAegisActiveDialog];
	s_AegisPlayer[playerid][eAegisActiveDialog] = -1;

	if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_DIALOG_SPOOF) && !s_AegisPlayer[playerid][eAegisExempt])
	{
		if (expected == -1 || dialogId != expected)
		{
			new details[64];
			format(details, sizeof(details), "sent=%d expected=%d", dialogId, expected);
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_DIALOG_SPOOF, details);
			return 0;
		}
	}
	return 1;
}

// RPC 26 (Incoming): EnterVehicle Firewall (anti remote-jack & vehicle enter crasher)
AEGIS_IRPC(26, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (!Aegis_CheckRpcRate(playerid, 26))
	{
		return 0;
	}

	new vehicleId, isPassenger;
	BS_ReadValue(bs, PR_UINT16, vehicleId, PR_UINT8, isPassenger);
	BS_ResetReadPointer(bs);

	if (!s_AegisPlayer[playerid][eAegisExempt])
	{
		if (vehicleId <= 0 || vehicleId >= MAX_VEHICLES || !IsValidVehicle(vehicleId))
		{
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "invalid EnterVehicle RPC");
			return 0;
		}

		if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_VEHICLE_JACK) && WC_IsPlayerSpawned(playerid) && !Aegis_IsInGrace(playerid))
		{
			new Float:px, Float:py, Float:pz, Float:vx, Float:vy, Float:vz;
			GetPlayerPos(playerid, px, py, pz);
			GetVehiclePos(vehicleId, vx, vy, vz);
			new Float:dist = VectorSize(vx - px, vy - py, vz - pz);
			if (dist > 30.0)
			{
				new details[64];
				format(details, sizeof(details), "rpcEnter veh=%d dist=%.1f", vehicleId, dist);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_VEHICLE_JACK, details);
				return 0;
			}
		}
	}
	return 1;
}

// RPC 154 (Incoming): ExitVehicle Firewall
AEGIS_IRPC(154, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (!Aegis_CheckRpcRate(playerid, 154))
	{
		return 0;
	}

	new vehicleId;
	BS_ReadUint16(bs, vehicleId);
	BS_ResetReadPointer(bs);

	if (!s_AegisPlayer[playerid][eAegisExempt] &&
	    (vehicleId <= 0 || vehicleId >= MAX_VEHICLES || !IsValidVehicle(vehicleId)))
	{
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "invalid ExitVehicle RPC");
		return 0;
	}
	return 1;
}

// RPC 53 (Incoming): Death RPC Firewall (drops Fake-Kill Flood before OnPlayerDeath!)
AEGIS_IRPC(53, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (!Aegis_CheckRpcRate(playerid, 53))
	{
		return 0;
	}

	new reason, killerId;
	BS_ReadValue(bs, PR_UINT8, reason, PR_UINT16, killerId);
	BS_ResetReadPointer(bs);

	if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_FAKE_KILL) && !s_AegisPlayer[playerid][eAegisExempt])
	{
		new now = GetTickCount();
		if (s_AegisPlayer[playerid][eAegisLastDeathTick] != 0 &&
		    (now - s_AegisPlayer[playerid][eAegisLastDeathTick]) < AEGIS_FAKE_KILL_WINDOW_MS)
		{
			s_AegisPlayer[playerid][eAegisDeathBurst]++;
			if (s_AegisPlayer[playerid][eAegisDeathBurst] >= 2)
			{
				new details[64];
				format(details, sizeof(details), "rpcDeath dt=%dms reason=%d killer=%d", now - s_AegisPlayer[playerid][eAegisLastDeathTick], reason, killerId);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_FAKE_KILL, details);
				return 0; // Block fake kill from reaching killfeed/gamemode
			}
		}
		else
		{
			s_AegisPlayer[playerid][eAegisDeathBurst] = 0;
		}
		s_AegisPlayer[playerid][eAegisLastDeathTick] = now;
	}
	return 1;
}

// RPC 106 (Incoming): DamageVehicle Firewall (blocks remote tyre/door/bumper troll)
AEGIS_IRPC(106, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (!Aegis_CheckRpcRate(playerid, 106))
	{
		return 0;
	}

	new vehicleId;
	BS_ReadUint16(bs, vehicleId);
	BS_ResetReadPointer(bs);

	if (!s_AegisPlayer[playerid][eAegisExempt])
	{
		if (vehicleId <= 0 || vehicleId >= MAX_VEHICLES || !IsValidVehicle(vehicleId))
		{
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "invalid DamageVehicle RPC");
			return 0;
		}

		if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_CAR_TROLL) &&
		    GetPlayerVehicleID(playerid) != vehicleId &&
		    !Aegis_IsInGrace(playerid))
		{
			new Float:px, Float:py, Float:pz, Float:vx, Float:vy, Float:vz;
			GetPlayerPos(playerid, px, py, pz);
			GetVehiclePos(vehicleId, vx, vy, vz);
			if (VectorSize(vx - px, vy - py, vz - pz) > 120.0)
			{
				new details[64];
				format(details, sizeof(details), "remoteDamageVeh=%d", vehicleId);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_CAR_TROLL, details);
				return 0;
			}
		}
	}
	return 1;
}

// RPC 96 (Incoming): SCM Vehicle Tuning Crasher Firewall
AEGIS_IRPC(96, playerid, BitStream:bs)
{
	if (!Aegis_IsValidPlayer(playerid))
	{
		return 1;
	}
	if (!Aegis_CheckRpcRate(playerid, 96))
	{
		return 0;
	}

	new vehicleId, eventType, param1, param2;
	BS_ReadValue(bs, PR_INT32, vehicleId, PR_INT32, eventType, PR_INT32, param1, PR_INT32, param2);
	BS_ResetReadPointer(bs);

	if (!s_AegisPlayer[playerid][eAegisExempt])
	{
		if (vehicleId <= 0 || vehicleId >= MAX_VEHICLES || !IsValidVehicle(vehicleId) ||
		    eventType < 1 || eventType > 4 ||
		    (eventType == 2 && (param1 < 1000 || param1 > 1193)) ||
		    (eventType == 1 && (param1 < 0 || param1 > 3)))
		{
			new details[64];
			format(details, sizeof(details), "scm veh=%d type=%d p1=%d", vehicleId, eventType, param1);
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, details);
			return 0;
		}
	}
	return 1;
}

// RPC 131 / 128 / 129 / 23 (Incoming): Flood Protection
AEGIS_IRPC(131, playerid, BitStream:bs)
{
	#pragma unused bs
	return (Aegis_IsValidPlayer(playerid) && !Aegis_CheckRpcRate(playerid, 131)) ? 0 : 1;
}

AEGIS_IRPC(128, playerid, BitStream:bs)
{
	#pragma unused bs
	return (Aegis_IsValidPlayer(playerid) && !Aegis_CheckRpcRate(playerid, 128)) ? 0 : 1;
}

AEGIS_IRPC(129, playerid, BitStream:bs)
{
	#pragma unused bs
	return (Aegis_IsValidPlayer(playerid) && !Aegis_CheckRpcRate(playerid, 129)) ? 0 : 1;
}

AEGIS_IRPC(23, playerid, BitStream:bs)
{
	#pragma unused bs
	return (Aegis_IsValidPlayer(playerid) && !Aegis_CheckRpcRate(playerid, 23)) ? 0 : 1;
}

// ----------------------------------------------------------------------------
// Layer 2: Mandatory samp-weapon-config Combat Anti-Cheat Integration
// ----------------------------------------------------------------------------

public OnRejectedHit(playerid, hit[E_REJECTED_HIT])
{
	if (Aegis_IsValidPlayer(playerid) && !s_AegisPlayer[playerid][eAegisExempt])
	{
		new reason = hit[e_Reason];
		new details[96];

		switch (reason)
		{
			case HIT_INVALID_WEAPON:
			{
				format(details, sizeof(details), "wc: invalid weapon=%d", _:hit[e_Weapon]);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_WEAPON, details);
			}
			case SHOOTING_RATE_TOO_FAST, SHOOTING_RATE_TOO_FAST_MULTIPLE,
			     HIT_RATE_TOO_FAST, HIT_RATE_TOO_FAST_MULTIPLE:
			{
				format(details, sizeof(details), "wc: rate=%d wep=%d", hit[e_Info1], _:hit[e_Weapon]);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_RAPID_FIRE, details);
			}
			case HIT_TOO_FAR_FROM_SHOT, HIT_OUT_OF_RANGE, HIT_TOO_FAR_FROM_ORIGIN,
			     HIT_MULTIPLE_PLAYERS, HIT_MULTIPLE_PLAYERS_SHOTGUN, HIT_UNSTREAMED:
			{
				format(details, sizeof(details), "wc: reason=%d wep=%d", reason, _:hit[e_Weapon]);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_SILENT_AIM, details);
			}
			case HIT_INVALID_DAMAGE, HIT_INVALID_HITTYPE, HIT_DISCONNECTED,
			     HIT_INVALID_VEHICLE, HIT_NOT_SPAWNED, HIT_LAST_SHOT_INVALID:
			{
				format(details, sizeof(details), "wc: spoof reason=%d wep=%d", reason, _:hit[e_Weapon]);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_DAMAGE_SPOOF, details);
			}
		}
	}

	#if defined Aegis_OnRejectedHit
		return Aegis_OnRejectedHit(playerid, hit);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnRejectedHit
	#undef OnRejectedHit
#else
	#define _ALS_OnRejectedHit
#endif
#define OnRejectedHit Aegis_OnRejectedHit
#if defined Aegis_OnRejectedHit
	forward Aegis_OnRejectedHit(playerid, hit[E_REJECTED_HIT]);
#endif

public OnInvalidWeaponDamage(playerid, damagedid, Float:amount, WEAPON:weaponid, bodypart, error, bool:given)
{
	if (given && Aegis_IsValidPlayer(playerid) && !s_AegisPlayer[playerid][eAegisExempt])
	{
		if (error == WC_INVALID_DAMAGE || error == WC_INVALID_DISTANCE || error == WC_NO_DAMAGED)
		{
			new details[80];
			format(details, sizeof(details), "wc: err=%d amt=%.1f wep=%d", error, amount, _:weaponid);
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_DAMAGE_SPOOF, details);
		}
	}

	#if defined Aegis_OnInvalidWeaponDamage
		return Aegis_OnInvalidWeaponDamage(playerid, damagedid, amount, weaponid, bodypart, error, given);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnInvalidWeaponDamage
	#undef OnInvalidWeaponDamage
#else
	#define _ALS_OnInvalidWeaponDamage
#endif
#define OnInvalidWeaponDamage Aegis_OnInvalidWeaponDamage
#if defined Aegis_OnInvalidWeaponDamage
	forward Aegis_OnInvalidWeaponDamage(playerid, damagedid, Float:amount, WEAPON:weaponid, bodypart, error, bool:given);
#endif

// ----------------------------------------------------------------------------
// Layer 3: Authoritative State & Physics Pipeline (OnPlayerUpdate Tick)
// ----------------------------------------------------------------------------

static stock Aegis_RunPeriodicChecks(playerid)
{
	if (s_AegisPlayer[playerid][eAegisQuarantined])
	{
		return 0;
	}
	if (!WC_IsPlayerSpawned(playerid) ||
	    WC_IsPlayerPaused(playerid) ||
	    IsPlayerDying(playerid) ||
	    s_AegisPlayer[playerid][eAegisExempt] ||
	    s_AegisPlayer[playerid][eAegisSpectating] ||
	    s_AegisPlayer[playerid][eAegisPendingKick])
	{
		return 1;
	}

	new now = GetTickCount();
	new dt = now - s_AegisPlayer[playerid][eAegisLastSyncTick];
	if (dt < AEGIS_SYNC_INTERVAL_MS)
	{
		return 1;
	}

	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);

	if (Aegis_IsInvalidFloat(x) || Aegis_IsInvalidFloat(y) || Aegis_IsInvalidFloat(z))
	{
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "NaN/OOB player pos");
		return 0;
	}

	new Float:vx, Float:vy, Float:vz;
	new PLAYER_STATE:pState = GetPlayerState(playerid);
	new vid = GetPlayerVehicleID(playerid);

	if (pState == PLAYER_STATE_DRIVER && vid > 0 && vid < MAX_VEHICLES && IsValidVehicle(vid))
	{
		GetVehicleVelocity(vid, vx, vy, vz);
	}
	else
	{
		GetPlayerVelocity(playerid, vx, vy, vz);
	}

	if (Aegis_IsInvalidFloat(vx, 150.0) || Aegis_IsInvalidFloat(vy, 150.0) || Aegis_IsInvalidFloat(vz, 150.0))
	{
		Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "NaN/OOB velocity");
		return 0;
	}

	if (Aegis_IsInGrace(playerid) || GetPlayerPing(playerid) > AEGIS_MAX_PING)
	{
		Aegis_SyncPlayerPosCache(playerid);
		return 1;
	}

	new details[96];

	// 1. Authoritative Money Check
	if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_MONEY))
	{
		new clientMoney = GetPlayerMoney(playerid);
		if (clientMoney > s_AegisPlayer[playerid][eAegisMoney])
		{
			format(details, sizeof(details), "client=%d server=%d", clientMoney, s_AegisPlayer[playerid][eAegisMoney]);
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_MONEY, details);
		}
		else if (clientMoney < s_AegisPlayer[playerid][eAegisMoney])
		{
			s_AegisPlayer[playerid][eAegisMoney] = clientMoney;
		}
	}

	// 2. Jetpack Fallback Check
	if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_JETPACK))
	{
		new SPECIAL_ACTION:action = GetPlayerSpecialAction(playerid);
		if (action == SPECIAL_ACTION_USEJETPACK && !s_AegisPlayer[playerid][eAegisHasJetpack])
		{
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_JETPACK, "unauthorized jetpack");
		}
		else if (action != SPECIAL_ACTION_USEJETPACK && s_AegisPlayer[playerid][eAegisHasJetpack])
		{
			s_AegisPlayer[playerid][eAegisHasJetpack] = false;
		}
	}

	// 3. Held Weapon & Ammo Integrity
	new WEAPON:heldWep = GetPlayerWeapon(playerid);
	new wIdx = _:heldWep;
	if (wIdx > 0 && wIdx < sizeof(s_AegisWeaponSlot))
	{
		new slot = _:s_AegisWeaponSlot[wIdx];
		if (slot >= 0 && slot < 13)
		{
			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_WEAPON) && s_AegisWeapons[playerid][slot] != heldWep)
			{
				format(details, sizeof(details), "held=%d expected=%d slot=%d", wIdx, _:s_AegisWeapons[playerid][slot], slot);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_WEAPON, details);
			}
			else if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_AMMO) && Aegis_IsBulletWeapon(heldWep))
			{
				new clientAmmo = GetPlayerAmmo(playerid);
				if (clientAmmo > s_AegisAmmo[playerid][slot] + 1)
				{
					format(details, sizeof(details), "wep=%d clientAmmo=%d serverAmmo=%d", wIdx, clientAmmo, s_AegisAmmo[playerid][slot]);
					Aegis_ReportViolation(playerid, AEGIS_CHEAT_AMMO, details);
				}
				else if (clientAmmo >= 0 && clientAmmo < s_AegisAmmo[playerid][slot])
				{
					s_AegisAmmo[playerid][slot] = clientAmmo;
				}
			}
		}
	}

	// 4. Teleport, Speed Hack & Airbreak / Fly Hack
	new Float:dx = x - s_AegisPlayer[playerid][eAegisPosX];
	new Float:dy = y - s_AegisPlayer[playerid][eAegisPosY];
	new Float:dz = z - s_AegisPlayer[playerid][eAegisPosZ];
	new Float:dist2D = floatsqroot(dx * dx + dy * dy);
	new Float:scale = float(dt) / 1000.0;
	if (scale < 0.20)
	{
		scale = 0.20;
	}

	new surfVeh = GetPlayerSurfingVehicleID(playerid);
	new surfObj = GetPlayerSurfingObjectID(playerid);

	if (pState == PLAYER_STATE_ONFOOT)
	{
		s_AegisPlayer[playerid][eAegisLastFootX] = x;
		s_AegisPlayer[playerid][eAegisLastFootY] = y;
		s_AegisPlayer[playerid][eAegisLastFootZ] = z;

		if (surfVeh == INVALID_VEHICLE_ID && surfObj == INVALID_OBJECT_ID)
		{
			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_TELEPORT) && dist2D > (AEGIS_TELEPORT_ONFOOT_DIST * scale))
			{
				format(details, sizeof(details), "onfoot dist2D=%.1f dt=%dms", dist2D, dt);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_TELEPORT, details);
			}

			new Float:horizVel = floatsqroot(vx * vx + vy * vy);
			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_SPEED_HACK) &&
			    horizVel > AEGIS_ONFOOT_MAX_SPEED &&
			    !s_AegisPlayer[playerid][eAegisHasJetpack] &&
			    heldWep != WEAPON_PARACHUTE)
			{
				format(details, sizeof(details), "onfoot horizVel=%.2f", horizVel);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_SPEED_HACK, details);
			}

			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_AIRBREAK) &&
			    !s_AegisPlayer[playerid][eAegisHasJetpack] &&
			    heldWep != WEAPON_PARACHUTE)
			{
				new anim = GetPlayerAnimationIndex(playerid);
				new bool:airViolation = false;

				if (Aegis_CanUseColAndreas(playerid))
				{
					new Float:depth = 0.0, Float:pdepth = 0.0;
					new bool:inWater = (CA_IsPlayerInWater(playerid, depth, pdepth) != 0);

					// 1) Swim-in-air fly hack verified against real ColAndreas water volumes
					if (anim >= 1538 && anim <= 1544 && !inWater)
					{
						airViolation = true;
					}
					// 2) True 3D ground-height airbreak / hover check
					else if (!inWater && !CA_IsPlayerOnSurface(playerid, 2.2) && vz > -0.15)
					{
						new Float:gx, Float:gy, Float:gz;
						new hit = CA_RayCastLine(x, y, z, x, y, z - 40.0, gx, gy, gz);
						new Float:heightAbove = (hit != 0) ? (z - gz) : 40.0;
						if (heightAbove > AEGIS_COL_AIRBREAK_HEIGHT &&
						    (dist2D > (4.0 * scale) || floatabs(vz) < 0.03) &&
						    !Aegis_IsSwimOrFallAnim(anim))
						{
							airViolation = true;
						}
					}
				}
				else
				{
					new bool:swimInAir = (anim >= 1538 && anim <= 1544 && z > 20.0 && horizVel > 0.35);
					new bool:hoverFast = (dist2D > (11.5 * scale) && floatabs(dz) < 1.2 && floatabs(vz) < 0.05 && !Aegis_IsSwimOrFallAnim(anim));
					airViolation = (swimInAir || hoverFast);
				}

				if (airViolation)
				{
					s_AegisPlayer[playerid][eAegisAirTicks]++;
					if (s_AegisPlayer[playerid][eAegisAirTicks] >= 3)
					{
						format(details, sizeof(details), "dist2D=%.1f z=%.1f anim=%d col=%d", dist2D, z, anim, _:s_AegisColReady);
						Aegis_ReportViolation(playerid, AEGIS_CHEAT_AIRBREAK, details);
						s_AegisPlayer[playerid][eAegisAirTicks] = 0;
					}
				}
				else
				{
					s_AegisPlayer[playerid][eAegisAirTicks] = 0;
				}
			}

			// ColAndreas 3D Noclip / Wall-Walk check (phasing through solid buildings)
			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_NOCLIP) &&
			    Aegis_CanUseColAndreas(playerid) &&
			    dist2D >= 2.5 && dist2D < (AEGIS_TELEPORT_ONFOOT_DIST * scale))
			{
				new Float:hx1, Float:hy1, Float:hz1;
				new Float:hx2, Float:hy2, Float:hz2;
				new hitLow = CA_RayCastLine(
					s_AegisPlayer[playerid][eAegisPosX], s_AegisPlayer[playerid][eAegisPosY], s_AegisPlayer[playerid][eAegisPosZ] + 0.35,
					x, y, z + 0.35, hx1, hy1, hz1
				);
				new hitHigh = CA_RayCastLine(
					s_AegisPlayer[playerid][eAegisPosX], s_AegisPlayer[playerid][eAegisPosY], s_AegisPlayer[playerid][eAegisPosZ] + 0.85,
					x, y, z + 0.85, hx2, hy2, hz2
				);

				if (hitLow != 0 && hitLow != WATER_OBJECT && hitHigh != 0 && hitHigh != WATER_OBJECT)
				{
					s_AegisPlayer[playerid][eAegisNoclipTicks]++;
					if (s_AegisPlayer[playerid][eAegisNoclipTicks] >= 2)
					{
						format(details, sizeof(details), "noclip obj=%d/%d dist=%.1f", hitLow, hitHigh, dist2D);
						Aegis_ReportViolation(playerid, AEGIS_CHEAT_NOCLIP, details);
						s_AegisPlayer[playerid][eAegisNoclipTicks] = 0;
					}
				}
				else
				{
					s_AegisPlayer[playerid][eAegisNoclipTicks] = 0;
				}
			}
		}
	}
	else if (pState == PLAYER_STATE_DRIVER && vid > 0 && vid < MAX_VEHICLES && IsValidVehicle(vid))
	{
		new modelid = GetVehicleModel(vid);
		new bool:vehInGrace = (now - s_AegisVehGraceUntil[vid]) < 0;

		if (!vehInGrace)
		{
			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_TELEPORT) && dist2D > (AEGIS_TELEPORT_VEH_DIST * scale))
			{
				format(details, sizeof(details), "veh=%d dist2D=%.1f dt=%dms", vid, dist2D, dt);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_TELEPORT, details);
			}

			new Float:vehSpeed = VectorSize(vx, vy, vz);
			new Float:maxSpeed = Aegis_IsAircraftModel(modelid) ? AEGIS_AIRCRAFT_MAX_SPEED : AEGIS_VEH_MAX_SPEED;
			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_SPEED_HACK) && vehSpeed > maxSpeed)
			{
				format(details, sizeof(details), "veh=%d model=%d speed=%.2f", vid, modelid, vehSpeed);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_SPEED_HACK, details);
			}

			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_VEHICLE_REPAIR) && !s_AegisPlayer[playerid][eAegisInModShop])
			{
				new Float:vhp;
				GetVehicleHealth(vid, vhp);
				if (vhp > s_AegisVehHealth[vid] + 25.0)
				{
					format(details, sizeof(details), "veh=%d clientHP=%.1f serverHP=%.1f", vid, vhp, s_AegisVehHealth[vid]);
					Aegis_ReportViolation(playerid, AEGIS_CHEAT_VEHICLE_REPAIR, details);
				}
				else if (vhp < s_AegisVehHealth[vid])
				{
					s_AegisVehHealth[vid] = vhp;
				}
			}

			// ColAndreas Drive-On-Water detection (ground vehicle skimming water surface)
			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_WATER_WALK) &&
			    Aegis_CanUseColAndreas(playerid) &&
			    !Aegis_IsAircraftModel(modelid) &&
			    !Aegis_IsWaterVehicleModel(modelid) &&
			    z > -0.8 && z < 1.8 &&
			    floatsqroot(vx * vx + vy * vy) > 0.15)
			{
				new Float:wx, Float:wy, Float:wz;
				new hitBelow = CA_RayCastLine(x, y, z + 0.5, x, y, z - 2.5, wx, wy, wz);
				if (hitBelow == WATER_OBJECT)
				{
					s_AegisPlayer[playerid][eAegisWaterWalkTicks]++;
					if (s_AegisPlayer[playerid][eAegisWaterWalkTicks] >= 4)
					{
						format(details, sizeof(details), "driveOnWater veh=%d model=%d z=%.2f", vid, modelid, z);
						Aegis_ReportViolation(playerid, AEGIS_CHEAT_WATER_WALK, details);
						s_AegisPlayer[playerid][eAegisWaterWalkTicks] = 0;
					}
				}
				else
				{
					s_AegisPlayer[playerid][eAegisWaterWalkTicks] = 0;
				}
			}
		}

		s_AegisVehPosX[vid] = x;
		s_AegisVehPosY[vid] = y;
		s_AegisVehPosZ[vid] = z;
	}

	s_AegisPlayer[playerid][eAegisPosX] = x;
	s_AegisPlayer[playerid][eAegisPosY] = y;
	s_AegisPlayer[playerid][eAegisPosZ] = z;
	s_AegisPlayer[playerid][eAegisLastSyncTick] = now;
	return 1;
}

// ----------------------------------------------------------------------------
// ALS Callback Hooks (Init + Gameplay)
// ----------------------------------------------------------------------------

#if defined FILTERSCRIPT
public OnFilterScriptInit()
{
	Aegis_InitSubsystems();

	#if defined Aegis_OnFilterScriptInit
		return Aegis_OnFilterScriptInit();
	#else
		return 1;
	#endif
}
#if defined _ALS_OnFilterScriptInit
	#undef OnFilterScriptInit
#else
	#define _ALS_OnFilterScriptInit
#endif
#define OnFilterScriptInit Aegis_OnFilterScriptInit
#if defined Aegis_OnFilterScriptInit
	forward Aegis_OnFilterScriptInit();
#endif
#else
public OnGameModeInit()
{
	Aegis_InitSubsystems();

	#if defined Aegis_OnGameModeInit
		return Aegis_OnGameModeInit();
	#else
		return 1;
	#endif
}
#if defined _ALS_OnGameModeInit
	#undef OnGameModeInit
#else
	#define _ALS_OnGameModeInit
#endif
#define OnGameModeInit Aegis_OnGameModeInit
#if defined Aegis_OnGameModeInit
	forward Aegis_OnGameModeInit();
#endif
#endif

public OnPlayerConnect(playerid)
{
	Aegis_ResetPlayer(playerid);
	Aegis_GrantGrace(playerid, 3000);

	#if defined Aegis_OnPlayerConnect
		return Aegis_OnPlayerConnect(playerid);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnPlayerConnect
	#undef OnPlayerConnect
#else
	#define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect Aegis_OnPlayerConnect
#if defined Aegis_OnPlayerConnect
	forward Aegis_OnPlayerConnect(playerid);
#endif

public OnPlayerDisconnect(playerid, reason)
{
	Aegis_ResetPlayer(playerid);

	#if defined Aegis_OnPlayerDisconnect
		return Aegis_OnPlayerDisconnect(playerid, reason);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnPlayerDisconnect
	#undef OnPlayerDisconnect
#else
	#define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect Aegis_OnPlayerDisconnect
#if defined Aegis_OnPlayerDisconnect
	forward Aegis_OnPlayerDisconnect(playerid, reason);
#endif

public OnPlayerSpawn(playerid)
{
	if (Aegis_IsValidPlayer(playerid))
	{
		s_AegisPlayer[playerid][eAegisSpectating] = false;
		s_AegisPlayer[playerid][eAegisHasJetpack] = false;
		s_AegisPlayer[playerid][eAegisAirTicks] = 0;

		for (new i = 0; i < 3; i++)
		{
			if (s_AegisPlayer[playerid][eAegisSpawnWep][i] != WEAPON_FIST &&
			    s_AegisPlayer[playerid][eAegisSpawnAmmo][i] > 0)
			{
				Aegis_SetServerWeapon(
					playerid,
					s_AegisPlayer[playerid][eAegisSpawnWep][i],
					s_AegisPlayer[playerid][eAegisSpawnAmmo][i]
				);
			}
		}

		Aegis_SyncPlayerPosCache(playerid);
		Aegis_GrantGrace(playerid, 2500);
	}

	#if defined Aegis_OnPlayerSpawn
		return Aegis_OnPlayerSpawn(playerid);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnPlayerSpawn
	#undef OnPlayerSpawn
#else
	#define _ALS_OnPlayerSpawn
#endif
#define OnPlayerSpawn Aegis_OnPlayerSpawn
#if defined Aegis_OnPlayerSpawn
	forward Aegis_OnPlayerSpawn(playerid);
#endif

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if (Aegis_IsValidPlayer(playerid))
	{
		s_AegisPlayer[playerid][eAegisHasJetpack] = false;
		Aegis_ClearServerWeapons(playerid);
		Aegis_GrantGrace(playerid, 3000);
	}

	#if defined Aegis_OnPlayerDeath
		return Aegis_OnPlayerDeath(playerid, killerid, reason);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnPlayerDeath
	#undef OnPlayerDeath
#else
	#define _ALS_OnPlayerDeath
#endif
#define OnPlayerDeath Aegis_OnPlayerDeath
#if defined Aegis_OnPlayerDeath
	forward Aegis_OnPlayerDeath(playerid, killerid, WEAPON:reason);
#endif

public OnPlayerUpdate(playerid)
{
	if (Aegis_IsValidPlayer(playerid))
	{
		if (!Aegis_RunPeriodicChecks(playerid))
		{
			return 0;
		}
	}

	#if defined Aegis_OnPlayerUpdate
		return Aegis_OnPlayerUpdate(playerid);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnPlayerUpdate
	#undef OnPlayerUpdate
#else
	#define _ALS_OnPlayerUpdate
#endif
#define OnPlayerUpdate Aegis_OnPlayerUpdate
#if defined Aegis_OnPlayerUpdate
	forward Aegis_OnPlayerUpdate(playerid);
#endif

public OnPlayerInteriorChange(playerid, newinteriorid, oldinteriorid)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		Aegis_GrantGrace(playerid, 2500);
		Aegis_SyncPlayerPosCache(playerid);
	}

	#if defined Aegis_OnPlayerInteriorChange
		return Aegis_OnPlayerInteriorChange(playerid, newinteriorid, oldinteriorid);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnPlayerInteriorChange
	#undef OnPlayerInteriorChange
#else
	#define _ALS_OnPlayerInteriorChange
#endif
#define OnPlayerInteriorChange Aegis_OnPlayerInteriorChange
#if defined Aegis_OnPlayerInteriorChange
	forward Aegis_OnPlayerInteriorChange(playerid, newinteriorid, oldinteriorid);
#endif

public OnPlayerEnterVehicle(playerid, vehicleid, ispassenger)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		s_AegisPlayer[playerid][eAegisEnterVehId] = vehicleid;
		s_AegisPlayer[playerid][eAegisEnterVehTick] = GetTickCount();
	}

	#if defined Aegis_OnPlayerEnterVehicle
		return Aegis_OnPlayerEnterVehicle(playerid, vehicleid, ispassenger);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnPlayerEnterVehicle
	#undef OnPlayerEnterVehicle
#else
	#define _ALS_OnPlayerEnterVehicle
#endif
#define OnPlayerEnterVehicle Aegis_OnPlayerEnterVehicle
#if defined Aegis_OnPlayerEnterVehicle
	forward Aegis_OnPlayerEnterVehicle(playerid, vehicleid, ispassenger);
#endif

public OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	if (Aegis_IsValidPlayer(playerid))
	{
		if (newstate == PLAYER_STATE_DRIVER || newstate == PLAYER_STATE_PASSENGER)
		{
			new vid = GetPlayerVehicleID(playerid);
			if (vid > 0 && vid < MAX_VEHICLES && IsValidVehicle(vid))
			{
				Aegis_GrantVehicleWeapon(playerid, GetVehicleModel(vid));

				new Float:vhp;
				GetVehicleHealth(vid, vhp);
				s_AegisVehHealth[vid] = vhp;

				if (newstate == PLAYER_STATE_DRIVER &&
				    Aegis_IsCheckActive(playerid, AEGIS_CHEAT_VEHICLE_JACK) &&
				    !s_AegisPlayer[playerid][eAegisExempt] &&
				    !Aegis_IsInGrace(playerid))
				{
					new bool:serverPut = (s_AegisPlayer[playerid][eAegisAuthVehId] == vid);
					new bool:recentEnter = (s_AegisPlayer[playerid][eAegisEnterVehId] == vid &&
					                        (GetTickCount() - s_AegisPlayer[playerid][eAegisEnterVehTick]) <= 12000);

					if (!serverPut && !recentEnter)
					{
						new Float:vx, Float:vy, Float:vz;
						GetVehiclePos(vid, vx, vy, vz);
						new Float:dx = vx - s_AegisPlayer[playerid][eAegisLastFootX];
						new Float:dy = vy - s_AegisPlayer[playerid][eAegisLastFootY];
						new Float:dist = floatsqroot(dx * dx + dy * dy);
						if (dist > 15.0)
						{
							new details[64];
							format(details, sizeof(details), "veh=%d warpDist=%.1f", vid, dist);
							Aegis_ReportViolation(playerid, AEGIS_CHEAT_VEHICLE_JACK, details);
						}
					}
				}
			}
			s_AegisPlayer[playerid][eAegisAuthVehId] = INVALID_VEHICLE_ID;
			Aegis_GrantGrace(playerid, 1500);
			Aegis_SyncPlayerPosCache(playerid);
		}
		else if (newstate == PLAYER_STATE_ONFOOT)
		{
			Aegis_GrantGrace(playerid, 1200);
			Aegis_SyncPlayerPosCache(playerid);
		}
	}

	#if defined Aegis_OnPlayerStateChange
		return Aegis_OnPlayerStateChange(playerid, newstate, oldstate);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnPlayerStateChange
	#undef OnPlayerStateChange
#else
	#define _ALS_OnPlayerStateChange
#endif
#define OnPlayerStateChange Aegis_OnPlayerStateChange
#if defined Aegis_OnPlayerStateChange
	forward Aegis_OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate);
#endif

public OnEnterExitModShop(playerid, enterexit, interiorid)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		s_AegisPlayer[playerid][eAegisInModShop] = (enterexit != 0);
		if (enterexit == 0)
		{
			new vid = GetPlayerVehicleID(playerid);
			if (vid > 0 && vid < MAX_VEHICLES && IsValidVehicle(vid))
			{
				new Float:vhp;
				GetVehicleHealth(vid, vhp);
				s_AegisVehHealth[vid] = vhp;
			}
		}
		Aegis_GrantGrace(playerid, 2000);
	}

	#if defined Aegis_OnEnterExitModShop
		return Aegis_OnEnterExitModShop(playerid, enterexit, interiorid);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnEnterExitModShop
	#undef OnEnterExitModShop
#else
	#define _ALS_OnEnterExitModShop
#endif
#define OnEnterExitModShop Aegis_OnEnterExitModShop
#if defined Aegis_OnEnterExitModShop
	forward Aegis_OnEnterExitModShop(playerid, enterexit, interiorid);
#endif

public OnPlayerWeaponShot(playerid, WEAPON:weaponid, BULLET_HIT_TYPE:hittype, hitid, Float:fX, Float:fY, Float:fZ)
{
	if (Aegis_IsValidPlayer(playerid) && !s_AegisPlayer[playerid][eAegisExempt])
	{
		if (s_AegisPlayer[playerid][eAegisQuarantined])
		{
			return 0;
		}

		new wIdx = _:weaponid;
		new details[96];

		if (!Aegis_IsBulletWeapon(weaponid) ||
		    _:hittype < 0 || _:hittype > 4 ||
		    Aegis_IsInvalidFloat(fX) || Aegis_IsInvalidFloat(fY) || Aegis_IsInvalidFloat(fZ))
		{
			format(details, sizeof(details), "wep=%d hittype=%d", wIdx, _:hittype);
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, details);
			return 0;
		}

		new slot = _:s_AegisWeaponSlot[wIdx];
		if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_WEAPON) && s_AegisWeapons[playerid][slot] != weaponid)
		{
			format(details, sizeof(details), "shot wep=%d expected=%d", wIdx, _:s_AegisWeapons[playerid][slot]);
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_WEAPON, details);
			return 0;
		}

		if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_AMMO))
		{
			new ammo = GetPlayerAmmo(playerid);
			if (s_AegisPlayer[playerid][eAegisLastShotWep] == weaponid && ammo == s_AegisPlayer[playerid][eAegisLastShotAmmo] && ammo > 0)
			{
				s_AegisPlayer[playerid][eAegisFrozenAmmoCount]++;
				if (s_AegisPlayer[playerid][eAegisFrozenAmmoCount] >= 5)
				{
					format(details, sizeof(details), "frozen ammo=%d wep=%d", ammo, wIdx);
					Aegis_ReportViolation(playerid, AEGIS_CHEAT_AMMO, details);
					s_AegisPlayer[playerid][eAegisFrozenAmmoCount] = 0;
					return 0;
				}
			}
			else
			{
				s_AegisPlayer[playerid][eAegisFrozenAmmoCount] = 0;
				if (s_AegisAmmo[playerid][slot] > 0)
				{
					s_AegisAmmo[playerid][slot]--;
				}
			}
			s_AegisPlayer[playerid][eAegisLastShotAmmo] = ammo;
		}

		new now = GetTickCount();
		if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_RAPID_FIRE) &&
		    s_AegisPlayer[playerid][eAegisLastShotWep] == weaponid &&
		    s_AegisPlayer[playerid][eAegisLastShotTick] != 0 &&
		    GetPlayerPing(playerid) <= AEGIS_MAX_PING)
		{
			new delta = now - s_AegisPlayer[playerid][eAegisLastShotTick];
			new minMs = s_AegisMinShotMs[wIdx];
			if (minMs > 0 && delta >= 0 && delta < minMs)
			{
				format(details, sizeof(details), "wep=%d dt=%dms min=%dms", wIdx, delta, minMs);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_RAPID_FIRE, details);
				return 0;
			}
		}
		s_AegisPlayer[playerid][eAegisLastShotWep] = weaponid;
		s_AegisPlayer[playerid][eAegisLastShotTick] = now;

		if (hittype == BULLET_HIT_TYPE_PLAYER && hitid >= 0 && hitid < MAX_PLAYERS && IsPlayerConnected(hitid))
		{
			new Float:offsetDist = VectorSize(fX, fY, fZ);
			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_SILENT_AIM) && offsetDist > 3.5)
			{
				format(details, sizeof(details), "hitOffset=%.2f target=%d", offsetDist, hitid);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_SILENT_AIM, details);
				return 0;
			}

			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_AIMBOT) &&
			    GetPlayerState(playerid) == PLAYER_STATE_ONFOOT &&
			    GetPlayerPing(playerid) <= AEGIS_MAX_PING &&
			    s_AegisPlayer[playerid][eAegisAimTick] != 0 &&
			    (now - s_AegisPlayer[playerid][eAegisAimTick]) <= 1500)
			{
				new Float:tx, Float:ty, Float:tz;
				GetPlayerPos(hitid, tx, ty, tz);

				new Float:vx = tx - s_AegisPlayer[playerid][eAegisCamPosX];
				new Float:vy = ty - s_AegisPlayer[playerid][eAegisCamPosY];
				new Float:vz = tz - s_AegisPlayer[playerid][eAegisCamPosZ];
				new Float:dist = VectorSize(vx, vy, vz);

				if (dist >= 8.0)
				{
					new Float:inv = 1.0 / dist;
					new Float:dot = (vx * inv) * s_AegisPlayer[playerid][eAegisCamFrontX] +
					                (vy * inv) * s_AegisPlayer[playerid][eAegisCamFrontY] +
					                (vz * inv) * s_AegisPlayer[playerid][eAegisCamFrontZ];

					if (dot < AEGIS_AIM_MIN_DOT)
					{
						format(details, sizeof(details), "aimDot=%.2f dist=%.1f target=%d", dot, dist, hitid);
						Aegis_ReportViolation(playerid, AEGIS_CHEAT_AIMBOT, details);
						return 0;
					}
				}
			}

			// ColAndreas 3D Dual-Ray Wallshot (Shoot-Through-Walls) Detection
			if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_WALLSHOT) &&
			    Aegis_CanUseColAndreas(playerid) &&
			    GetPlayerInterior(hitid) == 0 &&
			    GetPlayerPing(playerid) <= AEGIS_MAX_PING)
			{
				new Float:sx, Float:sy, Float:sz, Float:tx, Float:ty, Float:tz;
				GetPlayerPos(playerid, sx, sy, sz);
				GetPlayerPos(hitid, tx, ty, tz);
				new Float:shotDist = VectorSize(tx - sx, ty - sy, tz - sz);

				if (shotDist >= AEGIS_COL_WALLSHOT_MIN_DIST)
				{
					new Float:cx1, Float:cy1, Float:cz1;
					new Float:cx2, Float:cy2, Float:cz2;
					new hitChest = CA_RayCastLine(sx, sy, sz + 0.65, tx, ty, tz + 0.50, cx1, cy1, cz1);
					new hitHead = CA_RayCastLine(sx, sy, sz + 0.70, tx, ty, tz + 0.85, cx2, cy2, cz2);

					if (hitChest != 0 && hitChest != WATER_OBJECT &&
					    hitHead != 0 && hitHead != WATER_OBJECT)
					{
						new Float:d1 = VectorSize(cx1 - sx, cy1 - sy, cz1 - sz);
						new Float:d2 = VectorSize(cx2 - sx, cy2 - sy, cz2 - sz);
						if (d1 > 1.25 && d1 < (shotDist - AEGIS_COL_WALLSHOT_MARGIN) &&
						    d2 > 1.25 && d2 < (shotDist - AEGIS_COL_WALLSHOT_MARGIN))
						{
							format(details, sizeof(details), "wallshot obj=%d wallDist=%.1f targetDist=%.1f", hitChest, d1, shotDist);
							Aegis_ReportViolation(playerid, AEGIS_CHEAT_WALLSHOT, details);
							return 0;
						}
					}
				}
			}
		}
	}

	#if defined Aegis_OnPlayerWeaponShot
		return Aegis_OnPlayerWeaponShot(playerid, weaponid, hittype, hitid, fX, fY, fZ);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnPlayerWeaponShot
	#undef OnPlayerWeaponShot
#else
	#define _ALS_OnPlayerWeaponShot
#endif
#define OnPlayerWeaponShot Aegis_OnPlayerWeaponShot
#if defined Aegis_OnPlayerWeaponShot
	forward Aegis_OnPlayerWeaponShot(playerid, WEAPON:weaponid, BULLET_HIT_TYPE:hittype, hitid, Float:fX, Float:fY, Float:fZ);
#endif

public OnUnoccupiedVehicleUpdate(vehicleid, playerid, passenger_seat, Float:new_x, Float:new_y, Float:new_z, Float:vel_x, Float:vel_y, Float:vel_z)
{
	if (Aegis_IsValidPlayer(playerid) &&
	    vehicleid > 0 && vehicleid < MAX_VEHICLES &&
	    IsValidVehicle(vehicleid) &&
	    !s_AegisPlayer[playerid][eAegisExempt])
	{
		if (s_AegisPlayer[playerid][eAegisQuarantined])
		{
			return 0;
		}
		if (Aegis_IsInvalidFloat(new_x) || Aegis_IsInvalidFloat(new_y) || Aegis_IsInvalidFloat(new_z) ||
		    Aegis_IsInvalidFloat(vel_x, 100.0) || Aegis_IsInvalidFloat(vel_y, 100.0) || Aegis_IsInvalidFloat(vel_z, 100.0))
		{
			Aegis_ReportViolation(playerid, AEGIS_CHEAT_CRASHER, "NaN/OOB unoccupied sync");
			return 0;
		}

		new bool:vehInGrace = (GetTickCount() - s_AegisVehGraceUntil[vehicleid]) < 0;
		if (Aegis_IsCheckActive(playerid, AEGIS_CHEAT_CAR_TROLL) && !vehInGrace && !Aegis_IsInGrace(playerid))
		{
			new Float:velMag = VectorSize(vel_x, vel_y, vel_z);
			new Float:ox, Float:oy, Float:oz;
			GetVehiclePos(vehicleid, ox, oy, oz);
			new Float:disp = VectorSize(new_x - ox, new_y - oy, new_z - oz);

			if (velMag > AEGIS_CAR_TROLL_MAX_VEL || disp > AEGIS_CAR_TROLL_MAX_DIST)
			{
				new details[80];
				format(details, sizeof(details), "veh=%d disp=%.1f vel=%.2f", vehicleid, disp, velMag);
				Aegis_ReportViolation(playerid, AEGIS_CHEAT_CAR_TROLL, details);
				return 0;
			}
		}
	}

	#if defined Aegis_OnUnoccupiedVehUpdate
		return Aegis_OnUnoccupiedVehUpdate(vehicleid, playerid, passenger_seat, new_x, new_y, new_z, vel_x, vel_y, vel_z);
	#else
		return 1;
	#endif
}
#if defined _ALS_OnUnoccupiedVehicleUpdate
	#undef OnUnoccupiedVehicleUpdate
#else
	#define _ALS_OnUnoccupiedVehicleUpdate
#endif
#define OnUnoccupiedVehicleUpdate Aegis_OnUnoccupiedVehUpdate
#if defined Aegis_OnUnoccupiedVehUpdate
	forward Aegis_OnUnoccupiedVehUpdate(vehicleid, playerid, passenger_seat, Float:new_x, Float:new_y, Float:new_z, Float:vel_x, Float:vel_y, Float:vel_z);
#endif

// ----------------------------------------------------------------------------
// Authoritative Native Hook Implementations
// ----------------------------------------------------------------------------

stock bool:Aegis_N_GivePlayerMoney(playerid, money)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		s_AegisPlayer[playerid][eAegisMoney] += money;
	}
	return GivePlayerMoney(playerid, money);
}

stock bool:Aegis_N_ResetPlayerMoney(playerid)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		s_AegisPlayer[playerid][eAegisMoney] = 0;
	}
	return ResetPlayerMoney(playerid);
}

stock Aegis_N_GetPlayerMoney(playerid)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		return s_AegisPlayer[playerid][eAegisMoney];
	}
	return GetPlayerMoney(playerid);
}

stock Aegis_N_SetPlayerPos(playerid, Float:x, Float:y, Float:z)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		s_AegisPlayer[playerid][eAegisPosX] = x;
		s_AegisPlayer[playerid][eAegisPosY] = y;
		s_AegisPlayer[playerid][eAegisPosZ] = z;
		s_AegisPlayer[playerid][eAegisLastSyncTick] = GetTickCount();
		Aegis_GrantGrace(playerid, AEGIS_DEFAULT_GRACE_MS);
	}
	return SetPlayerPos(playerid, x, y, z);
}

stock Aegis_N_SetPlayerPosFindZ(playerid, Float:x, Float:y, Float:z)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		s_AegisPlayer[playerid][eAegisPosX] = x;
		s_AegisPlayer[playerid][eAegisPosY] = y;
		s_AegisPlayer[playerid][eAegisPosZ] = z;
		s_AegisPlayer[playerid][eAegisLastSyncTick] = GetTickCount();
		Aegis_GrantGrace(playerid, AEGIS_DEFAULT_GRACE_MS);
	}
	return SetPlayerPosFindZ(playerid, x, y, z);
}

stock bool:Aegis_N_SetPlayerInterior(playerid, interiorid)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		Aegis_GrantGrace(playerid, AEGIS_DEFAULT_GRACE_MS);
	}
	return SetPlayerInterior(playerid, interiorid);
}

stock Aegis_N_SetPlayerVelocity(playerid, Float:x, Float:y, Float:z)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		Aegis_GrantGrace(playerid, 2000);
	}
	return SetPlayerVelocity(playerid, x, y, z);
}

stock bool:Aegis_N_GivePlayerWeapon(playerid, WEAPON:weaponid, ammo)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		Aegis_SetServerWeapon(playerid, weaponid, ammo);
		Aegis_GrantGrace(playerid, 1200);
	}
	return GivePlayerWeapon(playerid, weaponid, ammo);
}

stock bool:Aegis_N_ResetPlayerWeapons(playerid)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		Aegis_ClearServerWeapons(playerid);
		Aegis_GrantGrace(playerid, 1200);
	}
	return ResetPlayerWeapons(playerid);
}

stock bool:Aegis_N_SetPlayerAmmo(playerid, WEAPON:weaponid, ammo)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		new w = _:weaponid;
		if (w >= 0 && w < sizeof(s_AegisWeaponSlot))
		{
			new slot = _:s_AegisWeaponSlot[w];
			if (slot >= 0 && slot < 13 && s_AegisWeapons[playerid][slot] == weaponid)
			{
				s_AegisAmmo[playerid][slot] = (ammo < 0) ? 0 : ammo;
			}
		}
		Aegis_GrantGrace(playerid, 1200);
	}
	return SetPlayerAmmo(playerid, weaponid, ammo);
}

stock Aegis_N_SetPlayerSpecialAction(playerid, SPECIAL_ACTION:actionid)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		s_AegisPlayer[playerid][eAegisHasJetpack] = (actionid == SPECIAL_ACTION_USEJETPACK);
		Aegis_GrantGrace(playerid, 1500);
	}
	return SetPlayerSpecialAction(playerid, actionid);
}

stock bool:Aegis_N_PutPlayerInVehicle(playerid, vehicleid, seatid)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		s_AegisPlayer[playerid][eAegisAuthVehId] = vehicleid;
		Aegis_GrantGrace(playerid, AEGIS_DEFAULT_GRACE_MS);
	}
	return PutPlayerInVehicle(playerid, vehicleid, seatid);
}

stock bool:Aegis_N_SetVehiclePos(vehicleid, Float:x, Float:y, Float:z)
{
	if (vehicleid > 0 && vehicleid < MAX_VEHICLES)
	{
		s_AegisVehPosX[vehicleid] = x;
		s_AegisVehPosY[vehicleid] = y;
		s_AegisVehPosZ[vehicleid] = z;
		s_AegisVehGraceUntil[vehicleid] = GetTickCount() + AEGIS_DEFAULT_GRACE_MS;
	}
	return SetVehiclePos(vehicleid, x, y, z);
}

stock bool:Aegis_N_SetVehicleHealth(vehicleid, Float:health)
{
	if (vehicleid > 0 && vehicleid < MAX_VEHICLES)
	{
		s_AegisVehHealth[vehicleid] = health;
		s_AegisVehGraceUntil[vehicleid] = GetTickCount() + 1500;
	}
	return SetVehicleHealth(vehicleid, health);
}

stock bool:Aegis_N_RepairVehicle(vehicleid)
{
	if (vehicleid > 0 && vehicleid < MAX_VEHICLES)
	{
		s_AegisVehHealth[vehicleid] = 1000.0;
		s_AegisVehGraceUntil[vehicleid] = GetTickCount() + 1500;
	}
	return RepairVehicle(vehicleid);
}

stock bool:Aegis_N_SetVehicleVelocity(vehicleid, Float:x, Float:y, Float:z)
{
	if (vehicleid > 0 && vehicleid < MAX_VEHICLES)
	{
		s_AegisVehGraceUntil[vehicleid] = GetTickCount() + 2000;
	}
	return SetVehicleVelocity(vehicleid, x, y, z);
}

stock Aegis_N_SetSpawnInfo(playerid, team, skin, Float:x, Float:y, Float:z, Float:rotation, WEAPON:weapon1 = WEAPON_UNARMED, weapon1_ammo = 0, WEAPON:weapon2 = WEAPON_UNARMED, weapon2_ammo = 0, WEAPON:weapon3 = WEAPON_UNARMED, weapon3_ammo = 0)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		s_AegisPlayer[playerid][eAegisSpawnWep][0] = weapon1;
		s_AegisPlayer[playerid][eAegisSpawnAmmo][0] = weapon1_ammo;
		s_AegisPlayer[playerid][eAegisSpawnWep][1] = weapon2;
		s_AegisPlayer[playerid][eAegisSpawnAmmo][1] = weapon2_ammo;
		s_AegisPlayer[playerid][eAegisSpawnWep][2] = weapon3;
		s_AegisPlayer[playerid][eAegisSpawnAmmo][2] = weapon3_ammo;
	}
	return SetSpawnInfo(playerid, team, skin, x, y, z, rotation, weapon1, weapon1_ammo, weapon2, weapon2_ammo, weapon3, weapon3_ammo);
}

stock Aegis_N_SpawnPlayer(playerid)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		Aegis_GrantGrace(playerid, 2500);
	}
	return SpawnPlayer(playerid);
}

stock Aegis_N_TogglePlayerSpectating(playerid, toggle)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		s_AegisPlayer[playerid][eAegisSpectating] = (toggle != 0);
		Aegis_GrantGrace(playerid, 2000);
	}
	return TogglePlayerSpectating(playerid, toggle);
}

stock Aegis_N_TogglePlayerControllable(playerid, toggle)
{
	if (playerid >= 0 && playerid < MAX_PLAYERS)
	{
		s_AegisPlayer[playerid][eAegisControllable] = (toggle != 0);
		Aegis_GrantGrace(playerid, 1000);
	}
	return TogglePlayerControllable(playerid, toggle);
}

// ----------------------------------------------------------------------------
// ALS Native Hook Macros
// ----------------------------------------------------------------------------

#if defined _ALS_GivePlayerMoney
	#undef GivePlayerMoney
#else
	#define _ALS_GivePlayerMoney
#endif
#define GivePlayerMoney Aegis_N_GivePlayerMoney

#if defined _ALS_ResetPlayerMoney
	#undef ResetPlayerMoney
#else
	#define _ALS_ResetPlayerMoney
#endif
#define ResetPlayerMoney Aegis_N_ResetPlayerMoney

#if defined _ALS_GetPlayerMoney
	#undef GetPlayerMoney
#else
	#define _ALS_GetPlayerMoney
#endif
#define GetPlayerMoney Aegis_N_GetPlayerMoney

#if defined _ALS_SetPlayerPos
	#undef SetPlayerPos
#else
	#define _ALS_SetPlayerPos
#endif
#define SetPlayerPos Aegis_N_SetPlayerPos

#if defined _ALS_SetPlayerPosFindZ
	#undef SetPlayerPosFindZ
#else
	#define _ALS_SetPlayerPosFindZ
#endif
#define SetPlayerPosFindZ Aegis_N_SetPlayerPosFindZ

#if defined _ALS_SetPlayerInterior
	#undef SetPlayerInterior
#else
	#define _ALS_SetPlayerInterior
#endif
#define SetPlayerInterior Aegis_N_SetPlayerInterior

#if defined _ALS_SetPlayerVelocity
	#undef SetPlayerVelocity
#else
	#define _ALS_SetPlayerVelocity
#endif
#define SetPlayerVelocity Aegis_N_SetPlayerVelocity

#if defined _ALS_GivePlayerWeapon
	#undef GivePlayerWeapon
#else
	#define _ALS_GivePlayerWeapon
#endif
#define GivePlayerWeapon Aegis_N_GivePlayerWeapon

#if defined _ALS_ResetPlayerWeapons
	#undef ResetPlayerWeapons
#else
	#define _ALS_ResetPlayerWeapons
#endif
#define ResetPlayerWeapons Aegis_N_ResetPlayerWeapons

#if defined _ALS_SetPlayerAmmo
	#undef SetPlayerAmmo
#else
	#define _ALS_SetPlayerAmmo
#endif
#define SetPlayerAmmo Aegis_N_SetPlayerAmmo

#if defined _ALS_SetPlayerSpecialAction
	#undef SetPlayerSpecialAction
#else
	#define _ALS_SetPlayerSpecialAction
#endif
#define SetPlayerSpecialAction Aegis_N_SetPlayerSpecialAction

#if defined _ALS_PutPlayerInVehicle
	#undef PutPlayerInVehicle
#else
	#define _ALS_PutPlayerInVehicle
#endif
#define PutPlayerInVehicle Aegis_N_PutPlayerInVehicle

#if defined _ALS_SetVehiclePos
	#undef SetVehiclePos
#else
	#define _ALS_SetVehiclePos
#endif
#define SetVehiclePos Aegis_N_SetVehiclePos

#if defined _ALS_SetVehicleHealth
	#undef SetVehicleHealth
#else
	#define _ALS_SetVehicleHealth
#endif
#define SetVehicleHealth Aegis_N_SetVehicleHealth

#if defined _ALS_RepairVehicle
	#undef RepairVehicle
#else
	#define _ALS_RepairVehicle
#endif
#define RepairVehicle Aegis_N_RepairVehicle

#if defined _ALS_SetVehicleVelocity
	#undef SetVehicleVelocity
#else
	#define _ALS_SetVehicleVelocity
#endif
#define SetVehicleVelocity Aegis_N_SetVehicleVelocity

#if defined _ALS_SetSpawnInfo
	#undef SetSpawnInfo
#else
	#define _ALS_SetSpawnInfo
#endif
#define SetSpawnInfo Aegis_N_SetSpawnInfo

#if defined _ALS_SpawnPlayer
	#undef SpawnPlayer
#else
	#define _ALS_SpawnPlayer
#endif
#define SpawnPlayer Aegis_N_SpawnPlayer

#if defined _ALS_TogglePlayerSpectating
	#undef TogglePlayerSpectating
#else
	#define _ALS_TogglePlayerSpectating
#endif
#define TogglePlayerSpectating Aegis_N_TogglePlayerSpectating

#if defined _ALS_TogglePlayerControllable
	#undef TogglePlayerControllable
#else
	#define _ALS_TogglePlayerControllable
#endif
#define TogglePlayerControllable Aegis_N_TogglePlayerControllable
