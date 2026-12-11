// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /I{headers}/writer-2008 /DNATIVE_APPUNIT58C_PENDING
// 2008-06 subchat_2 (inactive): AppUnit58CXmlSerializer.cpp with the ContentProvider declaration it needs (the unit
// uses ContentProvider::registerContent / getContent but includes only the ContentId header).
#include "util/ContentProvider.h"
#include "AppUnit58CXmlSerializer.cpp"
