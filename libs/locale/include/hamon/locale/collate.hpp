/**
 *	@file	collate.hpp
 *
 *	@brief	collate の定義
 */

#ifndef HAMON_LOCALE_COLLATE_HPP
#define HAMON_LOCALE_COLLATE_HPP

#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/string.hpp>

namespace hamon
{

// 28.3.4.5.1 Class template collate[locale.collate]
template <typename charT>
class collate : public locale::facet
{
public:
	using char_type = charT;
	using string_type = hamon::basic_string<charT>;

	explicit collate(hamon::size_t refs = 0);

	int compare(charT const* low1, charT const* high1, charT const* low2, charT const* high2) const
	{
		// [locale.collate.members]/1
		return do_compare(low1, high1, low2, high2);
	}

	string_type transform(charT const* low, charT const* high) const
	{
		// [locale.collate.members]/2
		return do_transform(low, high);
	}

	long hash(charT const* low, charT const* high) const
	{
		// [locale.collate.members]/3
		return do_hash(low, high);
	}

	static locale::id id;

protected:
	~collate();

	virtual int do_compare(charT const* low1, charT const* high1, charT const* low2, charT const* high2) const;
	virtual string_type do_transform(charT const* low, charT const* high) const;
	virtual long do_hash(charT const* low, charT const* high) const;
};

}	// namespace hamon

#endif // HAMON_LOCALE_COLLATE_HPP
