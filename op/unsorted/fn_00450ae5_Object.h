//	fn_00450ae5_Object.h: the class 0x00450ae5 is claimed on.
// Evidence:  page (functions with no unit or class evidence; original file unknown)

#ifndef fn_00450ae5_Object_h
#define fn_00450ae5_Object_h 1

// HYPOTHESIS: this is tShuttleBaySystem, whose four ints field_138 sit at the same offset:
// 0x00515a29 calls the method on the shuttle bay. The method is claimed under this name.
class fn_00450ae5_Object
{
public:
	int fn_00450ae5( int index );

	char	pad00[0x138];
	int		m_138[1];
};

#endif	// fn_00450ae5_Object_h
