class Cashier {
public:
    int n;
    int discount;
    unordered_map<int, int> catalog;
    int count = 0;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        
        for (int i = 0; i < products.size(); i++)
            catalog[products[i]] = prices[i];
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        count++; // increment each time a person checks out

        double total = 0;
        for (int i = 0; i < product.size(); i++) {
            total += (amount[i] * catalog[product[i]]);
        }
        
        if (count % n == 0) {
            total = total * ((100.0 - discount) / 100.0);
        }

        return total;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */
