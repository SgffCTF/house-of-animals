#include "app.h"
#include "handlers.h"

#include <cstdio>

char* name;

namespace {
bool read_choice(unsigned &choice) {
    int result = std::scanf("%u", &choice);
    if (result != 1) {
        if (result == EOF) return false;
        int ch;
        while ((ch = std::getchar()) != '\n' && ch != EOF) {}
        std::puts("Please enter a menu number.");
        return true;
    }
    std::getchar();
    return true;
}
}

void app_loop(Farm* farm) {
    while (farm) {
        unsigned choice;
        std::puts("\n=== Farm management ===");
        std::puts("1. Buy livestock\n2. Show info\n3. Slaughter livestock\n"
                  "4. Sell products\n5. Skip month\n6. Leave farm\n"
                  "7. Rename farm\n8. Write name\n9. Clear name");
        std::printf(">");
        if (!read_choice(choice)) return;

        switch (choice) {
        case 1:
            buy_animal(farm);
            break;
        case 2:
            show_info(farm);
            break;
        case 3:
            slaughter_animal(farm);
            break;
        case 4:
            sell_products(farm);
            break;
        case 5:
            skip_month(farm);
            break;
        case 6:
            return;
        case 7:
            rename_farm(farm);
            break;
        // exploit helper - create 0x60 chunk
        case 8:
            name = write_name();
            if (!name) {
                printf("error writing name\n");
            }
            break;
        // exploit helper - free 0x60 chunk
        case 9:
            if (name) {
                delete name;
                name = NULL;
                printf("Name successfully cleared\n");
            } else {
                printf("No name\n");
            }
            break;
        default:
            std::puts("Unknown command.");
            break;
        }
    }
}
