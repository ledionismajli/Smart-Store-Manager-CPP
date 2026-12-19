#ifndef STORE_H
#define STORE_H

#include <string>
#include <vector>

struct Product {
    int id;
    std::string name;
    std::string category;
    double price;
    int quantity;
};

struct Sale {
    int productId;
    std::string productName;
    int quantity;
    double unitPrice;
    double total;
    std::string date;
};

class Store {
private:
    std::vector<Product> products;
    std::vector<Sale> sales;
    std::string productFile;
    std::string salesFile;

    void loadProducts();
    void loadSales();
    void saveProducts() const;
    void saveSales() const;
    int findProductIndex(int id) const;
    static std::string currentDate();

public:
    Store(const std::string& productPath, const std::string& salesPath);
    void run();
};

#endif
