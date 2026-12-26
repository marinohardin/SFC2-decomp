#if !defined( tJobManager_h )
#define tJobManager_h

// The SDK's job manager, whose instantiations of the access templates are the copies the
// executable keeps for the ones used here.
// HYPOTHESIS: the category's contents; only its name is used.
class tJobManager
{
public:
	class tJob;
	class tJobCategory
	{
	public:
		int field_00;
	};
};

#endif
