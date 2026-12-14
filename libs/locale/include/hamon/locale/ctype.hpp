/**
 *	@file	ctype.hpp
 *
 *	@brief	ctype の定義
 */

#ifndef HAMON_LOCALE_CTYPE_HPP
#define HAMON_LOCALE_CTYPE_HPP

#include <hamon/locale/ctype_base.hpp>
#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/cstddef/size_t.hpp>

namespace hamon
{

// 28.3.4.2.2 Class template ctype[locale.ctype]
template <typename charT>
class ctype : public locale::facet, public ctype_base
{
public:
	using char_type = charT;

	explicit ctype(hamon::size_t refs = 0);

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

	static locale::id id;

protected:
	~ctype();

	virtual bool         do_is(mask m, charT c) const;
	virtual charT const* do_is(charT const* low, charT const* high, mask* vec) const;
	virtual charT const* do_scan_is(mask m, charT const* low, charT const* high) const;
	virtual charT const* do_scan_not(mask m, charT const* low, charT const* high) const;
	virtual charT        do_toupper(charT) const;
	virtual charT const* do_toupper(charT* low, charT const* high) const;
	virtual charT        do_tolower(charT) const;
	virtual charT const* do_tolower(charT* low, charT const* high) const;
	virtual charT        do_widen(char) const;
	virtual char const*  do_widen(char const* low, char const* high, charT* dest) const;
	virtual char         do_narrow(charT, char dfault) const;
	virtual charT const* do_narrow(charT const* low, charT const* high, char dfault, char* dest) const;
};

// 28.3.4.2.4 ctype<char> specialization[facet.ctype.special]
template <>
class ctype<char> : public locale::facet, public ctype_base
{
public:
	using char_type = char;

	explicit ctype(mask const* tab = nullptr, bool del = false, hamon::size_t refs = 0);

	bool is(mask m, char c) const;
	char const* is(char const* low, char const* high, mask* vec) const;
	char const* scan_is(mask m, char const* low, char const* high) const;
	char const* scan_not(mask m, char const* low, char const* high) const;

	char        toupper(char c) const;
	char const* toupper(char* low, char const* high) const;
	char        tolower(char c) const;
	char const* tolower(char* low, char const* high) const;

	char        widen(char c) const;
	char const* widen(char const* low, char const* high, char* to) const;
	char        narrow(char c, char dfault) const;
	char const* narrow(char const* low, char const* high, char dfault, char* to) const;

	static locale::id id;
	static const hamon::size_t table_size = 256;//implementation-defined;

	mask const* table() const noexcept;
	static mask const* classic_table() noexcept;

protected:
	~ctype();
	virtual char        do_toupper(char c) const;
	virtual char const* do_toupper(char* low, char const* high) const;
	virtual char        do_tolower(char c) const;
	virtual char const* do_tolower(char* low, char const* high) const;

	virtual char        do_widen(char c) const;
	virtual char const* do_widen(char const* low, char const* high, char* to) const;
	virtual char        do_narrow(char c, char dfault) const;
	virtual char const* do_narrow(char const* low, char const* high, char dfault, char* to) const;
};

}	// namespace hamon

#endif // HAMON_LOCALE_CTYPE_HPP
