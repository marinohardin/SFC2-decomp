//	unsorted/fn_005c97df_owner.h
//
//	The function of this class is in unsorted/fn_005C9000.cpp.

#if !defined( fn_005c97df_owner_h )
#define fn_005c97df_owner_h

// HYPOTHESIS: the owner is unknown; the shape is the only evidence.
class fn_0055e1fd_elem
{
public:
	bool * fn_0055e1fd(int);
};

class fn_005c97df_owner
{
public:
	void fn_005c97df(int a1);

	char	pad00[0x120];
	fn_0055e1fd_elem	m_120;
};

#endif
