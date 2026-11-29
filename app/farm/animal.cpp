#include "animal.h"

#include <random>

namespace {
unsigned random_amount(unsigned minimum, unsigned maximum) {
    static std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<unsigned> distribution(minimum, maximum);
    return distribution(generator);
}
} // namespace

unsigned Cow::meat_yield() const {
    return random_amount(80, 120);
}

unsigned Cow::milk_yield() const {
    return random_amount(5, 15);
}

unsigned Pig::meat_yield() const {
    return random_amount(40, 80);
}
