/**
 *	@file	time_get.hpp
 *
 *	@brief	time_get の定義
 */

#ifndef HAMON_LOCALE_TIME_GET_HPP
#define HAMON_LOCALE_TIME_GET_HPP

#include <hamon/locale/time_base.hpp>
#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/ios/ios_base.hpp>
#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.6.2 Class template time_get[locale.time.get]
template <typename charT, typename InputIterator = hamon::istreambuf_iterator<charT>>
class time_get : public locale::facet, public time_base
{
public:
	using char_type = charT;
	using iter_type = InputIterator;

	explicit HAMON_CXX20_CONSTEXPR
	time_get(hamon::size_t refs = 0)
		: locale::facet(refs)
	{}

#if 0
	dateorder date_order() const
	{
		// [locale.time.get.members]/1
		return do_date_order();
	}

	iter_type get_time(iter_type s, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, tm* t) const
	{
		return do_get_time(s, end, str, err, t);
	}

	iter_type get_date(iter_type s, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, tm* t) const
	{
		return do_get_date(s, end, str, err, t);
	}

	iter_type get_weekday(iter_type s, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, tm* t) const
	{
		return do_get_weekday(s, end, str, err, t);
	}

	iter_type get_monthname(iter_type s, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, tm* t) const
	{
		return do_get_monthname(s, end, str, err, t);
	}

	iter_type get_year(iter_type s, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, tm* t) const
	{
		return do_get_year(s, end, str, err, t);
	}

	iter_type get(iter_type s, iter_type end, hamon::ios_base& f, hamon::ios_base::iostate& err, tm* t, char format, char modifier = 0) const
	{
		return do_get(s, end, f, err, t, format, modifier);
	}

	iter_type get(iter_type s, iter_type end, hamon::ios_base& f, hamon::ios_base::iostate& err, tm* t, char_type const* fmt, char_type const* fmtend) const;
#endif

	static constexpr locale::id id()
	{
		return locale::id::get_facet_id<time_get>();
	}

protected:
	HAMON_CXX20_CONSTEXPR
	~time_get() override
	{}

#if 0
	virtual dateorder do_date_order() const;
	virtual iter_type do_get_time(iter_type s, iter_type end, hamon::ios_base&, hamon::ios_base::iostate& err, tm* t) const;
	virtual iter_type do_get_date(iter_type s, iter_type end, hamon::ios_base&, hamon::ios_base::iostate& err, tm* t) const;
	virtual iter_type do_get_weekday(iter_type s, iter_type end, hamon::ios_base&, hamon::ios_base::iostate& err, tm* t) const;
	virtual iter_type do_get_monthname(iter_type s, iter_type end, hamon::ios_base&, hamon::ios_base::iostate& err, tm* t) const;
	virtual iter_type do_get_year(iter_type s, iter_type end, hamon::ios_base&, hamon::ios_base::iostate& err, tm* t) const;
	virtual iter_type do_get(iter_type s, iter_type end, hamon::ios_base& f, hamon::ios_base::iostate& err, tm* t, char format, char modifier) const;
#endif
};

}	// namespace hamon

#endif // HAMON_LOCALE_TIME_GET_HPP
