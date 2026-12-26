#if !defined( tJobManager_h )
#define tJobManager_h

// The SDK's job manager, whose instantiations of the access templates are the copies the
// executable keeps for the ones used here.
// HYPOTHESIS: the contents of the job and the category; only their names are used.
class tJobManager
{
public:
	class tJob
	{
	public:
		int field_00;
	};
	class tJobCategory
	{
	public:
		int field_00;
	};
};

#endif
