class Cashier {
    private:
    int discountInterval;
    int discountPercent;
    int customerCount;
    unordered_map<int, int> priceLookup;

    public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        discountInterval = n;
        discountPercent = discount;
        customerCount = 0;

        for (size_t i = 0; i < products.size(); ++i) {
            priceLookup[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;
        double total = 0.0;

        for (size_t i = 0; i < product.size(); ++i) {
            total += static_cast<double>(priceLookup[product[i]]) * amount[i];
        }

        if (customerCount % discountInterval == 0) {
            total = total * (100.0 - discountPercent) / 100.0;
        }

        return total;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */