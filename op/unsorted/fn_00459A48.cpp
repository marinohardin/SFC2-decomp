// Unit:      unsorted/fn_00459A48.cpp
// Profile:   game-release (harness/units.json)

#include "unsorted/tApplication.h"
#include "unsorted/fn_0045cade_object.h"
#include "unsorted/fn_0045cbfa_list.h"
#include "unsorted/fn_0045d459_Object.h"
#include "unsorted/fn_0090bed8_type.h"
#include <stdio.h>
#include <map>

extern int g_00842c70;	// the ShowNetCommands setting; negative until it is read
extern int g_00842c74;	// the StoreNetCommands setting; negative until it is read
extern int g_00842c78;	// the time of the last update of cmdStats.txt; negative until the first call
extern double g_00c7c148;	// the current time

// HYPOTHESIS: writes the counts to the file; the key and value types are not known beyond their size.
void fn_00459c26(std::map<int, int>* counts, FILE* file);

// FUNCTION: STARFLEETOP 0x00459a48
void fn_00459a48()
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

		static std::map<int, int> total;
		int totalCount = *((fn_0045cade_object*)&total)->fn_0045cade((char*)&command);
		*((fn_0045cade_object*)&total)->fn_0045cade((char*)&command) = totalCount + 1;
		static std::map<int, int> recent;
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
