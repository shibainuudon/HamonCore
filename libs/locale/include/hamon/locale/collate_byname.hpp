/**
 *	@file	collate_byname.hpp
 *
 *	@brief	collate_byname の定義
 */

#ifndef HAMON_LOCALE_COLLATE_BYNAME_HPP
#define HAMON_LOCALE_COLLATE_BYNAME_HPP

#include <hamon/locale/collate.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/string.hpp>

namespace hamon
{

// 28.3.4.5.2 Class template collate_byname[locale.collate.byname]
template <typename charT>
class collate_byname : public collate<charT>
{
public:
	using string_type = hamon::basic_string<charT>;

	explicit collate_byname(char const*, hamon::size_t refs = 0);
	explicit collate_byname(hamon::string const&, hamon::size_t refs = 0);

protected:
	~collate_byname();
};

}	// namespace hamon

#endif // HAMON_LOCALE_COLLATE_BYNAME_HPP
