//	fn_00439afa_Object.h: the object 0x00439afa builds from a ship (fn_00439AFA.cpp defines it).
// Evidence:  calls (original name and file unknown)

#ifndef fn_00439afa_Object_h
#define fn_00439afa_Object_h 1

#include <string>

class fn_004e2b02_ship_type;

// HYPOTHESIS: what 0x00439afa constructs from a ship; neither its name nor what it is for is
// recovered. Members after the string, if any, and +0x14 are not known.
struct fn_00439afa_Object
{
    fn_00439afa_Object(fn_004e2b02_ship_type *param_1);

    float field_00;
    float field_04;
    float field_08;
    float field_0c;
    int field_10;
    int field_14;
    std::string field_18;
};

#endif	// fn_00439afa_Object_h
