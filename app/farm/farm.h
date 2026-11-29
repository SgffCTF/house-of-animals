#ifndef FARM_H
#define FARM_H

#include "animal.h"
#include "product.h"

#include <memory>
#include <vector>

struct ProductBatch {
    std::unique_ptr<Product> product;
    unsigned quantity;
    unsigned harvested_month;
};

class Farm {
public:
    Farm(char *name, char *description);
    ~Farm() = default;

    char *name_;
    char *description_;
    unsigned month = 0;
    unsigned money = 10000;
    unsigned next_animal_id = 1;
    std::vector<std::unique_ptr<Animal>> animals;
    std::vector<ProductBatch> products;
};

#endif
