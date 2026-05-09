# libajoy
AJOY.X Wrapper C Library for X680x0

elf2x68k環境向けのアナログスティックコントローラードライバAJOY.XのラッパーCライブラリです。

AJOY.Xのファンクションコールに準じた以下の関数が利用可能です。

```
#include <ajoy.h>

int32_t ajoy_read(uint16_t* buffer);
int16_t ajoy_mode(int16_t mode);
int16_t ajoy_speed(int16_t speed);
```

また、AJOY.Xが利用可能か確認を行う関数も利用可能です。
```
int32_t ajoy_isavailable(void);
```


使う時は、サブモジュールとして組み込むのが簡単です。例えばプロジェクト直下にて以下を実行します。

```
git submodule add https://github.com/tantanGH/libajoy.git libs/libajoy
```

以下のようなツリーとなります。

```
my_app/
├── .git/
├── .gitmodules
├── libs/
│   └── libajoy/
│       ├── include/ajoy.h
│       └── lib/libajoy.a
└── src/
    ├── main.c
    └── Makefile
```

ヘッダー検索パスとライブラリ検索パスをMakefile内で
```
-I../libs/libhimem/include
-L../libs/libhimem/lib
```
のように指定し、`-lajoy` でリンクできます。
