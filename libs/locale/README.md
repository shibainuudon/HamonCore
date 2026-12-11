[![locale](https://github.com/shibainuudon/HamonCore/actions/workflows/locale.yml/badge.svg)](https://github.com/shibainuudon/HamonCore/actions/workflows/locale.yml)

# Hamon.Locale

このライブラリは`std::locale`を大幅に機能制限したものです。

* "C"ロケールのみ(それ以外のロケールを指定すると`runtime_error`を投げる)
* setlocaleに相当する機能は無い(グローバルロケールを持たない)

```cpp
hamon::locale loc;                // ok: "C"ロケール
hamon::locale loc("C");           // ok: "C"ロケール
hamon::locale loc("");            // runtime_error
hamon::locale loc("ja_JP.UTF-8"); // runtime_error
```

その代わりに以下のような特長があります。

* (C++20以上で)`constexpr`に対応
* `std::locale`より高速に動作する

これらの変更の理由は、主にゲーム開発において、localeを使ってローカライズすることがほぼ無く、
むしろ意図しない挙動の原因となることのほうが多いこと、
また、localeが原因でストリーム系の動作が遅いことなどです。

さらに、localeが`constexpr`に対応することによって、`constexpr`ストリームの実装も可能となります。

## ビルドステータス

| main | develop |
| ---- | ------- |
|[![locale](https://github.com/shibainuudon/HamonCore/actions/workflows/locale.yml/badge.svg?branch=main)](https://github.com/shibainuudon/HamonCore/actions/workflows/locale.yml)|[![locale](https://github.com/shibainuudon/HamonCore/actions/workflows/locale.yml/badge.svg?branch=develop)](https://github.com/shibainuudon/HamonCore/actions/workflows/locale.yml)|

## 依存ライブラリ

* Hamon.String
