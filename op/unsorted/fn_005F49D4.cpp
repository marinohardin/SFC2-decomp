#include "Common/Thread/Optex.h"
#include "unsorted/fn_0060810e_entry.h"

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// MATCH-ONLY: the manifest reads a global's definition only without a parameter list.
#define DEFAULT_THREAD_USE fn_005d4c97()->DefaultThreadObjectUse()

#include "unsorted/g_00c39900_Owner.h"
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005f49a7
void fn_005f49a7()
{ atexit(fn_004bd431); }

// HYPOTHESIS: a global tMatrix at 0x00c39918; its name is not known.
// FUNCTION: STARFLEETOP 0x005f49b8
tMatrix g_00c39918;

// HYPOTHESIS: a static optex member, since its destructor is guarded; class and name are not known.
// FUNCTION: STARFLEETOP 0x005f4a01
// FUNCTION: STARFLEETOP 0x005f49f5
// FUNCTION: STARFLEETOP 0x005f49d4
tOptex g_00c39900_Owner::g_00c39900 = DEFAULT_THREAD_USE;

// HYPOTHESIS: the names of nine widgets, three each for three ships; they are variables, so VC6
// fills the table below at startup. The original's names are not known.
const char* g_0087894c = "RC_Ship_1";
const char* g_00878950 = "RC_Ship_2";
const char* g_00878954 = "RC_Ship_3";
const char* g_00878958 = "SD_Repair_Ship_1";
const char* g_0087895c = "SD_Repair_Ship_2";
const char* g_00878960 = "SD_Repair_Ship_3";
const char* g_00878964 = "SD_TradeIn_Ship_1";
const char* g_00878968 = "SD_TradeIn_Ship_2";
const char* g_0087896c = "SD_TradeIn_Ship_3";

// MATCH-ONLY: the manifest reads a global's definition only on one line and without braces.
#define SUPPLY_DOCK_ENTRIES \
{ \
	{ 0x11004, g_0087894c }, \
	{ 0x11005, g_00878950 }, \
	{ 0x11006, g_00878954 }, \
	{ 0x11007, "SD_ShipNameText_Ship_1" }, \
	{ 0x11008, "SD_ShipNameText_Ship_2" }, \
	{ 0x11009, "SD_ShipNameText_Ship_3" }, \
	{ 0x1100a, g_00878958 }, \
	{ 0x1100b, g_0087895c }, \
	{ 0x1100c, g_00878960 }, \
	{ 0x1100d, g_00878964 }, \
	{ 0x1100e, g_00878968 }, \
	{ 0x1100f, g_0087896c }, \
	{ 0x11010, "Admin_Current2" }, \
	{ 0x11011, "Admin_Max" }, \
	{ 0x11012, "Admin_Item_Cost" }, \
	{ 0x11013, "Admin_Total_Cost" }, \
	{ 0x11023, "FighterType1" }, \
	{ 0x11024, "FighterType2" }, \
	{ 0x11025, "FighterType3" }, \
	{ 0x11026, "FighterType4" }, \
	{ 0x11017, "Fighter_Current_1" }, \
	{ 0x11018, "Fighter_Current_2" }, \
	{ 0x11019, "Fighter_Current_3" }, \
	{ 0x1101a, "Fighter_Current_4" }, \
	{ 0x1101b, "Fighter_Cost_1" }, \
	{ 0x1101c, "Fighter_Cost_2" }, \
	{ 0x1101d, "Fighter_Cost_3" }, \
	{ 0x1101e, "Fighter_Cost_4" }, \
	{ 0x1101f, "Fighter_Total_1" }, \
	{ 0x11020, "Fighter_Total_2" }, \
	{ 0x11021, "Fighter_Total_3" }, \
	{ 0x11022, "Fighter_Total_4" }, \
	{ 0x11037, "Missiles_Current" }, \
	{ 0x11038, "Missiles_Max" }, \
	{ 0x11039, "Missiles_Item_Cost" }, \
	{ 0x1103a, "MissilesTotal_Cost" }, \
	{ 0x11043, "Missile_Type" }, \
	{ 0x11044, "Missile_Speed" }, \
	{ 0x11045, "Missile_Reloads" }, \
	{ 0x11046, "Marines_Current" }, \
	{ 0x11047, "Marines_Max" }, \
	{ 0x11048, "Marines_Item_Cost" }, \
	{ 0x11049, "MarinesTotal_Cost" }, \
	{ 0x1104c, "Mines_Current" }, \
	{ 0x1104d, "mines_Max" }, \
	{ 0x1104e, "Mines_Item_Cost" }, \
	{ 0x1104f, "MinesTotal_Cost" }, \
	{ 0x11052, "Parts_Current" }, \
	{ 0x11053, "Parts_Max" }, \
	{ 0x11054, "Parts_Item_Cost" }, \
	{ 0x11055, "PartsTotal_Cost" } \
}

// HYPOTHESIS: the supply dock's table of widget ids and names; the original's name is not known.
// FUNCTION: STARFLEETOP 0x005f4a21
fn_0060810e_entry g_00878978[] = SUPPLY_DOCK_ENTRIES;
