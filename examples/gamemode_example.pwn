/**
 * ============================================================================
 * aegis_example.pwn - Complete Server-Side Gamemode Example for omp-aegis v1.1.0
 *
 * Maintainer: RaihanPrnwd
 * Repository: https://github.com/RaihanPrnwd/omp-aegis
 * License: MIT
 *
 * Demonstrates:
 *   1. Proper #include ordering (<open.mp>, <Pawn.RakNet>, <colandreas>,
 *      <weapon-config>, <omp_aegis>)
 *   2. Compile-time threshold customization (#define AEGIS_*)
 *   3. Runtime policy tuning (actions, max strikes, C-bug control)
 *   4. Handling OnAegisCheatDetected (admin broadcast, logging, override)
 *   5. Authoritative server calls (money, weapons, teleports, vehicles, heal)
 *      working seamlessly with zero false positives via ALS hooks
 * ============================================================================
 */

#include <open.mp>
#include <Pawn.RakNet>
#include <colandreas>
#include <weapon-config>

// Optional: override defaults BEFORE including <omp_aegis>
#define AEGIS_MAX_PING                      (350)
#define AEGIS_DEFAULT_GRACE_MS              (2000)
#define AEGIS_STRIKE_DECAY_MS               (30000)
#define AEGIS_COL_WORLD_ZERO_ONLY           (1)

#include <omp_aegis>

#define COLOR_ALERT                         (0xFF4444FF)
#define COLOR_INFO                          (0x33CCFFFF)
#define COLOR_SUCCESS                       (0x44DD66FF)

main()
{
	print("------------------------------------------------------------");
	print("  omp-aegis v1.1.0 - Server-Side Gamemode Example");
	print("  https://github.com/RaihanPrnwd/omp-aegis");
	print("------------------------------------------------------------");
}

public OnGameModeInit()
{
	SetGameModeText("omp-aegis v1.1.0 Demo");
	AddPlayerClass(0, 1958.3783, 1343.1572, 15.3746, 269.1425, WEAPON_FIST, 0, WEAPON_FIST, 0, WEAPON_FIST, 0);

	// 1. Configure weapon-config C-bug enforcement through Aegis
	Aegis_SetCbugAllowed(false);

	// 2. Customize detection policies per cheat module
	Aegis_SetCheatAction(AEGIS_CHEAT_CRASHER, AEGIS_ACTION_BAN);
	Aegis_SetCheatMaxStrikes(AEGIS_CHEAT_CRASHER, 1);

	Aegis_SetCheatAction(AEGIS_CHEAT_MONEY, AEGIS_ACTION_REVERT);
	Aegis_SetCheatAction(AEGIS_CHEAT_WALLSHOT, AEGIS_ACTION_KICK);
	Aegis_SetCheatMaxStrikes(AEGIS_CHEAT_WALLSHOT, 3);

	Aegis_SetCheatAction(AEGIS_CHEAT_AIMBOT, AEGIS_ACTION_KICK);
	Aegis_SetCheatMaxStrikes(AEGIS_CHEAT_AIMBOT, 4);

	// 3. Report active defense layers on startup
	printf("[Example] Aegis v%s ready | ColAndreas=%s | SKY=%s",
		AEGIS_VERSION,
		Aegis_IsColAndreasReady() ? "ACTIVE" : "OFF (missing ColAndreas.cadb)",
		Aegis_IsSkyActive() ? "ACTIVE" : "OFF (open.mp mode)"
	);
	return 1;
}

public OnPlayerConnect(playerid)
{
	SendClientMessage(playerid, COLOR_INFO, "Protected by omp-aegis v1.1.0. Type /help to test server-authorized actions.");
	return 1;
}

public OnPlayerSpawn(playerid)
{
	// All standard natives are automatically ALS-hooked by omp-aegis & weapon-config
	SetPlayerPos(playerid, 1958.3783, 1343.1572, 15.3746);
	SetPlayerHealth(playerid, 100.0, 50.0); // weapon-config server-side HP + Armour
	GivePlayerMoney(playerid, 1000);
	GivePlayerWeapon(playerid, WEAPON_DEAGLE, 50);
	GivePlayerWeapon(playerid, WEAPON_M4, 150);
	return 1;
}

public OnAegisCheatDetected(playerid, AEGIS_CHEAT:cheat, strikes, maxStrikes, const details[])
{
	new name[MAX_PLAYER_NAME], cheatName[32], logMsg[144];
	GetPlayerName(playerid, name, sizeof(name));
	Aegis_GetCheatName(cheat, cheatName, sizeof(cheatName));

	printf("[Aegis-Alert] %s (ID:%d) | %s (%d/%d) | %s", name, playerid, cheatName, strikes, maxStrikes, details);

	// Notify online RCON admins
	format(logMsg, sizeof(logMsg), "[Aegis] %s (%d) -> %s (%d/%d) [%s]", name, playerid, cheatName, strikes, maxStrikes, details);
	for (new i = 0; i < MAX_PLAYERS; i++)
	{
		if (IsPlayerConnected(i) && IsPlayerAdmin(i))
		{
			SendClientMessage(i, COLOR_ALERT, logMsg);
		}
	}

	// Example: notify player right before kick/ban triggers
	if (strikes >= maxStrikes)
	{
		new AEGIS_ACTION:action = Aegis_GetCheatAction(cheat);
		if (action == AEGIS_ACTION_KICK || action == AEGIS_ACTION_BAN)
		{
			format(logMsg, sizeof(logMsg), "[Aegis] Disconnected for suspected %s.", cheatName);
			SendClientMessage(playerid, COLOR_ALERT, logMsg);
		}
	}

	// Return 1 to let Aegis apply the configured action (revert/kick/ban + quarantine).
	// Return 0 if you want to handle the punishment yourself and suppress Aegis's default action.
	return 1;
}

public OnPlayerCommandText(playerid, cmdtext[])
{
	if (strcmp(cmdtext, "/help", true) == 0)
	{
		SendClientMessage(playerid, COLOR_INFO, "Demo commands: /gear, /tp, /car, /heal, /jetpack, /togglespeed, /aegisinfo, /adminexempt");
		return 1;
	}

	// Legitimate weapon + money grant (tracked automatically by Aegis)
	if (strcmp(cmdtext, "/gear", true) == 0)
	{
		GivePlayerMoney(playerid, 2500);
		GivePlayerWeapon(playerid, WEAPON_SHOTGUN, 30);
		SendClientMessage(playerid, COLOR_SUCCESS, "[Demo] Granted $2500 and Shotgun (30 ammo) safely.");
		return 1;
	}

	// Legitimate server teleport (grace window granted automatically)
	if (strcmp(cmdtext, "/tp", true) == 0)
	{
		SetPlayerPos(playerid, 1481.0, -1771.0, 18.8);
		SendClientMessage(playerid, COLOR_SUCCESS, "[Demo] Teleported to Los Santos Pershing Square safely.");
		return 1;
	}

	// Legitimate vehicle spawn + warp (authorized driver entry automatically)
	if (strcmp(cmdtext, "/car", true) == 0)
	{
		new Float:x, Float:y, Float:z, Float:a;
		GetPlayerPos(playerid, x, y, z);
		GetPlayerFacingAngle(playerid, a);
		new vid = CreateVehicle(411, x + 2.0, y, z + 0.5, a, -1, -1, 600);
		PutPlayerInVehicle(playerid, vid, 0);
		RepairVehicle(vid);
		SendClientMessage(playerid, COLOR_SUCCESS, "[Demo] Spawned Infernus and entered safely.");
		return 1;
	}

	// Legitimate server heal via weapon-config
	if (strcmp(cmdtext, "/heal", true) == 0)
	{
		SetPlayerHealth(playerid, 100.0, 100.0);
		SendClientMessage(playerid, COLOR_SUCCESS, "[Demo] Restored 100 HP and 100 Armour via weapon-config.");
		return 1;
	}

	// Legitimate server jetpack (tracked automatically by Aegis)
	if (strcmp(cmdtext, "/jetpack", true) == 0)
	{
		SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USEJETPACK);
		SendClientMessage(playerid, COLOR_SUCCESS, "[Demo] Server-authorized Jetpack equipped.");
		return 1;
	}

	// Toggle a single cheat module for this specific player (other 25 checks stay active!)
	if (strcmp(cmdtext, "/togglespeed", true) == 0)
	{
		new bool:nextState = !Aegis_IsPlayerCheatEnabled(playerid, AEGIS_CHEAT_SPEED_HACK);
		Aegis_SetPlayerCheatEnabled(playerid, AEGIS_CHEAT_SPEED_HACK, nextState);
		SendClientMessage(playerid, COLOR_SUCCESS, nextState ? "[Aegis] Speed Hack check ENABLED for you." : "[Aegis] Speed Hack check DISABLED for you (other checks stay active).");
		return 1;
	}

	// Inspect current Aegis status
	if (strcmp(cmdtext, "/aegisinfo", true) == 0)
	{
		new msg[128];
		format(msg, sizeof(msg), "[Aegis v%s] Money=$%d | Exempt=%s | ColAndreas=%s | SKY=%s",
			AEGIS_VERSION,
			GetPlayerMoney(playerid),
			Aegis_IsPlayerExempt(playerid) ? "YES" : "NO",
			Aegis_IsColAndreasReady() ? "ON" : "OFF",
			Aegis_IsSkyActive() ? "ON" : "OFF"
		);
		SendClientMessage(playerid, COLOR_INFO, msg);
		return 1;
	}

	// Toggle RCON admin exemption
	if (strcmp(cmdtext, "/adminexempt", true) == 0)
	{
		if (!IsPlayerAdmin(playerid))
		{
			SendClientMessage(playerid, COLOR_ALERT, "[Demo] RCON admin required.");
			return 1;
		}
		new bool:nextState = !Aegis_IsPlayerExempt(playerid);
		Aegis_SetPlayerExempt(playerid, nextState);
		SendClientMessage(playerid, COLOR_SUCCESS, nextState ? "[Aegis] You are now exempt from checks." : "[Aegis] Anti-cheat monitoring re-enabled.");
		return 1;
	}

	return 0;
}
