// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
class Marshaller;
Marshaller* acquireMarshaller();
extern Marshaller* htmlMarshaller;

void nativeRegisterNames3()
{
	htmlMarshaller = acquireMarshaller();
}
