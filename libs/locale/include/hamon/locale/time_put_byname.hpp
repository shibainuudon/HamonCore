/**
 *	@file	time_put_byname.hpp
 *
 *	@brief	time_put_byname の定義
 */

#ifndef HAMON_LOCALE_TIME_PUT_BYNAME_HPP
#define HAMON_LOCALE_TIME_PUT_BYNAME_HPP

#include <hamon/locale/time_put.hpp>
#include <hamon/cstddef/size_t.hpp>
//#include <hamon/iterator/ostreambuf_iterator.hpp>
#include <hamon/string.hpp>

namespace hamon
{

// 28.3.4.6.5 Class template time_put_byname[locale.time.put.byname]
template <typename charT, typename OutputIterator = std::ostreambuf_iterator<charT>>
class time_put_byname : public time_put<charT, OutputIterator>
{
public:
	using char_type = charT;
	using iter_type = OutputIterator;

	explicit time_put_byname(char const*, hamon::size_t refs = 0);
	explicit time_put_byname(hamon::string const&, hamon::size_t refs = 0);

protected:
	~time_put_byname();
};

}	// namespace hamon

#endif // HAMON_LOCALE_TIME_PUT_BYNAME_HPP
