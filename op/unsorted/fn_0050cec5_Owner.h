#if !defined( fn_0050cec5_Owner_h )
#define fn_0050cec5_Owner_h

// HYPOTHESIS: class and member types are not known; layout from the bytes only.
class fn_0050cec5_Owner
{
public:
	class tMember
	{
	public:
		// HYPOTHESIS: the list's insert before param_2; answers param_1, which receives the node
		const char **dc_InsertName(const char **, const char *, char *);
	};

	void fn_0050cec5(const char *);

protected:
	char		pad_0[0x24];
	tMember		field_24;
	const char	*field_28;
};

#endif
