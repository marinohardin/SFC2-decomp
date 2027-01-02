// Unit:      unsorted/fn_00459A48.cpp
// Profile:   game-release (harness/units.json)

#include "unsorted/tApplication.h"
#include "unsorted/fn_0045cade_object.h"
#include "unsorted/fn_0045cbfa_list.h"
#include "unsorted/fn_0045d459_Object.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_0090bed8_type.h"
#include <stdio.h>

#include "unsorted/fn_0045cabb_map.h"

extern int g_00842c70;	// the ShowNetCommands setting; negative until it is read
extern int g_00842c74;	// the StoreNetCommands setting; negative until it is read
extern int g_00842c78;	// the time of the last update of cmdStats.txt; negative until the first call
extern double g_00c7c148;	// the current time

// Writes the count of each network command to the file.
void fn_00459c26(std::map<long, int>* counts, FILE* file);
// 0x00458b0c hands it the command, which it does not read.
// FUNCTION: STARFLEETOP 0x00459a48
void fn_00459a48(int)
{
	if (g_00842c70 < 0)
		g_00842c70 = g_p008cc580->vfunction5("Debug", "ShowNetCommands", 0) != 0;
}

// HYPOTHESIS: the argument is the network command's number; the two maps count the commands since
// the start and since the last update.
// MATCH-ONLY: the casts name the map's operator[] (0x0045cade) and clear (0x0045cbfa) as they are claimed.
// FUNCTION: STARFLEETOP 0x00459a74
void fn_00459a74(int command)
{
	if (g_00842c74 < 0)
		g_00842c74 = g_p008cc580->vfunction5("Debug", "StoreNetCommands", 0);
	if (g_00842c74 != 0)
	{
		if (g_00842c78 < 0)
			g_00842c78 = g_00c7c148;

		static std::map<long, int> total;
		int totalCount = *((fn_0045cade_object*)&total)->fn_0045cade((char*)&command);
		*((fn_0045cade_object*)&total)->fn_0045cade((char*)&command) = totalCount + 1;
		static std::map<long, int> recent;
		int recentCount = *((fn_0045cade_object*)&recent)->fn_0045cade((char*)&command);
		*((fn_0045cade_object*)&recent)->fn_0045cade((char*)&command) = recentCount + 1;

		// MATCH-ONLY: the assignment inside the comparison makes VC6 load the time on its own (fcompp).
		double now;
		if (g_00842c78 + 10000000 < (now = g_00c7c148))
		{
			FILE* file = fopen("cmdStats.txt", "w+");
			if (file != 0)
			{
				fprintf(file, "****************************************\n");
				fprintf(file, "packets statistics since last update\n");
				fprintf(file, "****************************************\n");
				fn_00459c26(&recent, file);
				((fn_0045cbfa_list*)&recent)->fn_0045cbfa();
				int time = ((fn_0045d459_Object*)&g_0090bed8)->fn_0045d50a();
				fprintf(file, "****************************************\n");
				fprintf(file, "packets statistics at game time: %d\n", time);
				fprintf(file, "****************************************\n");
				fn_00459c26(&total, file);
				fclose(file);
				g_00842c78 = g_00c7c148;
			}
		}
	}
}

// HYPOTHESIS: the map is a std::map keyed by the command's number; its tree is reached through the
// class whose iterator step is claimed (0x0052e144). The original leaves the name unset for an
// unknown command: the text goes to the buffer, which is never printed.
// FUNCTION: STARFLEETOP 0x00459c26
void fn_00459c26(std::map<long, int>* counts, FILE* file)
{
	fn_0052e000_tree* tree = (fn_0052e000_tree*)counts;
	for (fn_0052e144_Iterator it(tree->m_head->left); it.ptr != tree->m_head; it.fn_0052e144())
	{
		char buffer[50];
		const char* name;
		switch (it.ptr->value.key)
		{
			case 0:		name = "kAddPlayer: "; break;
			case 1:		name = "kAdjustSpeedAbs: "; break;
			case 2:		name = "kAdjustSpeedRel: "; break;
			case 3:		name = "kBreakDown: "; break;
			case 4:		name = "kCorrectPos: "; break;
			case 5:		name = "kCaptureShip: "; break;
			case 6:		name = "kCreateDirect: "; break;
			case 8:		name = "kCreateESG: "; break;
			case 9:
			case 10:	name = "kCreatePhysicalEntity: "; break;
			case 11:	name = "kCreateSeeker: "; break;
			case 12:	name = "kCreateSeekerAtPoint: "; break;
			case 13:	name = "kCreateShipFromSpec: "; break;
			case 14:	name = "kCreateTractor: "; break;
			case 15:	name = "kDamage: "; break;
			case 16:	name = "kEnableShipModeChange: "; break;
			case 17:	name = "kTractorChangeMessage: "; break;
			case 20:	name = "kFireWeapons: "; break;
			case 18:	name = "kEndGame: "; break;
			case 19:	name = "kEscortCommands: "; break;
			case 21:	name = "kKillEntity: "; break;
			case 22:	name = "kHoldPosition: "; break;
			case 23:	name = "kLayMine: "; break;
			case 24:	name = "kMoveInDirection: "; break;
			case 25:	name = "kMoveTo: "; break;
			case 26:	name = "kOrbit: "; break;
			case 27:	name = "kPlayerNumber: "; break;
			case 29:	name = "kSelectTarget: "; break;
			case 30:	name = "kSetEnityRange: "; break;
			case 31:	name = "kSetGameSpeed: "; break;
			case 33:	name = "kSlam: "; break;
			case 34:	name = "kStop: "; break;
			case 35:	name = "kTransportBomb: "; break;
			case 36:	name = "kTransportMen: "; break;
			case 37:	name = "kTimeAdjust: "; break;
			case 38:	name = "kUpdateInternals: "; break;
			case 39:	name = "kDeepScan: "; break;
			case 40:	name = "kSelectMap: "; break;
			case 32:	name = "kSetTurnAndFireSpeed: "; break;
			case 41:	name = "kSetPlayerReady: "; break;
			case 42:	name = "kAICalculation: "; break;
			case 43:	name = "kSetPlayerTeam: "; break;
			case 45:	name = "kSetPlayerColor: "; break;
			case 52:	name = "kSetPlayerRace: "; break;
			case 46:	name = "kSetPlayerFleetInfo: "; break;
			case 47:	name = "kPlayerInfo: "; break;
			case 48:	name = "kSessionChat: "; break;
			case 50:	name = "kRejectPlayer: "; break;
			case 54:	name = "kSetPlayerBPVLimit: "; break;
			case 49:	name = "kReadyToStart: "; break;
			case 55:	name = "KChangeHost: "; break;
			case 51:	name = "kAIChangeTeamRelationshipToWar: "; break;
			case 60:	name = "kCreateMissionMap: "; break;
			case 61:	name = "kSetPlayerShipID: "; break;
			case 62:	name = "kShipTargetable: "; break;
			case 63:	name = "kShipCanTarget:"; break;
			case 65:	name = "kTeamScriptDescription:"; break;
			case 66:	name = "kShipScriptDescription:"; break;
			case 67:	name = "kTeamReady:"; break;
			case 81:	name = "kSendMapInfo:"; break;
			case 44:	name = "kSetPlayerTag:"; break;
			case 57:	name = "kReadyPolling:"; break;
			case 82:	name = "kSetShipPlayerControlled:"; break;
			case 59:	name = "kScriptEvent:"; break;
			case 70:	name = "kSetCommButton:"; break;
			case 80:	name = "kMissionEnd:"; break;
			case 71:	name = "kResetDebriefing:"; break;
			case 72:	name = "kDebriefingMessage:"; break;
			case 73:	name = "kPlayerStatusChange:"; break;
			case 108:	name = "kCueRecording"; break;
			case 103:	name = "kSendVoice:"; break;
			default:	sprintf(buffer, "Undefined NetMsg-- id: %d", it.ptr->value.key); break;
		}
		fprintf(file, "%s %d\n", name, it.ptr->value.m_04);
	}
	fprintf(file, "\n\n");
}

// The exit-time destructors the compiler makes for the two static maps of 0x00459a74: recent, then
// total.

// FUNCTION: STARFLEETOP 0x0045a0c3 _$E3

// FUNCTION: STARFLEETOP 0x0045a0cd _$E2

// The library's map destructor, which the two static maps of 0x00459a74 use.
// FUNCTION: STARFLEETOP 0x0045a0d7 ??1?$map@JHU?$less@J@std@@V?$allocator@H@2@@std@@QAE@XZ
