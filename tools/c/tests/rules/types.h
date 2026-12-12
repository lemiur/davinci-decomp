struct Conflicting { int count; }; // expect: R1
class Inconsistent; // expect: R1
struct Same { int n; }; // expect: R1
namespace A { struct Separate { int x; }; }
extern int gCount; // expect: R2
extern int gValid;
extern "C" { void Invoke(); }
struct Device
{
	volatile int status; // volatile: mapped register
	volatile int state; // expect: R17
	char pad[4]; // expect: R17
	char pad12; // expect: R17
	char _pad; // expect: R17
	char pad1; // SDK: reserved by vendor
	unsigned short pad; // DWARF: the debug info records pad at this offset
	int padding;
	virtual void pad2(); // expect: R13
	virtual void dummy(); // expect: R13
	virtual void padBuffer();
};
