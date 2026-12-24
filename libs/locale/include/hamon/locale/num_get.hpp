/**
 *	@file	num_get.hpp
 *
 *	@brief	num_get の定義
 */

#ifndef HAMON_LOCALE_NUM_GET_HPP
#define HAMON_LOCALE_NUM_GET_HPP

#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/ios/ios_base.hpp>
#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.3.2 Class template num_get[locale.num.get]
template <typename charT, typename InputIterator = hamon::istreambuf_iterator<charT>>
class num_get : public locale::facet
{
public:
	using char_type = charT;
	using iter_type = InputIterator;

	explicit HAMON_CXX20_CONSTEXPR
	num_get(hamon::size_t refs = 0)
		: locale::facet(refs)
	{}

	iter_type get(iter_type in, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, bool& val) const
	{
		// [facet.num.get.members]
		return do_get(in, end, str, err, val);
	}

	iter_type get(iter_type in, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, long& val) const
	{
		// [facet.num.get.members]
		return do_get(in, end, str, err, val);
	}

	iter_type get(iter_type in, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, long long& val) const
	{
		// [facet.num.get.members]
		return do_get(in, end, str, err, val);
	}

	iter_type get(iter_type in, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, unsigned short& val) const
	{
		// [facet.num.get.members]
		return do_get(in, end, str, err, val);
	}

	iter_type get(iter_type in, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, unsigned int& val) const
	{
		// [facet.num.get.members]
		return do_get(in, end, str, err, val);
	}

	iter_type get(iter_type in, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, unsigned long& val) const
	{
		// [facet.num.get.members]
		return do_get(in, end, str, err, val);
	}

	iter_type get(iter_type in, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, unsigned long long& val) const
	{
		// [facet.num.get.members]
		return do_get(in, end, str, err, val);
	}

	iter_type get(iter_type in, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, float& val) const
	{
		// [facet.num.get.members]
		return do_get(in, end, str, err, val);
	}

	iter_type get(iter_type in, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, double& val) const
	{
		// [facet.num.get.members]
		return do_get(in, end, str, err, val);
	}

	iter_type get(iter_type in, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, long double& val) const
	{
		// [facet.num.get.members]
		return do_get(in, end, str, err, val);
	}

	iter_type get(iter_type in, iter_type end, hamon::ios_base& str, hamon::ios_base::iostate& err, void*& val) const
	{
		// [facet.num.get.members]
		return do_get(in, end, str, err, val);
	}

	static constexpr locale::id id()
	{
		return locale::id::get_facet_id<num_get>();
	}

protected:
	HAMON_CXX20_CONSTEXPR
	~num_get() override
	{}

#if 0
	virtual iter_type do_get(iter_type, iter_type, hamon::ios_base&, hamon::ios_base::iostate& err, bool& v) const;
	virtual iter_type do_get(iter_type, iter_type, hamon::ios_base&, hamon::ios_base::iostate& err, long& v) const;
	virtual iter_type do_get(iter_type, iter_type, hamon::ios_base&, hamon::ios_base::iostate& err, long long& v) const;
	virtual iter_type do_get(iter_type, iter_type, hamon::ios_base&, hamon::ios_base::iostate& err, unsigned short& v) const;
	virtual iter_type do_get(iter_type, iter_type, hamon::ios_base&, hamon::ios_base::iostate& err, unsigned int& v) const;
	virtual iter_type do_get(iter_type, iter_type, hamon::ios_base&, hamon::ios_base::iostate& err, unsigned long& v) const;
	virtual iter_type do_get(iter_type, iter_type, hamon::ios_base&, hamon::ios_base::iostate& err, unsigned long long& v) const;
	virtual iter_type do_get(iter_type, iter_type, hamon::ios_base&, hamon::ios_base::iostate& err, float& v) const;
	virtual iter_type do_get(iter_type, iter_type, hamon::ios_base&, hamon::ios_base::iostate& err, double& v) const;
	virtual iter_type do_get(iter_type, iter_type, hamon::ios_base&, hamon::ios_base::iostate& err, long double& v) const;
	virtual iter_type do_get(iter_type, iter_type, hamon::ios_base&, hamon::ios_base::iostate& err, void*& v) const;
#endif
};

}	// namespace hamon

#endif // HAMON_LOCALE_NUM_GET_HPP
