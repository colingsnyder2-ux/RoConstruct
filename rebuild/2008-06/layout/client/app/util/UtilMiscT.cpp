// INFERRED: RBX::ContentProvider::sub_00562530 (placeholder name for 00562530 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/NativeContentProvider.h"

void RBX::ContentProvider::sub_00562530(const ContentId& id, boost::function<void(::RBX::RequestResult, std::istream&)> callback)
{
	CachedContent* content = loadContent(id, 1, &callback);
	if (content)
	{
		if (content->data)
		{
			callback((::RBX::RequestResult)1, static_cast<std::istream&>(std::istringstream(*content->data, std::ios_base::in)));
		}
		else
		{
			callback((::RBX::RequestResult)1, static_cast<std::istream&>(std::ifstream(content->filename->c_str(), std::ios_base::in | std::ios_base::binary, _SH_DENYNO)));
		}
	}
}

// 0041ceb0 ?create@Creator@?$FactoryProduct@VDHTMLWindowService@@VInstance@RBX@@$1?sDHTMLWindowService@@3PADA@RBX@@UBE?AV?$shared_p: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<DHTMLWindowService, RBX::Instance, sDHTMLWindowService>::Creator::create() const;

// INFERRED: sub_0046a100 (placeholder name for 0046a100 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"
#include <G3D/Vector2.h>

// INFERRED: signature spelled as DxUserInput.h declares it (callers 00467f10..: input, output, last, size); the four cdecl stack
// dwords are identical to the former (int, int, int, int) spelling, only the decorated name differed (one-build link: unresolved).
void __cdecl sub_0046a010(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d, int n, float f); // 0046a010 (Inferred_0046a010.cpp)

void __cdecl sub_0046a100(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d)
{
    sub_0046a010(a, b, c, d, 6, 0.0f);
}

// INFERRED: sub_005802b0 (placeholder name for 005802b0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Feature.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005802b0()
{
	return Creatable<Instance>::create<Hole>();
}

}

// INFERRED: sub_004a38d0 (placeholder name for 004a38d0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Clothing.h"
#include "v8tree/Instance.h"
#include "boost/shared_ptr.hpp"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004a38d0()
{
    return Creatable<Instance>::create<Shirt>();
}

}

// 005df140: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "G3D/Matrix3.h"
#include "AppUnit49C_2008/Streaming2008.h"

struct Matrix3;

void __cdecl rotate(::Matrix3& matrix, float angle)
{
	G3D::Matrix3& m = reinterpret_cast<G3D::Matrix3&>(matrix);
	G3D::Matrix3 r = G3D::Matrix3::fromAxisAngle(G3D::Vector3::unitY(), angle);
	m = r * m;
}
