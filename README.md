# Menaxhimi i Dyqanit

Ky eshte nje program ne C++ qe ndihmon ne menaxhimin e produkteve, stokut dhe shitjeve ne nje dyqan. Programi perdoret nga terminali dhe i ruan te dhenat ne fajlla, keshtu qe informacioni nuk humbet kur programi mbyllet.

## Mundesite kryesore

- Shtimi, shfaqja, kerkimi, ndryshimi dhe fshirja e produkteve
- Shtimi i sasise ne stok
- Regjistrimi i shitjeve dhe zbritja automatike e sasise nga stoku
- Kontrolli qe te mos shiten me shume produkte sesa ka ne dispozicion
- Shfaqja e produkteve me stok te ulet
- Permbledhja e shitjeve dhe e te ardhurave
- Eksportimi i raporteve ne formatin CSV
- Ruajtja automatike e te dhenave ne fajlla tekstual

## Kerkesat

- Windows
- MSYS2 UCRT64 me GCC
- Kompilues qe mbeshtet C++17

## Kompilimi

Hap terminalin ne folderin e projektit dhe ekzekuto komanden:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/Store.cpp -o store.exe
```

## Nisja e programit

```powershell
.\store.exe
```

## Fajllat e te dhenave

- `data/products.txt` ruan informacionet per produktet.
- `data/sales.txt` ruan shitjet e perfunduara.
- `reports/` ruan raportet e eksportuara ne formatin CSV.

Ne fajllat e te dhenave perdoret shenja `|` per ndarjen e fushave. Per kete arsye, kjo shenje nuk duhet te perdoret ne emrat ose kategorite e produkteve.
