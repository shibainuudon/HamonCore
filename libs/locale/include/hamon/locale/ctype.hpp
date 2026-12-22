/**
 *	@file	ctype.hpp
 *
 *	@brief	ctype の定義
 */

#ifndef HAMON_LOCALE_CTYPE_HPP
#define HAMON_LOCALE_CTYPE_HPP

#include <hamon/locale/ctype_base.hpp>
#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/locale/detail/facet_id.hpp>
#include <hamon/locale/detail/ctype_classic_table.hpp>
#include <hamon/cctype/tolower.hpp>
#include <hamon/cctype/toupper.hpp>
#include <hamon/cstddef/size_t.hpp>

namespace hamon
{

// 28.3.4.2.2 Class template ctype[locale.ctype]
template <typename charT>
class ctype : public locale::facet, public ctype_base
{
public:
	using char_type = charT;

	explicit HAMON_CXX20_CONSTEXPR
	ctype(hamon::size_t refs = 0)
		: locale::facet(refs)
	{}

	bool is(mask m, charT c) const
	{
		// [locale.ctype.members]/1
		return do_is(m, c);
	}

	charT const* is(charT const* low, charT const* high, mask* vec) const
	{
		// [locale.ctype.members]/1
		return do_is(low, high, vec);
	}

	charT const* scan_is(mask m, charT const* low, charT const* high) const
	{
		// [locale.ctype.members]/2
		return do_scan_is(m, low, high);
	}

	charT const* scan_not(mask m, charT const* low, charT const* high) const
	{
		// [locale.ctype.members]/3
		return do_scan_not(m, low, high);
	}

	charT toupper(charT c) const
	{
		// [locale.ctype.members]/4
		return do_toupper(c);
	}

	charT const* toupper(charT* low, charT const* high) const
	{
		// [locale.ctype.members]/4
		return do_toupper(low, high);
	}

	charT tolower(charT c) const
	{
		// [locale.ctype.members]/5
		return do_tolower(c);
	}

	charT const* tolower(charT* low, charT const* high) const
	{
		// [locale.ctype.members]/5
		return do_tolower(low, high);
	}

	charT widen(char c) const
	{
		// [locale.ctype.members]/6
		return do_widen(c);
	}

	char const* widen(char const* low, char const* high, charT* to) const
	{
		// [locale.ctype.members]/6
		return do_widen(low, high, to);
	}

	char narrow(charT c, char dfault) const
	{
		// [locale.ctype.members]/7
		return do_narrow(c, dfault);
	}

	charT const* narrow(charT const* low, charT const* high, char dfault, char* to) const
	{
		// [locale.ctype.members]/7
		return do_narrow(low, high, dfault, to);
	}

#if defined(HAMON_HAS_CXX20_CONSTEXPR)
	static constexpr locale::id id{detail::get_facet_id<ctype<charT>>::value};
#else
	static locale::id id;
#endif

protected:
	HAMON_CXX20_CONSTEXPR
	~ctype() override
	{}

	virtual bool do_is(mask m, charT c) const
	{
		// [locale.ctype.virtuals]/1,2
		return detail::ctype_classic_table[(unsigned char)c] & m;
	}

	virtual charT const* do_is(charT const* low, charT const* high, mask* vec) const
	{
		// [locale.ctype.virtuals]/1,2
		for (auto p = low; p != high; ++p)
		{
			vec[p - low] = detail::ctype_classic_table[(unsigned char)*p];
		}

		return high;
	}

	virtual charT const* do_scan_is(mask m, charT const* low, charT const* high) const
	{
		// [locale.ctype.virtuals]/3,4
		for (auto p = low; p != high; ++p)
		{
			if (is(m, *p))
			{
				return p;
			}
		}
		return high;
	}

	virtual charT const* do_scan_not(mask m, charT const* low, charT const* high) const
	{
		// [locale.ctype.virtuals]/5,6
		for (auto p = low; p != high; ++p)
		{
			if (!is(m, *p))
			{
				return p;
			}
		}
		return high;
	}

	virtual charT do_toupper(charT c) const
	{
		return hamon::toupper(c);
	}

	virtual charT const* do_toupper(charT* low, charT const* high) const
	{
		// [locale.ctype.virtuals]/7
		for (auto p = low; p != high; ++p)
		{
			*p = do_toupper(*p);
		}

		// [locale.ctype.virtuals]/8
		return high;
	}

	virtual charT do_tolower(charT c) const
	{
		return hamon::tolower(c);
	}

	virtual charT const* do_tolower(charT* low, charT const* high) const
	{
		// [locale.ctype.virtuals]/9
		for (auto p = low; p != high; ++p)
		{
			*p = do_tolower(*p);
		}

		// [locale.ctype.virtuals]/10
		return high;
	}

	virtual charT do_widen(char c) const
	{
		return c;
	}

	virtual char const* do_widen(char const* low, char const* high, charT* dest) const
	{
		// [locale.ctype.virtuals]/11
		for (auto p = low; p != high; ++p)
		{
			*dest = do_widen(*p);
		}

		// [locale.ctype.virtuals]/12
		return high;
	}

	virtual char do_narrow(charT c, char dfault) const
	{
		(void)dfault;
		return static_cast<char>(c);
	}

	virtual charT const* do_narrow(charT const* low, charT const* high, char dfault, char* dest) const
	{
		// [locale.ctype.virtuals]/13
		for (auto p = low; p != high; ++p)
		{
			*dest = do_narrow(*p, dfault);
		}

		// [locale.ctype.virtuals]/14
		return high;
	}
};

namespace detail {

template <>
struct get_facet_id<ctype<char>>
{
	static const facet_id_enum value = facet_id_enum::ctype_char;
};
template <>
struct get_facet_id<ctype<wchar_t>>
{
	static const facet_id_enum value = facet_id_enum::ctype_wchar_t;
};

}	// namespace detail

// 28.3.4.2.4 ctype<char> specialization[facet.ctype.special]
template <>
class ctype<char> : public locale::facet, public ctype_base
{
public:
	using char_type = char;

	explicit HAMON_CXX20_CONSTEXPR
	ctype(mask const* tab = nullptr, bool del = false, hamon::size_t refs = 0)
		// [facet.ctype.char.members]/3
		: locale::facet(refs)
		, m_tab(tab)
		, m_del(del)
	{
		if (m_tab == nullptr)
		{
			m_tab = classic_table();
			m_del = false;
		}
	}

	bool is(mask m, char c) const
	{
		// [facet.ctype.char.members]/5
		return table()[(unsigned char)c] & m;
	}

	char const* is(char const* low, char const* high, mask* vec) const
	{
		// [facet.ctype.char.members]/4
		for (auto p = low; p != high; ++p)
		{
			vec[p - low] = table()[(unsigned char)*p];
		}

		// [facet.ctype.char.members]/5
		return high;
	}

	char const* scan_is(mask m, char const* low, char const* high) const
	{
		// [facet.ctype.char.members]/6
		for (auto p = low; p != high; ++p)
		{
			if (table()[(unsigned char) *p] & m)
			{
				return p;
			}
		}
		return high;
	}

	char const* scan_not(mask m, char const* low, char const* high) const
	{
		// [facet.ctype.char.members]/7
		for (auto p = low; p != high; ++p)
		{
			if (!(table()[(unsigned char) *p] & m))
			{
				return p;
			}
		}
		return high;
	}

	char toupper(char c) const
	{
		// [facet.ctype.char.members]/8
		return do_toupper(c);
	}

	char const* toupper(char* low, char const* high) const
	{
		// [facet.ctype.char.members]/8
		return do_toupper(low, high);
	}

	char tolower(char c) const
	{
		// [facet.ctype.char.members]/9
		return do_tolower(c);
	}

	char const* tolower(char* low, char const* high) const
	{
		// [facet.ctype.char.members]/9
		return do_tolower(low, high);
	}

	char widen(char c) const
	{
		// [facet.ctype.char.members]/10
		return do_widen(c);
	}

	char const* widen(char const* low, char const* high, char* to) const
	{
		// [facet.ctype.char.members]/10
		return do_widen(low, high, to);
	}

	char narrow(char c, char dfault) const
	{
		// [facet.ctype.char.members]/11
		return do_narrow(c, dfault);
	}

	char const* narrow(char const* low, char const* high, char dfault, char* to) const
	{
		// [facet.ctype.char.members]/11
		return do_narrow(low, high, dfault, to);
	}

#if defined(HAMON_HAS_CXX20_CONSTEXPR)
	static constexpr locale::id id{detail::get_facet_id<ctype<char>>::value};
#else
	static locale::id id;
#endif

	static const hamon::size_t table_size = 256;//implementation-defined;

	mask const* table() const noexcept
	{
		// [facet.ctype.char.members]/12
		return m_tab;
	}

	HAMON_CXX20_CONSTEXPR
	static mask const* classic_table() noexcept
	{
		// [facet.ctype.char.statics]/1
		return detail::ctype_classic_table;
	}

protected:
	HAMON_CXX20_CONSTEXPR
	~ctype() override
	{
		// [facet.ctype.char.dtor]/1
		if (m_tab != nullptr && m_del)
		{
			delete[] m_tab;
		}
	}

	virtual char do_toupper(char c) const
	{
		return hamon::toupper(c);
	}

	virtual char const* do_toupper(char* low, char const* high) const
	{
		// [locale.ctype.virtuals]/7
		for (auto p = low; p != high; ++p)
		{
			*p = do_toupper(*p);
		}

		// [locale.ctype.virtuals]/8
		return high;
	}

	virtual char do_tolower(char c) const
	{
		return hamon::tolower(c);
	}

	virtual char const* do_tolower(char* low, char const* high) const
	{
		// [locale.ctype.virtuals]/9
		for (auto p = low; p != high; ++p)
		{
			*p = do_tolower(*p);
		}

		// [locale.ctype.virtuals]/10
		return high;
	}

	virtual char do_widen(char c) const
	{
		return c;
	}

	virtual char const* do_widen(char const* low, char const* high, char* to) const
	{
		// [locale.ctype.virtuals]/11
		for (auto p = low; p != high; ++p)
		{
			*to = do_widen(*p);
		}

		// [locale.ctype.virtuals]/12
		return high;
	}

	virtual char do_narrow(char c, char dfault) const
	{
		(void)dfault;
		return c;
	}

	virtual char const* do_narrow(char const* low, char const* high, char dfault, char* to) const
	{
		// [locale.ctype.virtuals]/13
		for (auto p = low; p != high; ++p)
		{
			*to = do_narrow(*p, dfault);
		}

		// [locale.ctype.virtuals]/14
		return high;
	}

private:
	mask const* m_tab;
	bool m_del;
};

}	// namespace hamon

#endif // HAMON_LOCALE_CTYPE_HPP
