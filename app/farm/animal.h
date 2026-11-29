#ifndef ANIMAL_H
#define ANIMAL_H

class Animal {
public:
    explicit Animal(unsigned id) : id(id) {}
    virtual ~Animal() = default;

    virtual const char *name() const = 0;
    virtual unsigned slaughter_age() const = 0;
    virtual unsigned death_age() const = 0;
    virtual unsigned purchase_price() const = 0;
    virtual unsigned meat_yield() const = 0;
    virtual unsigned milk_yield() const { return 0; }

    unsigned id;
    unsigned age_months = 0;
    bool alive = true;
};

class Cow : public Animal {
public:
    using Animal::Animal;

    const char *name() const override { return "cow"; }
    unsigned slaughter_age() const override { return 12; }
    unsigned death_age() const override { return 15; }
    unsigned purchase_price() const override { return 3000; }
    unsigned meat_yield() const override;
    unsigned milk_yield() const override;
};

class Pig : public Animal {
public:
    using Animal::Animal;

    const char *name() const override { return "pig"; }
    unsigned slaughter_age() const override { return 6; }
    unsigned death_age() const override { return 9; }
    unsigned purchase_price() const override { return 1500; }
    unsigned meat_yield() const override;
};

#endif
