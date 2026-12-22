/**
 *	@file	collate.hpp
 *
 *	@brief	collate の定義
 */

#ifndef HAMON_LOCALE_COLLATE_HPP
#define HAMON_LOCALE_COLLATE_HPP

#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/locale/detail/facet_id.hpp>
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

	explicit HAMON_CXX20_CONSTEXPR
	collate(hamon::size_t refs = 0)
		: locale::facet(refs)
	{}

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

#if defined(HAMON_HAS_CXX20_CONSTEXPR)
	static constexpr locale::id id{detail::get_facet_id<collate<charT>>::value};
#else
	static locale::id id;
#endif

protected:
	HAMON_CXX20_CONSTEXPR
	~collate() override
	{}

	virtual int do_compare(charT const* low1, charT const* high1, charT const* low2, charT const* high2) const
	{
		for (; low2 != high2; ++low1, ++low2)
		{
			if (low1 == high1 || *low1 < *low2)
			{
				return -1;
			}
			if (*low2 < *low1)
			{
				return 1;
			}
		}
		return low1 != high1;
	}

	virtual string_type do_transform(charT const* low, charT const* high) const
	{
		return string_type(low, high);
	}

	virtual long do_hash(charT const* low, charT const* high) const
	{
		hamon::size_t h = 0;
		const hamon::size_t sr = sizeof(hamon::size_t) * 8 - 8;
		const hamon::size_t mask = hamon::size_t(0xF) << (sr + 4);
		for (const char_type* p = low; p != high; ++p)
		{
			h = (h << 4) + static_cast<hamon::size_t>(*p);
			hamon::size_t g = h & mask;
			h ^= g | (g >> sr);
		}
		return static_cast<long>(h);
	}
};

#if !defined(HAMON_HAS_CXX20_CONSTEXPR)
template <typename charT>
locale::id collate<charT>::id{detail::get_facet_id<collate<charT>>::value};
#endif

namespace detail {

template <>
struct get_facet_id<collate<char>>
{
	static const facet_id_enum value = facet_id_enum::collate_char;
};
template <>
struct get_facet_id<collate<wchar_t>>
{
	static const facet_id_enum value = facet_id_enum::collate_wchar_t;
};

}	// namespace detail

}	// namespace hamon

#endif // HAMON_LOCALE_COLLATE_HPP
