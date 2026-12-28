//	fn_0057f84d_map.h
//
//	The function of this class is in unsorted/fn_0057F000.cpp.
//
#if !defined( fn_0057f84d_map_h )
#define fn_0057f84d_map_h

// HYPOTHESIS: the operator[] of a map with a float value, whose tree insert is folded with the
// one of the map of int to long (0x0057f946); the key type is not known.
class fn_0057f84d_map
{
public:
	float& fn_0057f84d( const int& key );
};

#endif
