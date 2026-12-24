/**
 *	@file	num_put.hpp
 *
 *	@brief	num_put の定義
 */

#ifndef HAMON_LOCALE_NUM_PUT_HPP
#define HAMON_LOCALE_NUM_PUT_HPP

#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/ios/ios_base.hpp>
#include <hamon/iterator/ostreambuf_iterator.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.3.3 Class template num_put[locale.nm.put]
template <typename charT, typename OutputIterator = hamon::ostreambuf_iterator<charT>>
class num_put : public locale::facet
{
public:
	using char_type = charT;
	using iter_type = OutputIterator;

	explicit HAMON_CXX20_CONSTEXPR
	num_put(hamon::size_t refs = 0)
		: locale::facet(refs)
	{}

	iter_type put(iter_type out, hamon::ios_base& str, char_type fill, bool val) const
	{
		// [facet.num.put.members]/1
		return do_put(out, str, fill, val);
	}

	iter_type put(iter_type out, hamon::ios_base& str, char_type fill, long val) const
	{
		// [facet.num.put.members]/1
		return do_put(out, str, fill, val);
	}

	iter_type put(iter_type out, hamon::ios_base& str, char_type fill, long long val) const
	{
		// [facet.num.put.members]/1
		return do_put(out, str, fill, val);
	}

	iter_type put(iter_type out, hamon::ios_base& str, char_type fill, unsigned long val) const
	{
		// [facet.num.put.members]/1
		return do_put(out, str, fill, val);
	}

	iter_type put(iter_type out, hamon::ios_base& str, char_type fill, unsigned long long val) const
	{
		// [facet.num.put.members]/1
		return do_put(out, str, fill, val);
	}

	iter_type put(iter_type out, hamon::ios_base& str, char_type fill, double val) const
	{
		// [facet.num.put.members]/1
		return do_put(out, str, fill, val);
	}

	iter_type put(iter_type out, hamon::ios_base& str, char_type fill, long double val) const
	{
		// [facet.num.put.members]/1
		return do_put(out, str, fill, val);
	}

	iter_type put(iter_type out, hamon::ios_base& str, char_type fill, const void* val) const
	{
		// [facet.num.put.members]/1
		return do_put(out, str, fill, val);
	}

	static constexpr locale::id id()
	{
		return locale::id::get_facet_id<num_put>();
	}

protected:
	HAMON_CXX20_CONSTEXPR
	~num_put() override
	{}

#if 0
	virtual iter_type do_put(iter_type, hamon::ios_base&, char_type fill, bool v) const;
	virtual iter_type do_put(iter_type, hamon::ios_base&, char_type fill, long v) const;
	virtual iter_type do_put(iter_type, hamon::ios_base&, char_type fill, long long v) const;
	virtual iter_type do_put(iter_type, hamon::ios_base&, char_type fill, unsigned long) const;
	virtual iter_type do_put(iter_type, hamon::ios_base&, char_type fill, unsigned long long) const;
	virtual iter_type do_put(iter_type, hamon::ios_base&, char_type fill, double v) const;
	virtual iter_type do_put(iter_type, hamon::ios_base&, char_type fill, long double v) const;
	virtual iter_type do_put(iter_type, hamon::ios_base&, char_type fill, const void* v) const;
#endif
};

}	// namespace hamon

#endif // HAMON_LOCALE_NUM_PUT_HPP
