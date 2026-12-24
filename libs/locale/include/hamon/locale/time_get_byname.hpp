/**
 *	@file	time_get_byname.hpp
 *
 *	@brief	time_get_byname の定義
 */

#ifndef HAMON_LOCALE_TIME_GET_BYNAME_HPP
#define HAMON_LOCALE_TIME_GET_BYNAME_HPP

#include <hamon/locale/time_get.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/string.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.6.3 Class template time_get_byname[locale.time.get.byname]
template <typename charT, typename InputIterator = hamon::istreambuf_iterator<charT>>
class time_get_byname : public time_get<charT, InputIterator>
{
public:
	using dateorder = time_base::dateorder;
	using iter_type = InputIterator;

	explicit HAMON_CXX20_CONSTEXPR
	time_get_byname(char const* name, hamon::size_t refs = 0)
		: time_get<charT, InputIterator>(refs)
	{
		(void)name;
	}

	explicit HAMON_CXX20_CONSTEXPR
	time_get_byname(hamon::string const& name, hamon::size_t refs = 0)
		: time_get_byname(name.c_str(), refs)
	{}

protected:
	HAMON_CXX20_CONSTEXPR
	~time_get_byname() override
	{}
};

}	// namespace hamon

#endif // HAMON_LOCALE_TIME_GET_BYNAME_HPP
