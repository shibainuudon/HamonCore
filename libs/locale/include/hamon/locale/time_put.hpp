/**
 *	@file	time_put.hpp
 *
 *	@brief	time_put の定義
 */

#ifndef HAMON_LOCALE_TIME_PUT_HPP
#define HAMON_LOCALE_TIME_PUT_HPP

#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/ios/ios_base.hpp>
#include <hamon/iterator/ostreambuf_iterator.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.6.4 Class template time_put[locale.time.put]
template <typename charT, typename OutputIterator = hamon::ostreambuf_iterator<charT>>
class time_put : public locale::facet
{
public:
	using char_type = charT;
	using iter_type = OutputIterator;

	explicit HAMON_CXX20_CONSTEXPR
	time_put(hamon::size_t refs = 0)
		: locale::facet(refs)
	{}

	// the following is implemented in terms of other member functions.
	iter_type put(iter_type s, hamon::ios_base& f, char_type fill, tm const* tmb, charT const* pattern, charT const* pat_end) const;
	iter_type put(iter_type s, hamon::ios_base& f, char_type fill, tm const* tmb, char format, char modifier = 0) const;

	static constexpr locale::id id()
	{
		return locale::id::get_facet_id<time_put>();
	}

protected:
	HAMON_CXX20_CONSTEXPR
	~time_put() override
	{}

#if 0
	virtual iter_type do_put(iter_type s, hamon::ios_base&, char_type, tm const* t, char format, char modifier) const;
#endif
};

}	// namespace hamon

#endif // HAMON_LOCALE_TIME_PUT_HPP
