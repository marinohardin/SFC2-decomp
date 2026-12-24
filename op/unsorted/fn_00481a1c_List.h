//	fn_00481a1c_List.h: the list of ship types, as the units of 0x00481a1c and 0x004bce26 see it.

#ifndef fn_00481a1c_List_h
#define fn_00481a1c_List_h 1

class tShipSpecs;

// HYPOTHESIS: the global list of ship types at 0x008949a0 (declared locally in other units too);
// 0x0040a6cd fills a buffer with up to 0x80 names of 0x20 bytes for two ids and returns how many it
// stored, and 0x0040a621 reads the specs of a named type.
class fn_00481a1c_List
{
public:
	bool fn_0040a621( const char *name, tShipSpecs *specs );
	int fn_0040a6cd( int a, int b, char *buffer, int maxCount, int elementSize );
	char	fPad_00[0x14];
};

#endif	// fn_00481a1c_List_h
