// Strategy (behavioural): put each algorithm behind a common interface and
// swap them at run time. The checkout doesn't care HOW a discount is computed.
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class DiscountStrategy {
public:
    virtual ~DiscountStrategy() = default;
    virtual double apply(double subtotal) const = 0;
    virtual std::string name() const = 0;
};

class NoDiscount : public DiscountStrategy {
public:
    double apply(double subtotal) const override { return subtotal; }
    std::string name() const override { return "No discount"; }
};

class PercentageDiscount : public DiscountStrategy {
    double percent;

public:
    explicit PercentageDiscount(double percent) : percent(percent) {}
    double apply(double subtotal) const override { return subtotal * (1 - percent / 100); }
    std::string name() const override { return std::to_string(static_cast<int>(percent)) + "% off"; }
};

class FlatDiscount : public DiscountStrategy {
    double amount, minimumSpend;

public:
    FlatDiscount(double amount, double minimumSpend) : amount(amount), minimumSpend(minimumSpend) {}
    double apply(double subtotal) const override { return subtotal >= minimumSpend ? subtotal - amount : subtotal; }
    std::string name() const override { return "Flat 1000 off above 10000"; }
};

class Checkout {
    std::unique_ptr<DiscountStrategy> strategy = std::make_unique<NoDiscount>();

public:
    void setStrategy(std::unique_ptr<DiscountStrategy> s) { strategy = std::move(s); }

    double total(const std::vector<double>& cart) const {
        double subtotal = 0;
        for (double price : cart) subtotal += price;
        return strategy->apply(subtotal);
    }

    std::string strategyName() const { return strategy->name(); }
};

int main() {
    std::cout << std::fixed << std::setprecision(2);
    const std::vector<double> cart = {4500, 3200, 2800};  // subtotal 10500

    Checkout checkout;
    auto show = [&] {
        std::cout << "  " << std::left << std::setw(28) << checkout.strategyName() << std::right << std::setw(10)
                  << checkout.total(cart) << '\n';
    };

    std::cout << "Cart subtotal: 10500.00\n";
    show();
    checkout.setStrategy(std::make_unique<PercentageDiscount>(15));
    show();
    checkout.setStrategy(std::make_unique<FlatDiscount>(1000, 10000));
    show();
    return 0;
}
