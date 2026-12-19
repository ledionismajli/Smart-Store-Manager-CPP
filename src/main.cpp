#include "Store.h"

int main() {
    Store app("data/products.txt", "data/sales.txt");
    app.run();
    return 0;
}
