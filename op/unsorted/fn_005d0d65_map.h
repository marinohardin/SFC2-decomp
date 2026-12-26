//	fn_005d0d65_map.h: the map whose operator[] is 0x005d0d65.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d0d65_map_h
#define fn_005d0d65_map_h 1

#include <string>

struct fn_005d0d65_pair;
struct fn_005d0d65_result;

class fn_005d0d65_map
{
public:
	int& fn_005d0d65(const std::string& key);
	fn_005d0d65_result fn_005d0ed5(const fn_005d0d65_pair& value);
};

#endif // fn_005d0d65_map_h
