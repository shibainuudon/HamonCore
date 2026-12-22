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
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.5.2 Class template collate_byname[locale.collate.byname]
template <typename charT>
class collate_byname : public collate<charT>
{
public:
	using string_type = hamon::basic_string<charT>;

	explicit HAMON_CXX20_CONSTEXPR
	collate_byname(char const* name, hamon::size_t refs = 0)
		: collate<charT>(refs)
	{
		(void)name;
	}

	explicit HAMON_CXX20_CONSTEXPR
	collate_byname(hamon::string const& name, hamon::size_t refs = 0)
		: collate_byname(name.c_str(), refs)
	{}

protected:
	HAMON_CXX20_CONSTEXPR
	~collate_byname() override
	{}
};

}	// namespace hamon

#endif // HAMON_LOCALE_COLLATE_BYNAME_HPP
