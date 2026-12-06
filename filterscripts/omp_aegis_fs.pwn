/**
 * ============================================================================
 * omp_aegis_fs.pwn - Standalone Filterscript for omp-aegis v1.1.0
 *
 * Maintainer: RaihanPrnwd
 * Repository: https://github.com/RaihanPrnwd/omp-aegis
 * License: MIT
 *
 * Notes:
 *   - For full automatic ALS native hooking (GivePlayerMoney, GivePlayerWeapon,
 *     SetPlayerPos, etc.), including <omp_aegis> directly in your gamemode is
 *     recommended.
 *   - When used as a standalone filterscript, RakNet pre-engine firewall,
 *     weapon-config combat validation, ColAndreas 3D raycasts, and SKY C++
 *     hardening run out-of-the-box. Use the exported AegisFS_* remote publics
 *     (via CallRemoteFunction) if your gamemode needs to sync custom teleports,
 *     weapons, or admin exemptions into this filterscript.
 * ============================================================================
 */

#define FILTERSCRIPT

#include <open.mp>
#include <Pawn.RakNet>
#include <colandreas>
#include <weapon-config>

// Optional compile-time tuning before including omp_aegis
#define AEGIS_MAX_PING                      (350)
#define AEGIS_DEFAULT_GRACE_MS              (2000)

#include <omp_aegis>

// Color palette
#define AEGIS_COLOR_ALERT                   (0xFF4444FF)
#define AEGIS_COLOR_INFO                    (0x33CCFFFF)
#define AEGIS_COLOR_OK                      (0x44DD66FF)
#define AEGIS_COLOR_WARN                    (0xFFAA33FF)

// Exported remote bridges for gamemodes calling into this filterscript
forward AegisFS_ExemptPlayer(playerid, bool:exempt);
forward AegisFS_GrantGrace(playerid, ms);
forward AegisFS_QuarantinePlayer(playerid, bool:toggle);
forward AegisFS_SetCheatEnabled(cheatId, bool:enabled);
forward AegisFS_SetPlayerCheatEnabled(playerid, cheatId, bool:enabled);
forward AegisFS_ResetPlayerCheats(playerid);

public OnFilterScriptInit()
{
	print("============================================================");
	printf("  omp-aegis Filterscript v%s loaded (by RaihanPrnwd)", AEGIS_VERSION);
	printf("  ColAndreas 3D Raycast : %s", Aegis_IsColAndreasReady() ? "ACTIVE" : "DISABLED (missing .cadb)");
	printf("  SKY C++ Hardening     : %s", Aegis_IsSkyActive() ? "ACTIVE" : "INACTIVE (open.mp / Pawn.RakNet mode)");
	print("============================================================");

	// Disable C-bug globally via weapon-config bridge
	Aegis_SetCbugAllowed(false);

	// In standalone filterscript mode, gamemode money/weapon natives are not
	// automatically ALS-hooked across AMX boundaries. Default them to WARN
	// unless your gamemode syncs them via CallRemoteFunction or includes omp_aegis directly.
	Aegis_SetCheatAction(AEGIS_CHEAT_MONEY, AEGIS_ACTION_WARN);
	Aegis_SetCheatAction(AEGIS_CHEAT_WEAPON, AEGIS_ACTION_WARN);
	Aegis_SetCheatAction(AEGIS_CHEAT_AMMO, AEGIS_ACTION_WARN);
	return 1;
}

public OnFilterScriptExit()
{
	print("[omp-aegis] Filterscript unloaded.");
	return 1;
}

public OnPlayerConnect(playerid)
{
	if (IsPlayerAdmin(playerid))
	{
		Aegis_SetPlayerExempt(playerid, true);
	}
	return 1;
}

public OnAegisCheatDetected(playerid, AEGIS_CHEAT:cheat, strikes, maxStrikes, const details[])
{
	new playerName[MAX_PLAYER_NAME], cheatName[32], msg[144];
	GetPlayerName(playerid, playerName, sizeof(playerName));
	Aegis_GetCheatName(cheat, cheatName, sizeof(cheatName));

	printf("[omp-aegis] %s (ID:%d) | %s | Strike %d/%d | %s", playerName, playerid, cheatName, strikes, maxStrikes, details);

	format(msg, sizeof(msg), "[Aegis] %s (%d) flagged: %s (%d/%d) [%s]", playerName, playerid, cheatName, strikes, maxStrikes, details);
	for (new i = 0; i < MAX_PLAYERS; i++)
	{
		if (IsPlayerConnected(i) && IsPlayerAdmin(i))
		{
			SendClientMessage(i, AEGIS_COLOR_ALERT, msg);
		}
	}

	if (strikes >= maxStrikes)
	{
		new AEGIS_ACTION:act = Aegis_GetCheatAction(cheat);
		if (act == AEGIS_ACTION_KICK || act == AEGIS_ACTION_BAN)
		{
			format(msg, sizeof(msg), "[Aegis] You were removed for suspected %s.", cheatName);
			SendClientMessage(playerid, AEGIS_COLOR_ALERT, msg);
		}
	}

	return 1; // Allow Aegis to execute configured action (revert/kick/ban + quarantine)
}

// ----------------------------------------------------------------------------
// Remote Call Bridges (for gamemodes using CallRemoteFunction)
// ----------------------------------------------------------------------------

public AegisFS_ExemptPlayer(playerid, bool:exempt)
{
	return Aegis_SetPlayerExempt(playerid, exempt);
}

public AegisFS_GrantGrace(playerid, ms)
{
	return Aegis_SetPlayerGrace(playerid, ms);
}

public AegisFS_QuarantinePlayer(playerid, bool:toggle)
{
	return Aegis_QuarantinePlayer(playerid, toggle);
}

public AegisFS_SetCheatEnabled(cheatId, bool:enabled)
{
	return Aegis_SetCheatEnabled(AEGIS_CHEAT:cheatId, enabled);
}

public AegisFS_SetPlayerCheatEnabled(playerid, cheatId, bool:enabled)
{
	return Aegis_SetPlayerCheatEnabled(playerid, AEGIS_CHEAT:cheatId, enabled);
}

public AegisFS_ResetPlayerCheats(playerid)
{
	return Aegis_ResetPlayerCheatToggles(playerid);
}

// ----------------------------------------------------------------------------
// Built-In RCON Admin Commands (zero external command processor required)
// ----------------------------------------------------------------------------

public OnPlayerCommandText(playerid, cmdtext[])
{
	if (!IsPlayerAdmin(playerid))
	{
		return 0;
	}

	if (strcmp(cmdtext, "/aegis", true) == 0)
	{
		SendClientMessage(playerid, AEGIS_COLOR_INFO, "--- omp-aegis v1.1.0 Admin Commands ---");
		SendClientMessage(playerid, -1, "/aegisstatus - View subsystem status (RakNet, weapon-config, ColAndreas, SKY)");
		SendClientMessage(playerid, -1, "/aegisexempt <playerid> - Toggle anti-cheat exemption for a player");
		SendClientMessage(playerid, -1, "/aegisquarantine <playerid> - Toggle instant sync quarantine for a player");
		SendClientMessage(playerid, -1, "/aegistoggle <cheatId 0-25> - Enable/disable a specific cheat module globally");
		SendClientMessage(playerid, -1, "/aegisptoggle <playerid> <cheatId 0-25> - Enable/disable a cheat for 1 player");
		SendClientMessage(playerid, -1, "/aegiscbug <0|1> - Disable (0) or allow (1) C-bug globally");
		return 1;
	}

	if (strcmp(cmdtext, "/aegisstatus", true) == 0)
	{
		new msg[128];
		format(msg, sizeof(msg), "[Aegis v%s] RakNet: ON | weapon-config: ON | ColAndreas: %s | SKY: %s",
			AEGIS_VERSION,
			Aegis_IsColAndreasReady() ? "ON" : "OFF",
			Aegis_IsSkyActive() ? "ON" : "OFF"
		);
		SendClientMessage(playerid, AEGIS_COLOR_OK, msg);
		return 1;
	}

	if (strcmp(cmdtext, "/aegisexempt ", true, 13) == 0)
	{
		new target = strval(cmdtext[13]);
		if (!IsPlayerConnected(target))
		{
			SendClientMessage(playerid, AEGIS_COLOR_WARN, "[Aegis] Invalid or offline player ID.");
			return 1;
		}
		new bool:nextState = !Aegis_IsPlayerExempt(target);
		Aegis_SetPlayerExempt(target, nextState);

		new msg[96];
		format(msg, sizeof(msg), "[Aegis] Player %d exemption is now: %s", target, nextState ? "EXEMPT" : "MONITORED");
		SendClientMessage(playerid, AEGIS_COLOR_OK, msg);
		return 1;
	}

	if (strcmp(cmdtext, "/aegisquarantine ", true, 17) == 0)
	{
		new target = strval(cmdtext[17]);
		if (!IsPlayerConnected(target))
		{
			SendClientMessage(playerid, AEGIS_COLOR_WARN, "[Aegis] Invalid or offline player ID.");
			return 1;
		}
		new bool:nextState = !Aegis_IsPlayerQuarantined(target);
		Aegis_QuarantinePlayer(target, nextState);

		new msg[96];
		format(msg, sizeof(msg), "[Aegis] Player %d sync quarantine is now: %s", target, nextState ? "QUARANTINED" : "RELEASED");
		SendClientMessage(playerid, AEGIS_COLOR_OK, msg);
		return 1;
	}

	if (strcmp(cmdtext, "/aegistoggle ", true, 13) == 0)
	{
		new cid = strval(cmdtext[13]);
		if (cid < 0 || cid >= AEGIS_CHEAT_COUNT)
		{
			SendClientMessage(playerid, AEGIS_COLOR_WARN, "[Aegis] Cheat ID must be between 0 and 25.");
			return 1;
		}
		new AEGIS_CHEAT:cheat = AEGIS_CHEAT:cid;
		new bool:nextState = !Aegis_IsCheatEnabled(cheat);
		Aegis_SetCheatEnabled(cheat, nextState);

		new cname[32], msg[112];
		Aegis_GetCheatName(cheat, cname, sizeof(cname));
		format(msg, sizeof(msg), "[Aegis] Module #%d (%s): %s", cid, cname, nextState ? "ENABLED" : "DISABLED");
		SendClientMessage(playerid, AEGIS_COLOR_OK, msg);
		return 1;
	}

	if (strcmp(cmdtext, "/aegisptoggle ", true, 14) == 0)
	{
		new spacePos = strfind(cmdtext, " ", false, 14);
		if (spacePos == -1 || cmdtext[spacePos + 1] == EOS)
		{
			SendClientMessage(playerid, AEGIS_COLOR_WARN, "[Aegis] Usage: /aegisptoggle <playerid> <cheatId 0-25>");
			return 1;
		}
		new target = strval(cmdtext[14]);
		new cid = strval(cmdtext[spacePos + 1]);
		if (!IsPlayerConnected(target))
		{
			SendClientMessage(playerid, AEGIS_COLOR_WARN, "[Aegis] Invalid or offline player ID.");
			return 1;
		}
		if (cid < 0 || cid >= AEGIS_CHEAT_COUNT)
		{
			SendClientMessage(playerid, AEGIS_COLOR_WARN, "[Aegis] Cheat ID must be between 0 and 25.");
			return 1;
		}
		new AEGIS_CHEAT:cheat = AEGIS_CHEAT:cid;
		new bool:nextState = !Aegis_IsPlayerCheatEnabled(target, cheat);
		Aegis_SetPlayerCheatEnabled(target, cheat, nextState);

		new cname[32], msg[128];
		Aegis_GetCheatName(cheat, cname, sizeof(cname));
		format(msg, sizeof(msg), "[Aegis] Player %d | Module #%d (%s): %s", target, cid, cname, nextState ? "ENABLED" : "DISABLED");
		SendClientMessage(playerid, AEGIS_COLOR_OK, msg);
		return 1;
	}

	if (strcmp(cmdtext, "/aegiscbug ", true, 11) == 0)
	{
		new bool:allow = (strval(cmdtext[11]) != 0);
		Aegis_SetCbugAllowed(allow);

		new msg[64];
		format(msg, sizeof(msg), "[Aegis] Global C-bug is now: %s", allow ? "ALLOWED" : "BLOCKED");
		SendClientMessage(playerid, AEGIS_COLOR_OK, msg);
		return 1;
	}

	return 0;
}
