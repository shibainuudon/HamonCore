/**
 *	@file	time_get_byname.hpp
 *
 *	@brief	time_get_byname の定義
 */

#ifndef HAMON_LOCALE_TIME_GET_BYNAME_HPP
#define HAMON_LOCALE_TIME_GET_BYNAME_HPP

#include <hamon/locale/time_get.hpp>
#include <hamon/cstddef/size_t.hpp>
//#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/string.hpp>

namespace hamon
{

// 28.3.4.6.3 Class template time_get_byname[locale.time.get.byname]
template <typename charT, typename InputIterator = std::istreambuf_iterator<charT>>
class time_get_byname : public time_get<charT, InputIterator>
{
public:
	using dateorder = time_base::dateorder;
	using iter_type = InputIterator;

	explicit time_get_byname(char const*, hamon::size_t refs = 0);
	explicit time_get_byname(hamon::string const&, hamon::size_t refs = 0);

protected:
	~time_get_byname();
};

}	// namespace hamon

#endif // HAMON_LOCALE_TIME_GET_BYNAME_HPP
