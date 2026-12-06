#include <open.mp>
#include <Pawn.RakNet>
#include <colandreas>
#include <weapon-config>
#include <omp_aegis>

static g_DetectedCount = 0;

public OnGameModeInit()
{
	Aegis_SetCbugAllowed(false);
	return 1;
}

public OnAegisCheatDetected(playerid, AEGIS_CHEAT:cheat, strikes, maxStrikes, const details[])
{
	#pragma unused playerid, cheat, strikes, maxStrikes, details
	g_DetectedCount++;
	return 1;
}

public OnRejectedHit(playerid, hit[E_REJECTED_HIT])
{
	#pragma unused playerid, hit
	return 1;
}

public OnInvalidWeaponDamage(playerid, damagedid, Float:amount, WEAPON:weaponid, bodypart, error, bool:given)
{
	#pragma unused playerid, damagedid, amount, weaponid, bodypart, error, given
	return 1;
}

public OnPlayerConnect(playerid)
{
	#pragma unused playerid
	return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
	#pragma unused playerid, reason
	return 1;
}

public OnPlayerSpawn(playerid)
{
	#pragma unused playerid
	return 1;
}

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	#pragma unused playerid, killerid, reason
	return 1;
}

public OnPlayerUpdate(playerid)
{
	#pragma unused playerid
	return 1;
}

public OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	#pragma unused playerid, newstate, oldstate
	return 1;
}

public OnPlayerWeaponShot(playerid, WEAPON:weaponid, BULLET_HIT_TYPE:hittype, hitid, Float:fX, Float:fY, Float:fZ)
{
	#pragma unused playerid, weaponid, hittype, hitid, fX, fY, fZ
	return 1;
}

public OnPlayerEnterVehicle(playerid, vehicleid, ispassenger)
{
	#pragma unused playerid, vehicleid, ispassenger
	return 1;
}

public OnEnterExitModShop(playerid, enterexit, interiorid)
{
	#pragma unused playerid, enterexit, interiorid
	return 1;
}

public OnUnoccupiedVehicleUpdate(vehicleid, playerid, passenger_seat, Float:new_x, Float:new_y, Float:new_z, Float:vel_x, Float:vel_y, Float:vel_z)
{
	#pragma unused vehicleid, playerid, passenger_seat, new_x, new_y, new_z, vel_x, vel_y, vel_z
	return 1;
}

static stock Assert(bool:cond, const msg[])
{
	if (!cond)
	{
		printf("[AEGIS FAIL] %s", msg);
		return 0;
	}
	return 1;
}

main()
{
	print("\n[omp_aegis v1.0.0] Running self-check...");

	Assert(Aegis_IsCheatEnabled(AEGIS_CHEAT_TRAILER_TROLL), "trailer troll enabled");
	Assert(Aegis_IsCheatEnabled(AEGIS_CHEAT_WALLSHOT), "wallshot enabled");
	Assert(Aegis_IsCheatEnabled(AEGIS_CHEAT_NOCLIP), "noclip enabled");
	Assert(Aegis_IsCheatEnabled(AEGIS_CHEAT_WATER_WALK), "water walk enabled");
	Aegis_SetCheatEnabled(AEGIS_CHEAT_AIMBOT, false);
	Assert(!Aegis_IsCheatEnabled(AEGIS_CHEAT_AIMBOT), "aimbot disabled");
	Aegis_SetCheatEnabled(AEGIS_CHEAT_AIMBOT, true);

	Aegis_SetCheatAction(AEGIS_CHEAT_CRASHER, AEGIS_ACTION_BAN);
	Assert(Aegis_GetCheatAction(AEGIS_CHEAT_CRASHER) == AEGIS_ACTION_BAN, "crasher action ban");

	Aegis_SetCheatMaxStrikes(AEGIS_CHEAT_RAPID_FIRE, 4);
	Assert(Aegis_GetCheatMaxStrikes(AEGIS_CHEAT_RAPID_FIRE) == 4, "rapid fire max strikes == 4");

	new name[32];
	Assert(Aegis_GetCheatName(AEGIS_CHEAT_TRAILER_TROLL, name) == 1, "cheat name valid");
	Assert(strcmp(name, "Trailer Troll / Crasher") == 0, "cheat name matches");

	Aegis_ResetPlayer(0);
	Aegis_ResetPlayer(1);

	// Per-player per-cheat bitmask toggle checks
	Assert(Aegis_IsPlayerCheatEnabled(0, AEGIS_CHEAT_SPEED_HACK), "p0 speed enabled by default");
	Assert(Aegis_IsPlayerCheatEnabled(1, AEGIS_CHEAT_SPEED_HACK), "p1 speed enabled by default");
	Aegis_SetPlayerCheatEnabled(0, AEGIS_CHEAT_SPEED_HACK, false);
	Assert(!Aegis_IsPlayerCheatEnabled(0, AEGIS_CHEAT_SPEED_HACK), "p0 speed disabled");
	Assert(Aegis_IsPlayerCheatEnabled(0, AEGIS_CHEAT_WALLSHOT), "p0 wallshot still enabled");
	Assert(Aegis_IsPlayerCheatEnabled(1, AEGIS_CHEAT_SPEED_HACK), "p1 speed unaffected by p0");
	Aegis_ResetPlayerCheatToggles(0);
	Assert(Aegis_IsPlayerCheatEnabled(0, AEGIS_CHEAT_SPEED_HACK), "p0 speed restored after reset");

	Aegis_QuarantinePlayer(0, true);
	Assert(Aegis_IsPlayerQuarantined(0), "quarantine active");
	Aegis_QuarantinePlayer(0, false);
	Assert(!Aegis_IsPlayerQuarantined(0), "quarantine cleared");

	Aegis_SetPlayerExempt(0, true);
	Assert(Aegis_IsPlayerExempt(0), "exempt true");
	Aegis_SetPlayerExempt(0, false);

	GivePlayerMoney(0, 5000);
	Assert(GetPlayerMoney(0) == 5000 && Aegis_GetPlayerMoney(0) == 5000, "authoritative money");
	ResetPlayerMoney(0);
	Assert(GetPlayerMoney(0) == 0, "money reset");

	SetPlayerHealth(0, 80.0, 50.0);
	SetPlayerArmour(0, 45.0);
	SetPlayerPos(0, 100.0, 200.0, 15.0);
	SetPlayerPosFindZ(0, 100.0, 200.0, 15.0);
	SetPlayerInterior(0, 0);
	SetPlayerVelocity(0, 0.0, 0.0, 0.0);
	GivePlayerWeapon(0, WEAPON_DEAGLE, 50);
	SetPlayerAmmo(0, WEAPON_DEAGLE, 40);
	ResetPlayerWeapons(0);
	SetPlayerSpecialAction(0, SPECIAL_ACTION_NONE);
	PutPlayerInVehicle(0, 1, 0);
	SetVehiclePos(1, 0.0, 0.0, 5.0);
	SetVehicleHealth(1, 900.0);
	RepairVehicle(1);
	SetVehicleVelocity(1, 0.0, 0.0, 0.0);
	SetSpawnInfo(0, 0, 0, 0.0, 0.0, 5.0, 0.0);
	SpawnPlayer(0);
	TogglePlayerSpectating(0, false);
	TogglePlayerControllable(0, true);
	Aegis_SetPlayerGrace(0, 1000);
	Aegis_ConfigureSky(5, 30000, 180, 1000, true, false);
	Assert(!Aegis_IsSkyActive(), "sky inactive in open.mp build");
	Assert(!Aegis_IsColAndreasReady(), "colandreas not initialized before OnGameModeInit");
	Assert(Aegis_GetPlayerStrikes(0, AEGIS_CHEAT_WEAPON) == 0, "initial strikes == 0");

	printf("[omp_aegis v1.0.0] Self-check complete (detected=%d).", g_DetectedCount);
}
