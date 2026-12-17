/**
 *	@file	locale_impl.hpp
 *
 *	@brief	locale の定義
 */

#ifndef HAMON_LOCALE_DETAIL_LOCALE_IMPL_HPP
#define HAMON_LOCALE_DETAIL_LOCALE_IMPL_HPP

#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/locale/collate.hpp>
#include <hamon/locale/collate_byname.hpp>
#include <hamon/locale/ctype.hpp>
#include <hamon/locale/ctype_byname.hpp>
#include <hamon/locale/codecvt.hpp>
#include <hamon/locale/codecvt_byname.hpp>
#include <hamon/locale/moneypunct.hpp>
#include <hamon/locale/moneypunct_byname.hpp>
#include <hamon/locale/numpunct.hpp>
#include <hamon/locale/numpunct_byname.hpp>
#include <hamon/locale/time_get.hpp>
#include <hamon/locale/time_get_byname.hpp>
#include <hamon/locale/time_put.hpp>
#include <hamon/locale/time_put_byname.hpp>
#include <hamon/locale/messages.hpp>
#include <hamon/locale/messages_byname.hpp>
#include <hamon/memory/addressof.hpp>
#include <hamon/stdexcept/runtime_error.hpp>
#include <hamon/vector.hpp>

namespace hamon
{

struct locale::impl
{
	HAMON_CXX20_CONSTEXPR
	impl()
	{}

	HAMON_CXX20_CONSTEXPR
	impl(impl const& other)
		: m_facets(other.m_facets)
		, m_name(other.m_name)
	{}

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
			//install(new collate_byname<char>(name));
			//install(new collate_byname<wchar_t>(name));
		}

		//if (cats & locale::ctype)
		//{
		//	install(new ctype_byname<char>(name));
		//	install(new ctype_byname<wchar_t>(name));

		//	install(new codecvt_byname<char, char, mbstate_t>(name));
		//	install(new codecvt_byname<wchar_t, char, mbstate_t>(name));

		//	install(new codecvt_byname<char16_t, char, mbstate_t>(name));
		//	install(new codecvt_byname<char32_t, char, mbstate_t>(name));

		//	install(new codecvt_byname<char16_t, char8_t, mbstate_t>(name));
		//	install(new codecvt_byname<char32_t, char8_t, mbstate_t>(name));
		//}

		//if (cats & locale::monetary)
		//{
		//	install(new moneypunct_byname<char, false>(name));
		//	install(new moneypunct_byname<char, true>(name));

		//	install(new moneypunct_byname<wchar_t, false>(name));
		//	install(new moneypunct_byname<wchar_t, true>(name));
		//}

		//if (cats & locale::numeric)
		//{
		//	install(new numpunct_byname<char>(name));
		//	install(new numpunct_byname<wchar_t>(name));
		//}

		//if (cats & locale::time)
		//{
		//	install(new time_get_byname<char>(name));
		//	install(new time_get_byname<wchar_t>(name));

		//	install(new time_put_byname<char>(name));
		//	install(new time_put_byname<wchar_t>(name));
		//}

		//if (cats & locale::messages)
		//{
		//	install(new messages_byname<char>(name));
		//	install(new messages_byname<wchar_t>(name));
		//}
	}

	HAMON_CXX20_CONSTEXPR
	void construct(impl const& one, locale::category cats);

	//HAMON_CXX20_CONSTEXPR
	//impl(char const* name)
	//{

	//	m_name = name;
	//}

	//HAMON_CXX20_CONSTEXPR
	//impl(impl const& other, char const* name, locale::category cats)
	//	: m_facets(other.m_facets)
	//{
	//	if (name == nullptr)
	//	{
	//		hamon::detail::throw_runtime_error("locale constructed with null");
	//	}

	//	if (!(name[0] == 'C' && name[1] == '\0'))
	//	{
	//		hamon::detail::throw_runtime_error("locale constructed with other than \"C\"");
	//	}

	//	m_name = name;

	//}

	HAMON_CXX20_CONSTEXPR
	~impl()
	{}

	hamon::vector<hamon::shared_ptr<locale::facet>> m_facets;
	hamon::string m_name;

	static HAMON_CXX20_CONSTEXPR
	bool valid_category(category cats)
	{
		return (cats & all) == cats;
	}
};

inline HAMON_CXX20_CONSTEXPR
locale::locale() noexcept
	: locale("C")	// 標準ではグローバルロケールのコピーだが、"C"ロケールを構築するように変更
{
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
		m_pimpl = new impl(*other.m_pimpl);
		m_pimpl->install(f, f->id);
	}
	else
	{
		m_pimpl = other.m_pimpl;
	}
}

inline HAMON_CXX20_CONSTEXPR
locale::locale(locale const& other, locale const& one, category cats)
	: m_pimpl(new impl(*other.m_pimpl))
{
	// [locale.cons]/13
	HAMON_ASSERT(impl::valid_category(cats));

	// [locale.cons]/14
	m_pimpl->construct(*one.m_pimpl, cats);
}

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

inline
locale const& locale::classic()
{
	static const locale instance;
	return instance;
}

}	// namespace hamon

#endif // HAMON_LOCALE_DETAIL_LOCALE_IMPL_HPP
