# Wifi_Locator
## Подготовка
### Понадобится
На Windoows:
* Open SSL 1.1.1 или libcrypto-1_1-x64.dll и libssl-1_1-x64.dll рядом с исполняемым кодом (bin):
https://wiki.overbyte.eu/wiki/index.php/ICS_Download#:~:text=OpenSSL%20Binaries%20Win%2D32%201.1.1w%20requires%20ICS%20V8.57%20or%20later
* Клиент PostgreSQL (libpq.dll) и зависимости (libintl, libiconv) можно найти в bin каталоге с PostgreSQL

На Ubuntu:
```bash
    sudo apt update && sudo apt install -y qtbase5-dev libqt5sql5-psql libssl-dev cmake g++
```

В файл **settings.ini** вписать свой пароль от PostgreSQL и apiKey(не обязательно);

Ключ Api можно получить на [сайте API Яндекс Карт](https://yandex.ru/maps-api/console/tariffs?serviceId=52)

    [Database]
    host=localhost
    port=5432
    databaseName=wifi_locator
    user= postgres
    password= [ВАШ_ПАРОЛЬ]
    refreshIntervalMs=5000
    [Api]
    requestTimeoutMs=10000
    baseUrl=https://locator.api.maps.yandex.ru/v1/locate
    apiKey= [ВАШ_КЛЮЧ_API]
____

____
## Second Level Heading

Paragraph.

- bullet
+ other bullet
* another bullet
    * child bullet

1. ordered
2. next ordered

### Third Level Heading

Some *italic* and **bold** text and `inline code`.

An empty line starts a new paragraph.

Use two spaces at the end  
to force a line break.

A horizontal ruler follows:

---

Add links inline like [this link to the Qt homepage](https://www.qt.io),
or with a reference like [this other link to the Qt homepage][1].

    Add code blocks with
    four spaces at the front.

> A blockquote
> starts with >
>
> and has the same paragraph rules as normal text.

First Level Heading in Alternate Style
======================================

Paragraph.

Second Level Heading in Alternate Style
---------------------------------------

Paragraph.

[1]: https://www.qt.io
