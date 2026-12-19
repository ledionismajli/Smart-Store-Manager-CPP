#include "Store.h"
#include <algorithm>
#include <chrono>
#include <ctime>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

using namespace std;

static string readText(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}

static int readInt(const string& prompt, int minValue = 0) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        stringstream ss(line);
        int value;
        char extra;
        if (ss >> value && !(ss >> extra) && value >= minValue) return value;
        cout << "Vlera nuk eshte e sakte. Provo perseri.\n";
    }
}

static double readDouble(const string& prompt, double minValue = 0.0) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        stringstream ss(line);
        double value;
        char extra;
        if (ss >> value && !(ss >> extra) && value >= minValue) return value;
        cout << "Shuma nuk eshte e sakte. Provo perseri.\n";
    }
}

Store::Store(const string& productPath, const string& salesPath)
    : productFile(productPath), salesFile(salesPath) {
    loadProducts();
    loadSales();
}

string Store::currentDate() {
    auto now = chrono::system_clock::now();
    time_t timeNow = chrono::system_clock::to_time_t(now);
    tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &timeNow);
#else
    localtime_r(&timeNow, &localTime);
#endif
    stringstream out;
    out << put_time(&localTime, "%Y-%m-%d");
    return out.str();
}

void Store::loadProducts() {
    ifstream in(productFile);
    if (!in) return;
    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        Product p{};
        string id, price, quantity;
        if (getline(ss, id, '|') &&
            getline(ss, p.name, '|') &&
            getline(ss, p.category, '|') &&
            getline(ss, price, '|') &&
            getline(ss, quantity, '|')) {
            try {
                p.id = stoi(id);
                p.price = stod(price);
                p.quantity = stoi(quantity);
                if (p.id > 0 && p.price >= 0 && p.quantity >= 0)
                    products.push_back(p);
            } catch (...) {
            }
        }
    }
}

void Store::loadSales() {
    ifstream in(salesFile);
    if (!in) return;
    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        Sale s{};
        string id, quantity, price, total;
        if (getline(ss, id, '|') &&
            getline(ss, s.productName, '|') &&
            getline(ss, quantity, '|') &&
            getline(ss, price, '|') &&
            getline(ss, total, '|') &&
            getline(ss, s.date, '|')) {
            try {
                s.productId = stoi(id);
                s.quantity = stoi(quantity);
                s.unitPrice = stod(price);
                s.total = stod(total);
                sales.push_back(s);
            } catch (...) {
            }
        }
    }
}

void Store::saveProducts() const {
    ofstream out(productFile);
    for (const auto& p : products) {
        out << p.id << '|' << p.name << '|' << p.category << '|'
            << fixed << setprecision(2) << p.price << '|' << p.quantity << '\n';
    }
}

void Store::saveSales() const {
    ofstream out(salesFile);
    for (const auto& s : sales) {
        out << s.productId << '|' << s.productName << '|' << s.quantity << '|'
            << fixed << setprecision(2) << s.unitPrice << '|'
            << s.total << '|' << s.date << '\n';
    }
}

int Store::findProductIndex(int id) const {
    for (size_t i = 0; i < products.size(); ++i)
        if (products[i].id == id) return static_cast<int>(i);
    return -1;
}

void Store::run() {
    while (true) {
        cout << "\n========================================\n";
        cout << "          MENAXHIMI I DYQANIT\n";
        cout << "========================================\n";
        cout << "1. Shto produkt\n";
        cout << "2. Shfaq te gjitha produktet\n";
        cout << "3. Kerko produkt\n";
        cout << "4. Ndrysho produktin\n";
        cout << "5. Shto stok\n";
        cout << "6. Shit produkt\n";
        cout << "7. Fshi produkt\n";
        cout << "8. Produktet me stok te ulet\n";
        cout << "9. Permbledhja e shitjeve\n";
        cout << "10. Eksporto raportet ne CSV\n";
        cout << "0. Dil nga programi\n";
        int choice = readInt("Zgjedh opsionin: ", 0);

        switch (choice) {
            case 1: {
                int id = readInt("ID e produktit: ", 1);
                if (findProductIndex(id) != -1) {
                    cout << "Ky ID ekziston tashme.\n";
                    break;
                }
                string name = readText("Emri i produktit: ");
                string category = readText("Kategoria: ");
                if (name.empty() || category.empty() ||
                    name.find('|') != string::npos ||
                    category.find('|') != string::npos) {
                    cout << "Emri dhe kategoria jane te detyrueshme. Shenja | nuk lejohet.\n";
                    break;
                }
                double price = readDouble("Cmimi: ", 0.01);
                int quantity = readInt("Sasia fillestare: ", 0);
                products.push_back({id, name, category, price, quantity});
                saveProducts();
                cout << "Produkti u shtua me sukses.\n";
                break;
            }
            case 2: {
                if (products.empty()) {
                    cout << "Nuk ka produkte per tu shfaqur.\n";
                    break;
                }
                cout << left << setw(8) << "ID" << setw(24) << "Emri"
                     << setw(18) << "Kategoria" << right << setw(12) << "Cmimi"
                     << setw(12) << "Sasia" << '\n';
                cout << string(74, '-') << '\n';
                for (const auto& p : products) {
                    cout << left << setw(8) << p.id << setw(24) << p.name.substr(0, 22)
                         << setw(18) << p.category.substr(0, 16)
                         << right << setw(12) << fixed << setprecision(2) << p.price
                         << setw(12) << p.quantity << '\n';
                }
                break;
            }
            case 3: {
                string term = readText("Shkruaj ID-ne ose emrin e produktit: ");
                bool found = false;
                for (const auto& p : products) {
                    if (to_string(p.id) == term ||
                        p.name.find(term) != string::npos) {
                        cout << "ID: " << p.id << "\nEmri: " << p.name
                             << "\nKategoria: " << p.category
                             << "\nCmimi: " << fixed << setprecision(2) << p.price
                             << "\nSasia: " << p.quantity << "\n";
                        found = true;
                    }
                }
                if (!found) cout << "Nuk u gjet asnje produkt qe perputhet.\n";
                break;
            }
            case 4: {
                int id = readInt("ID e produktit qe deshiron te ndryshosh: ", 1);
                int index = findProductIndex(id);
                if (index == -1) {
                    cout << "Produkti nuk u gjet.\n";
                    break;
                }
                string name = readText("Emri i ri (Enter per ta mbajtur aktualin): ");
                string category = readText("Kategoria e re (Enter per ta mbajtur aktualen): ");
                string priceText = readText("Cmimi i ri (Enter per ta mbajtur aktualin): ");
                if (!name.empty() && name.find('|') == string::npos)
                    products[index].name = name;
                if (!category.empty() && category.find('|') == string::npos)
                    products[index].category = category;
                if (!priceText.empty()) {
                    stringstream ss(priceText);
                    double price;
                    char extra;
                    if ((ss >> price) && !(ss >> extra) && price > 0)
                        products[index].price = price;
                    else
                        cout << "Cmimi nuk eshte i sakte. U ruajt cmimi i vjeter.\n";
                }
                saveProducts();
                cout << "Produkti u ndryshua me sukses.\n";
                break;
            }
            case 5: {
                int id = readInt("ID e produktit: ", 1);
                int index = findProductIndex(id);
                if (index == -1) {
                    cout << "Produkti nuk u gjet.\n";
                    break;
                }
                int amount = readInt("Sasia qe deshiron te shtosh: ", 1);
                products[index].quantity += amount;
                saveProducts();
                cout << "Stoku u perditesua. Sasia e re: " << products[index].quantity << '\n';
                break;
            }
            case 6: {
                int id = readInt("ID e produktit: ", 1);
                int index = findProductIndex(id);
                if (index == -1) {
                    cout << "Produkti nuk u gjet.\n";
                    break;
                }
                int amount = readInt("Sasia per shitje: ", 1);
                if (amount > products[index].quantity) {
                    cout << "Stoku nuk eshte i mjaftueshem. Sasia ne dispozicion: " << products[index].quantity << '\n';
                    break;
                }
                double total = amount * products[index].price;
                products[index].quantity -= amount;
                sales.push_back({id, products[index].name, amount,
                                 products[index].price, total, currentDate()});
                saveProducts();
                saveSales();
                cout << "Shitja u krye me sukses.\n";
                cout << "Produkti: " << products[index].name
                     << "\nSasia: " << amount
                     << "\nTotali: " << fixed << setprecision(2) << total << '\n';
                break;
            }
            case 7: {
                int id = readInt("ID e produktit qe deshiron te fshish: ", 1);
                int index = findProductIndex(id);
                if (index == -1) {
                    cout << "Produkti nuk u gjet.\n";
                    break;
                }
                string confirm = readText("Shkruaj PO per te konfirmuar: ");
                if (confirm == "PO") {
                    products.erase(products.begin() + index);
                    saveProducts();
                    cout << "Produkti u fshi me sukses.\n";
                } else {
                    cout << "Fshirja u anulua.\n";
                }
                break;
            }
            case 8: {
                int threshold = readInt("Shfaq produktet me sasi deri ne: ", 0);
                bool found = false;
                for (const auto& p : products) {
                    if (p.quantity <= threshold) {
                        cout << p.id << " | " << p.name << " | Sasia: "
                             << p.quantity << '\n';
                        found = true;
                    }
                }
                if (!found) cout << "Nuk ka produkte ne kete nivel stoku.\n";
                break;
            }
            case 9: {
                double revenue = 0;
                int units = 0;
                for (const auto& s : sales) {
                    revenue += s.total;
                    units += s.quantity;
                }
                cout << "\n========== PERMBLEDHJA E SHITJEVE ==========\n";
                cout << "Produkte ne katalog: " << products.size() << '\n';
                cout << "Shitje te perfunduara: " << sales.size() << '\n';
                cout << "Njesi te shitura: " << units << '\n';
                cout << "Te ardhurat totale: " << fixed << setprecision(2) << revenue << '\n';
                if (!sales.empty()) {
                    double average = revenue / sales.size();
                    cout << "Vlera mesatare e shitjes: " << average << '\n';
                }
                break;
            }
            case 10: {
                filesystem::create_directories("reports");
                ofstream productOut("reports/products.csv");
                productOut << "ID,Emri,Kategoria,Cmimi,Sasia\n";
                for (const auto& p : products)
                    productOut << p.id << ",\"" << p.name << "\",\""
                               << p.category << "\"," << fixed << setprecision(2)
                               << p.price << "," << p.quantity << '\n';

                ofstream salesOut("reports/sales.csv");
                salesOut << "IDProduktit,EmriProduktit,Sasia,CmimiNjesi,Totali,Data\n";
                for (const auto& s : sales)
                    salesOut << s.productId << ",\"" << s.productName << "\","
                             << s.quantity << "," << fixed << setprecision(2)
                             << s.unitPrice << "," << s.total << "," << s.date << '\n';

                if (productOut && salesOut)
                    cout << "Raportet u ruajten te reports/products.csv dhe reports/sales.csv\n";
                else
                    cout << "Raportet nuk mund te krijoheshin.\n";
                break;
            }
            case 0:
                saveProducts();
                saveSales();
                cout << "Te dhenat u ruajten. Programi u mbyll.\n";
                return;
            default:
                cout << "Opsion i pavlefshem.\n";
        }
    }
}
