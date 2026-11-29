#include "handlers.h"
#include "reader.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <memory>
#include <unistd.h>

namespace {
bool read_number(const char *prompt, unsigned &value) {
    char line[64];
    std::printf("%s", prompt);
    if (!std::fgets(line, sizeof(line), stdin)) return false;

    char *end = nullptr;
    unsigned long parsed = std::strtoul(line, &end, 10);
    if (end == line || (*end != '\n' && *end != '\0') ||
        parsed > std::numeric_limits<unsigned>::max()) {
        std::puts("Invalid number.");
        return false;
    }
    value = static_cast<unsigned>(parsed);
    return true;
}

std::unique_ptr<Product> make_product(ProductKind kind) {
    switch (kind) {
    case ProductKind::Milk: return std::make_unique<Milk>();
    case ProductKind::CowMeal: return std::make_unique<CowMeal>();
    case ProductKind::PigMeal: return std::make_unique<PigMeal>();
    }
    return nullptr;
}

unsigned available_quantity(const Farm *farm, ProductKind kind) {
    unsigned total = 0;
    for (const ProductBatch &batch : farm->products) {
        if (batch.product->kind() == kind) total += batch.quantity;
    }
    return total;
}

bool can_slaughter(const Animal &animal) {
    return animal.alive && animal.age_months >= animal.slaughter_age() &&
           animal.age_months < animal.death_age();
}
} // namespace

void buy_animal(Farm *farm) {
    unsigned choice;
    if (!read_number("Buy: 1. Cow ($3000)  2. Pig ($1500)  0. Cancel\n> ", choice)) return;
    if (choice == 0) return;

    std::unique_ptr<Animal> animal;
    const unsigned id = farm->next_animal_id;
    if (choice == 1) animal = std::make_unique<Cow>(id);
    else if (choice == 2) animal = std::make_unique<Pig>(id);
    else {
        std::puts("Unknown animal.");
        return;
    }

    const unsigned price = animal->purchase_price();
    if (farm->money < price) {
        std::puts("Not enough money.");
        return;
    }

    farm->money -= price;
    ++farm->next_animal_id;
    std::printf("Bought %s #%u for $%u. Balance: $%u\n",
                animal->name(), animal->id, price, farm->money);
    farm->animals.push_back(std::move(animal));
}

void show_info(const Farm *farm) {
    std::printf("\n=== Farm: %s ===\nDescription: %s\nMonth: %u\nMoney: $%u\n",
                farm->name_, farm->description_, farm->month, farm->money);

    std::puts("Livestock:");
    if (farm->animals.empty()) std::puts("  (none)");
    for (const std::unique_ptr<Animal> &animal : farm->animals) {
        std::printf("  #%u %s, age %u month%s, %s",
                    animal->id, animal->name(), animal->age_months,
                    animal->age_months == 1 ? "" : "s",
                    animal->alive ? "alive" : "dead");
        if (can_slaughter(*animal)) std::printf("; ready for slaughter");
        else if (animal->alive) {
            std::printf("; slaughter at %u, dies at %u",
                        animal->slaughter_age(), animal->death_age());
        }
        std::putchar('\n');
    }

    const unsigned milk = available_quantity(farm, ProductKind::Milk);
    const unsigned beef = available_quantity(farm, ProductKind::CowMeal);
    const unsigned pork = available_quantity(farm, ProductKind::PigMeal);
    std::printf("Products: milk %u L, meat %u kg (beef %u kg, pork %u kg)\n",
                milk, beef + pork, beef, pork);
    for (const ProductBatch &batch : farm->products) {
        if (batch.quantity == 0 || batch.product->expiration_months() == 0) continue;
        const unsigned shelf_life = batch.product->expiration_months();
        const unsigned age = farm->month - batch.harvested_month;
        const unsigned months_left = age >= shelf_life ? 0 : shelf_life - age;
        std::printf("  %s: %u %s, %u month%s until spoilage\n",
                    batch.product->name(), batch.quantity, batch.product->unit(),
                    months_left, months_left == 1 ? "" : "s");
    }
    std::putchar('\n');
}

void slaughter_animal(Farm *farm) {
    unsigned id;
    if (!read_number("Animal ID to slaughter (0 cancels): ", id) || id == 0) return;

    for (const std::unique_ptr<Animal> &animal : farm->animals) {
        if (animal->id != id) continue;
        if (!animal->alive) {
            std::puts("That animal is already dead.");
            return;
        }
        if (!can_slaughter(*animal)) {
            std::printf("Not ready. A %s can be slaughtered from month %u until month %u.\n",
                        animal->name(), animal->slaughter_age(), animal->death_age() - 1);
            return;
        }

        std::unique_ptr<Product> meat;
        if (dynamic_cast<Cow *>(animal.get())) meat = std::make_unique<CowMeal>();
        else meat = std::make_unique<PigMeal>();

        animal->alive = false;
        const unsigned amount = animal->meat_yield();
        std::printf("Slaughtered %s #%u: stored %u %s.\n",
                    animal->name(), animal->id, amount, meat->unit());
        farm->products.push_back({std::move(meat), amount, farm->month});
        return;
    }
    std::puts("No animal with that ID.");
}

void sell_products(Farm *farm) {
    unsigned choice;
    if (!read_number("Sell: 1. Milk  2. Beef  3. Pork  0. Cancel\n> ", choice)) return;
    if (choice == 0) return;

    ProductKind kind;
    if (choice == 1) kind = ProductKind::Milk;
    else if (choice == 2) kind = ProductKind::CowMeal;
    else if (choice == 3) kind = ProductKind::PigMeal;
    else {
        std::puts("Unknown product.");
        return;
    }

    std::unique_ptr<Product> product = make_product(kind);
    const unsigned available = available_quantity(farm, kind);
    std::printf("Available %s: %u %s at $%u per %s.\n",
                product->name(), available, product->unit(), product->price_per_unit(),
                product->unit());
    unsigned quantity;
    if (!read_number("Quantity to sell: ", quantity) || quantity == 0) return;
    if (quantity > available) {
        std::puts("Not enough product in storage.");
        return;
    }

    unsigned remaining = quantity;
    for (ProductBatch &batch : farm->products) {
        if (batch.product->kind() != kind) continue;
        const unsigned sold = std::min(batch.quantity, remaining);
        batch.quantity -= sold;
        remaining -= sold;
        if (remaining == 0) break;
    }
    farm->products.erase(
        std::remove_if(farm->products.begin(), farm->products.end(),
                       [](const ProductBatch &batch) { return batch.quantity == 0; }),
        farm->products.end());

    const unsigned revenue = quantity * product->price_per_unit();
    farm->money += revenue;
    std::printf("Sold %u %s for $%u. Balance: $%u\n",
                quantity, product->name(), revenue, farm->money);
}

void skip_month(Farm *farm) {
    ++farm->month;
    std::puts("A month passes...");

    for (const std::unique_ptr<Animal> &animal : farm->animals) {
        if (!animal->alive) continue;
        ++animal->age_months;
        if (animal->age_months >= animal->death_age()) {
            animal->alive = false;
            std::printf("%s #%u died of old age at %u months.\n",
                        animal->name(), animal->id, animal->age_months);
            continue;
        }
        const unsigned milk_amount = animal->milk_yield();
        if (milk_amount != 0) {
            auto milk = std::make_unique<Milk>();
            std::printf("Cow #%u produced %u L of milk.\n", animal->id, milk_amount);
            farm->products.push_back({std::move(milk), milk_amount, farm->month});
        }
    }

    for (ProductBatch &batch : farm->products) {
        if (batch.quantity != 0 &&
            batch.product->is_expired(farm->month, batch.harvested_month)) {
            std::printf("%u %s of %s spoiled.\n",
                        batch.quantity, batch.product->unit(), batch.product->name());
            batch.quantity = 0;
        }
    }
    farm->products.erase(
        std::remove_if(farm->products.begin(), farm->products.end(),
                       [](const ProductBatch &batch) { return batch.quantity == 0; }),
        farm->products.end());
}

void rename_farm(Farm *farm) {
    free(farm->description_); // exploit helper - free from stack
    farm->name_ = (char*)malloc(32);
    farm->description_ = (char*)malloc(100);

    printf("Name: ");
    read_line(farm->name_, 32, false);
    printf("Description: ");
    read_line(farm->description_, 100, false);
}

char* write_name() {
    char* new_name = (char*)malloc(0x50);
    if (!new_name) return NULL;
    printf("Name: ");
    read_line(new_name, 0x50, false);
    return new_name;
}