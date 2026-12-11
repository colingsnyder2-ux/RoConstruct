// 004ace20 boost::shared_ptr<std::map<std::string, unsigned short>>::shared_ptr<map>(map*) template ctor (boost 1.34.1, explicit instantiation); byte-exact.
#include <map>
#include <string>
#include <boost/shared_ptr.hpp>
typedef std::map<std::string, unsigned short> M;
template boost::shared_ptr<M>::shared_ptr(M*);
