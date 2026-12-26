//	fn_0090e008_class.h: the object at 0x0090e008.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0090e008_class_h
#define fn_0090e008_class_h 1

class fn_005e8f25_object;

// HYPOTHESIS: the object at 0x0090e008; only the calls below are known.
class fn_0090e008_class
{
public:
    // HYPOTHESIS: a virtual destructor at slot 0; 0x00609ca5 deletes the object through it.
    virtual ~fn_0090e008_class();
    bool fn_005d4753();
    void fn_005d46d3();
    fn_005e8f25_object *fn_005e8f25();
};

#endif // fn_0090e008_class_h
