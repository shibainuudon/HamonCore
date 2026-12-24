/**
 *	@file	locale_impl.hpp
 *
 *	@brief	locale の定義
 */

#ifndef HAMON_LOCALE_DETAIL_LOCALE_IMPL_HPP
#define HAMON_LOCALE_DETAIL_LOCALE_IMPL_HPP

#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/locale/detail/facet_deleter.hpp>
#include <hamon/locale/collate.hpp>
#include <hamon/locale/collate_byname.hpp>
#include <hamon/locale/ctype.hpp>
#include <hamon/locale/ctype_byname.hpp>
#include <hamon/locale/codecvt.hpp>
#include <hamon/locale/codecvt_byname.hpp>
#include <hamon/locale/moneypunct.hpp>
#include <hamon/locale/moneypunct_byname.hpp>
#include <hamon/locale/money_get.hpp>
#include <hamon/locale/money_put.hpp>
#include <hamon/locale/numpunct.hpp>
#include <hamon/locale/numpunct_byname.hpp>
#include <hamon/locale/num_get.hpp>
#include <hamon/locale/num_put.hpp>
#include <hamon/locale/time_get.hpp>
#include <hamon/locale/time_get_byname.hpp>
#include <hamon/locale/time_put.hpp>
#include <hamon/locale/time_put_byname.hpp>
#include <hamon/locale/messages.hpp>
#include <hamon/locale/messages_byname.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/flat_map.hpp>
#include <hamon/memory/addressof.hpp>
#include <hamon/memory/shared_ptr.hpp>
#include <hamon/stdexcept/runtime_error.hpp>
#include <hamon/config.hpp>

namespace hamon
{

struct locale::impl
{
	HAMON_CXX20_CONSTEXPR
	bool has_facet(locale::id const& i) const
	{
		return m_facets.contains(i.value());
	}

	HAMON_CXX20_CONSTEXPR
	void install(locale::facet* f, locale::id const& i)
	{
		auto index = i.value();
		m_facets[index].reset(f, hamon::detail::facet_deleter{});
	}

	template <typename Facet>
	HAMON_CXX20_CONSTEXPR
	void install(Facet* f)
	{
		install(f, Facet::id());
	}

	HAMON_CXX20_CONSTEXPR
	impl()
	{}

	HAMON_CXX20_CONSTEXPR
	impl(impl const& other)
		: m_facets(other.m_facets)
		, m_name(other.m_name)
	{}

	HAMON_CXX20_CONSTEXPR
	void construct()
	{
		m_name = "C";

		install(new hamon::collate<char>(1u));
		install(new hamon::collate<wchar_t>(1u));

		install(new hamon::ctype<char>(nullptr, false, 1u));
		install(new hamon::ctype<wchar_t>(1u));
		install(new hamon::codecvt<char, char, mbstate_t>(1u));
		install(new hamon::codecvt<wchar_t, char, mbstate_t>(1u));
#if defined(HAMON_HAS_CXX11_CHAR16_T)
		install(new hamon::codecvt<char16_t, char, mbstate_t>(1u));
#endif
#if defined(HAMON_HAS_CXX11_CHAR16_T) && defined(HAMON_HAS_CXX20_CHAR8_T)
		install(new hamon::codecvt<char16_t, char8_t, mbstate_t>(1u));
#endif
#if defined(HAMON_HAS_CXX11_CHAR32_T)
		install(new hamon::codecvt<char32_t, char, mbstate_t>(1u));
#endif
#if defined(HAMON_HAS_CXX11_CHAR32_T) && defined(HAMON_HAS_CXX20_CHAR8_T)
		install(new hamon::codecvt<char32_t, char8_t, mbstate_t>(1u));
#endif

		install(new hamon::moneypunct<char, false>(1u));
		install(new hamon::moneypunct<char, true>(1u));
		install(new hamon::moneypunct<wchar_t, false>(1u));
		install(new hamon::moneypunct<wchar_t, true>(1u));
		install(new hamon::money_get<char>(1u));
		install(new hamon::money_get<wchar_t>(1u));
		install(new hamon::money_put<char>(1u));
		install(new hamon::money_put<wchar_t>(1u));

		install(new hamon::numpunct<char>(1u));
		install(new hamon::numpunct<wchar_t>(1u));
		install(new hamon::num_get<char>(1u));
		install(new hamon::num_get<wchar_t>(1u));
		install(new hamon::num_put<char>(1u));
		install(new hamon::num_put<wchar_t>(1u));

		install(new hamon::time_get<char>(1u));
		install(new hamon::time_get<wchar_t>(1u));
		install(new hamon::time_put<char>(1u));
		install(new hamon::time_put<wchar_t>(1u));

		install(new hamon::messages<char>(1u));
		install(new hamon::messages<wchar_t>(1u));
	}

	HAMON_CXX20_CONSTEXPR
	void construct(char const* name, locale::category cats)
	{
		if (name == nullptr)
		{
			hamon::detail::throw_runtime_error("locale constructed with null");
		}

		if (!(name[0] == 'C' && name[1] == '\0'))
		{
			hamon::detail::throw_runtime_error("locale constructed with other than \"C\"");
		}

		m_name = name;

		if (cats & locale::collate)
		{
			install(new hamon::collate_byname<char>(name));
			install(new hamon::collate_byname<wchar_t>(name));
		}

		if (cats & locale::ctype)
		{
			install(new hamon::ctype_byname<char>(name));
			install(new hamon::ctype_byname<wchar_t>(name));

			install(new hamon::codecvt_byname<char, char, mbstate_t>(name));
			install(new hamon::codecvt_byname<wchar_t, char, mbstate_t>(name));
#if defined(HAMON_HAS_CXX11_CHAR16_T)
			install(new hamon::codecvt_byname<char16_t, char, mbstate_t>(name));
#endif
#if defined(HAMON_HAS_CXX11_CHAR16_T) && defined(HAMON_HAS_CXX20_CHAR8_T)
			install(new hamon::codecvt_byname<char16_t, char8_t, mbstate_t>(name));
#endif
#if defined(HAMON_HAS_CXX11_CHAR32_T)
			install(new hamon::codecvt_byname<char32_t, char, mbstate_t>(name));
#endif
#if defined(HAMON_HAS_CXX11_CHAR32_T) && defined(HAMON_HAS_CXX20_CHAR8_T)
			install(new hamon::codecvt_byname<char32_t, char8_t, mbstate_t>(name));
#endif
		}

		if (cats & locale::monetary)
		{
			install(new hamon::moneypunct_byname<char, false>(name));
			install(new hamon::moneypunct_byname<char, true>(name));
			install(new hamon::moneypunct_byname<wchar_t, false>(name));
			install(new hamon::moneypunct_byname<wchar_t, true>(name));
			install(new hamon::money_get<char>(1u));
			install(new hamon::money_get<wchar_t>(1u));
			install(new hamon::money_put<char>(1u));
			install(new hamon::money_put<wchar_t>(1u));
		}

		if (cats & locale::numeric)
		{
			install(new hamon::numpunct_byname<char>(name));
			install(new hamon::numpunct_byname<wchar_t>(name));
			install(new hamon::num_get<char>(1u));
			install(new hamon::num_get<wchar_t>(1u));
			install(new hamon::num_put<char>(1u));
			install(new hamon::num_put<wchar_t>(1u));
		}

		if (cats & locale::time)
		{
			install(new hamon::time_get_byname<char>(name));
			install(new hamon::time_get_byname<wchar_t>(name));
			install(new hamon::time_put_byname<char>(name));
			install(new hamon::time_put_byname<wchar_t>(name));
		}

		if (cats & locale::messages)
		{
			install(new hamon::messages_byname<char>(name));
			install(new hamon::messages_byname<wchar_t>(name));
		}
	}

	//HAMON_CXX20_CONSTEXPR
	//void construct(impl const& one, locale::category cats);

	HAMON_CXX20_CONSTEXPR
	~impl()
	{}

	hamon::flat_map<hamon::size_t, hamon::shared_ptr<locale::facet>> m_facets;
	hamon::string m_name;

	static HAMON_CXX20_CONSTEXPR
	bool valid_category(category cats)
	{
		return (cats & all) == cats;
	}
};

inline HAMON_CXX20_CONSTEXPR
locale::locale() noexcept
	: m_pimpl(new impl())
{
	m_pimpl->construct();	// 標準ではグローバルロケールのコピーだが、"C"ロケールを構築するように変更
}

inline HAMON_CXX20_CONSTEXPR
locale::locale(locale const& other) noexcept
	: m_pimpl(other.m_pimpl)
{}

inline HAMON_CXX20_CONSTEXPR
locale::locale(char const* std_name)
	// [locale.cons]/2, 3
	: m_pimpl(new impl())
{
	m_pimpl->construct(std_name, all);
}

inline HAMON_CXX20_CONSTEXPR
locale::locale(hamon::string const& std_name)
	// [locale.cons]/5
	: locale(std_name.c_str())
{}

inline HAMON_CXX20_CONSTEXPR
locale::locale(locale const& other, char const* std_name, category cats)
	: m_pimpl(new impl(*other.m_pimpl))
{
	// [locale.cons]/6
	HAMON_ASSERT(impl::valid_category(cats));

	// [locale.cons]/7
	m_pimpl->construct(std_name, cats);
}

inline HAMON_CXX20_CONSTEXPR
locale::locale(locale const& other, hamon::string const& std_name, category cats)
	// [locale.cons]/10
	: locale(other, std_name.c_str(), cats)
{}

template <typename Facet>
inline HAMON_CXX20_CONSTEXPR
locale::locale(locale const& other, Facet* f)
{
	// [locale.cons]/11
	if (f)
	{
		m_pimpl.reset(new impl(*other.m_pimpl));
		m_pimpl->install(f);
	}
	else
	{
		m_pimpl = other.m_pimpl;
	}
}

//inline HAMON_CXX20_CONSTEXPR
//locale::locale(locale const& other, locale const& one, category cats)
//	: m_pimpl(new impl(*other.m_pimpl))
//{
//	// [locale.cons]/13
//	HAMON_ASSERT(impl::valid_category(cats));
//
//	// [locale.cons]/14
//	m_pimpl->construct(*one.m_pimpl, cats);
//}

inline HAMON_CXX20_CONSTEXPR
locale::~locale()
{}

inline HAMON_CXX20_CONSTEXPR
locale const& locale::operator=(locale const& other) noexcept
{
	// [locale.cons]/16
	m_pimpl = other.m_pimpl;

	// [locale.cons]/17
	return *this;
}

//template <typename Facet>
//inline HAMON_CXX20_CONSTEXPR
//locale locale::combine(locale const& other) const
//{
//	// [locale.members]/3
//	if (!has_facet<Facet>(other))
//	{
//		hamon::detail::throw_runtime_error("locale::combine: missing facet");
//	}
//
//	// [locale.members]/1,2
//	return locale(*this, hamon::addressof(hamon::use_facet<Facet>(other)));
//}

inline HAMON_CXX20_CONSTEXPR
hamon::string locale::name() const
{
	// [locale.members]/5
	return m_pimpl->m_name;
}

inline HAMON_CXX20_CONSTEXPR
bool locale::operator==(locale const& other) const
{
	// [locale.operators]/1
	return (m_pimpl == other.m_pimpl) ||
		(this->name() != "*" && this->name() == other.name());
}

//template <typename charT, typename traits, typename Allocator>
//inline HAMON_CXX20_CONSTEXPR
//bool locale::operator()(
//	hamon::basic_string<charT, traits, Allocator> const& s1,
//	hamon::basic_string<charT, traits, Allocator> const& s2) const
//{
//}

inline
locale const& locale::classic()
{
	static const locale instance;
	return instance;
}

inline HAMON_CXX20_CONSTEXPR
bool locale::has_facet(id const& i) const
{
	return m_pimpl->has_facet(i);
}

}	// namespace hamon

#endif // HAMON_LOCALE_DETAIL_LOCALE_IMPL_HPP
