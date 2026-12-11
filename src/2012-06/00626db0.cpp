// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 50727
// roc-flags: /Od /Ob0 /GS- /MT
namespace boost { namespace system {
class error_category;
__declspec(dllimport) const error_category& get_system_category();
class error_code {
public:
    error_code() : m_val(0), m_cat(&get_system_category()) {}
private:
    int m_val;
    const error_category* m_cat;
};
} }
void use() { boost::system::error_code ec; }