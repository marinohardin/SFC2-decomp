class tControlMgr
{
public:
	class tEntityControlCreator;
};

// HYPOTHESIS: slot names, parameter types and the link member; slot 0 is the destructor.
class tControlMgr::tEntityControlCreator
{
public:
	virtual ~tEntityControlCreator();
	virtual void *vfunction1(void *a);
	virtual char *vfunction2();

	tEntityControlCreator *m04;
};

// HYPOTHESIS: the head of the list of creators.
extern tControlMgr::tEntityControlCreator *g_008e07d0;

int fn_0040f9ea(char *a, char *b);

// HYPOTHESIS: __stdcall (the original pops both arguments); it may be a member that ignores this.
// FUNCTION: STARFLEETOP 0x0040fda6
void * __stdcall fn_0040fda6(void *a, char *name)
{
	for (tControlMgr::tEntityControlCreator *p = g_008e07d0; p; p = p->m04)
	{
		if (fn_0040f9ea(p->vfunction2(), name) == 0)
			return p->vfunction1(a);
	}
	return 0;
}
