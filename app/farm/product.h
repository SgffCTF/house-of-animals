#ifndef PRODUCT_H
#define PRODUCT_H

enum class ProductKind {
    Milk,
    CowMeal,
    PigMeal
};

class Product {
public:
    virtual ~Product() = default;

    virtual ProductKind kind() const = 0;
    virtual const char *name() const = 0;
    virtual const char *unit() const = 0;
    virtual unsigned price_per_unit() const = 0;
    virtual unsigned expiration_months() const = 0;

    bool is_expired(unsigned current_month, unsigned produced_month) const {
        const unsigned shelf_life = expiration_months();
        return shelf_life != 0 && current_month - produced_month >= shelf_life;
    }
};

class Milk : public Product {
public:
    ProductKind kind() const override { return ProductKind::Milk; }
    const char *name() const override { return "milk"; }
    const char *unit() const override { return "L"; }
    unsigned price_per_unit() const override { return 10; }
    unsigned expiration_months() const override { return 0; }
};

class CowMeal : public Product {
public:
    ProductKind kind() const override { return ProductKind::CowMeal; }
    const char *name() const override { return "beef"; }
    const char *unit() const override { return "kg"; }
    unsigned price_per_unit() const override { return 20; }
    unsigned expiration_months() const override { return 3; }
};

class PigMeal : public Product {
public:
    ProductKind kind() const override { return ProductKind::PigMeal; }
    const char *name() const override { return "pork"; }
    const char *unit() const override { return "kg"; }
    unsigned price_per_unit() const override { return 25; }
    unsigned expiration_months() const override { return 3; }
};

#endif
