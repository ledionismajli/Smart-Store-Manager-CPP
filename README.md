# Smart Store Manager – C++

## 1. Përshkrimi i projektit

Smart Store Manager është një aplikacion për menaxhimin e një dyqani, i zhvilluar në gjuhën programuese C++. Aplikacioni mundëson menaxhimin e produkteve, stokut, shitjeve dhe gjenerimin e raporteve përmes një ndërfaqeje në terminal.

Të dhënat ruhen në skedarë lokalë për të mundësuar ruajtjen dhe përdorimin e tyre edhe pas mbylljes së programit.

## 2. Funksionalitetet kryesore

### 2.1 Menaxhimi i produkteve
- Shtimi i produkteve të reja.
- Shfaqja e produkteve.
- Kërkimi i produkteve.
- Përditësimi i informacioneve.
- Fshirja e produkteve.
- Përditësimi i stokut.

### 2.2 Menaxhimi i shitjeve
- Regjistrimi i shitjeve.
- Përditësimi i stokut pas shitjes.
- Kontrollimi i sasisë së produkteve.
- Llogaritja e vlerës totale të shitjeve.

### 2.3 Menaxhimi i inventarit
- Kontrollimi i stokut.
- Identifikimi i produkteve me sasi të ulët.
- Ruajtja dhe përditësimi i të dhënave.

### 2.4 Gjenerimi i raporteve
- Gjenerimi i raporteve të produkteve në formatin CSV.
- Gjenerimi i raporteve të shitjeve në formatin CSV.
- Përmbledhja e shitjeve dhe të ardhurave.

## 3. Struktura e projektit

```text
Smart-Store-Manager-CPP/
│
├── data/
├── include/
├── reports/
├── src/
├── README.md
└── SmartStore.exe
```

## 4. Teknologjitë e përdorura

- C++
- C++ Standard Library
- Git
- GitHub
- CSV
- File Handling

## 5. Kërkesat për ekzekutim

- Windows
- GCC ose MinGW
- Kompilues që mbështet C++17
- Terminali i Windows-it

## 6. Kompilimi i programit

Për kompilimin e programit përdoret komanda:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/Store.cpp -o store.exe
```

## 7. Ekzekutimi i programit

Pas kompilimit, programi ekzekutohet me komandën:

```powershell
.\store.exe
```

## 8. Ruajtja e të dhënave

- `data/products.txt` – Të dhënat e produkteve.
- `data/sales.txt` – Të dhënat e shitjeve.
- `reports/` – Raportet e gjeneruara.

## 9. Menaxhimi i projektit

Projekti menaxhohet përmes Git dhe GitHub. Përdoren degë të veçanta për organizimin e zhvillimit, commit-e për ruajtjen e ndryshimeve dhe Pull Requests për shqyrtimin dhe bashkimin e tyre në degën kryesore `main`. 

## 10. Funksionalitetet e programit

Programi ofron mundësinë për:

- Shtimin e produkteve.
- Shfaqjen e produkteve.
- Menaxhimin e stokut.
- Organizimin e të dhënave të dyqanit.

## 10. Përfundim

Ky projekt është realizuar në gjuhën C++ dhe përfshin konceptet bazë të programimit të orientuar në objekte.Smart Store Manager është një projekt që ofron një mënyrë praktike dhe efikase për menaxhimin e një dyqani. Përmes këtij projekti, zbatohen njohuritë e fituara në programimin me C++, menaxhimin e skedarëve dhe përdorimin e sistemeve për kontrollin e versioneve të kodit.
