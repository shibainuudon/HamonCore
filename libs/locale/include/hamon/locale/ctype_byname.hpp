/**
 *	@file	ctype_byname.hpp
 *
 *	@brief	ctype_byname の定義
 */

#ifndef HAMON_LOCALE_CTYPE_BYNAME_HPP
#define HAMON_LOCALE_CTYPE_BYNAME_HPP

#include <hamon/locale/ctype.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/string.hpp>

namespace hamon
{

// 28.3.4.2.3 Class template ctype_byname[locale.ctype.byname]
template <typename charT>
class ctype_byname : public ctype<charT>
{
public:
	using mask = typename ctype<charT>::mask;

	explicit ctype_byname(char const*, hamon::size_t refs = 0);
	explicit ctype_byname(hamon::string const&, hamon::size_t refs = 0);

protected:
	~ctype_byname();
};

}	// namespace hamon

#endif // HAMON_LOCALE_CTYPE_BYNAME_HPP
