#if !defined( fn_004635ea_Object_h )
#define fn_004635ea_Object_h

// HYPOTHESIS: a record ordered by the name at its start, ignoring case; neither the exe nor the
// symbol table names the class.
class fn_004635ea_Object
{
public:
    bool operator<(const fn_004635ea_Object& other) const;

    char m00[0x50]; // HYPOTHESIS: the size is the sort's stride; the members past the name are not shown
};

#endif
