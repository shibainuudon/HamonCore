/**
 *	@file	locale_decl.hpp
 *
 *	@brief	locale の定義
 */

#ifndef HAMON_LOCALE_DETAIL_LOCALE_DECL_HPP
#define HAMON_LOCALE_DETAIL_LOCALE_DECL_HPP

#include <hamon/locale/detail/facet_deleter.hpp>
#include <hamon/locale/detail/facet_id.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/memory/shared_ptr.hpp>
#include <hamon/string.hpp>

namespace hamon
{

// 28.3.3.1 Class locale[locale]
class locale
{
public:
	// [locale.types], types
	// [locale.facet], class locale​::​facet
	class facet;

	// [locale.id], class locale​::​id
	class id;

	// [locale.category], type locale​::​category
	using category = int;

	static const category   // values assigned here are for exposition only
		none     = 0,
		collate  = 0x010,
		ctype    = 0x020,
		monetary = 0x040,
		numeric  = 0x080,
		time     = 0x100,
		messages = 0x200,
		all = collate | ctype | monetary | numeric | time | messages;

	// [locale.cons], construct/copy/destroy
	HAMON_CXX20_CONSTEXPR
	locale() noexcept;

	HAMON_CXX20_CONSTEXPR
	locale(locale const& other) noexcept;

	HAMON_CXX20_CONSTEXPR explicit
	locale(char const* std_name);

	HAMON_CXX20_CONSTEXPR explicit
	locale(hamon::string const& std_name);

	HAMON_CXX20_CONSTEXPR
	locale(locale const& other, char const* std_name, category cats);

	HAMON_CXX20_CONSTEXPR
	locale(locale const& other, hamon::string const& std_name, category cats);

	template <typename Facet>
	HAMON_CXX20_CONSTEXPR
	locale(locale const& other, Facet* f);

	HAMON_CXX20_CONSTEXPR
	locale(locale const& other, locale const& one, category cats);

	HAMON_CXX20_CONSTEXPR
	~locale();                  // not virtual

	HAMON_CXX20_CONSTEXPR locale const&
	operator=(locale const& other) noexcept;

	// [locale.members], locale operations
	template <typename Facet>
	HAMON_CXX20_CONSTEXPR
	locale combine(locale const& other) const;

	HAMON_CXX20_CONSTEXPR
	hamon::string name() const;

#if 0	// TODO
	text_encoding encoding() const;
#endif

	HAMON_CXX20_CONSTEXPR bool
	operator==(locale const& other) const;

	template <typename charT, typename traits, typename Allocator>
	HAMON_CXX20_CONSTEXPR
	bool operator()(
		hamon::basic_string<charT, traits, Allocator> const& s1,
		hamon::basic_string<charT, traits, Allocator> const& s2) const;

	// [locale.statics], global locale objects
#if 0
	// constexpr化するため、global関数は提供しない
	static locale global(locale const&);
#endif
	static locale const& classic();

private:
	HAMON_CXX20_CONSTEXPR
	bool has_facet(id const&) const;

	template <typename Facet>
	friend HAMON_CXX20_CONSTEXPR
	bool has_facet(locale const& loc) noexcept;

private:
	struct impl;

	hamon::shared_ptr<impl>	m_pimpl;
};

// 28.3.3.1.2.2 Class locale​::​facet[locale.facet]
class locale::facet
{
protected:
	explicit HAMON_CXX20_CONSTEXPR
	facet(hamon::size_t refs = 0)
	{
		(void)refs;
	}

	virtual HAMON_CXX20_CONSTEXPR
	~facet()
	{}

	facet(facet const&) = delete;
	void operator=(facet const&) = delete;

	friend hamon::detail::facet_deleter;
};

// 28.3.3.1.2.3 Class locale​::​id[locale.id]
class locale::id
{
public:
	HAMON_CXX20_CONSTEXPR id() : m_value(static_cast<hamon::size_t>(detail::facet_id_enum::invalid)) {}
	HAMON_CXX20_CONSTEXPR id(detail::facet_id_enum v) : m_value(static_cast<hamon::size_t>(v)) {}

	id(id const&) = delete;
	void operator=(id const&) = delete;

	void initialize_value()
	{
		static hamon::size_t s_value = static_cast<hamon::size_t>(detail::facet_id_enum::dynamic_start);
		m_value = s_value++;
	}

	HAMON_CXX20_CONSTEXPR hamon::size_t value() const
	{
		if (m_value == static_cast<hamon::size_t>(detail::facet_id_enum::invalid))
		{
			const_cast<id*>(this)->initialize_value();
		}
		return m_value;
	}

private:
	hamon::size_t m_value;
};

}	// namespace hamon

#endif // HAMON_LOCALE_DETAIL_LOCALE_DECL_HPP
