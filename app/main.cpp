#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstddef>
#include <new>
#include <unistd.h>

#include "farm/farm.h"
#include "app/app.h"
#include "app/reader.h"

struct alignas(16) FarmForm {
    char name[64];
    char *description_pointer;
    char *name_pointer;
    char description[100];
};

static_assert(offsetof(FarmForm, description_pointer) == sizeof(FarmForm::name),
              "The description pointer must follow the name input buffer");

__attribute__((noinline)) void win() {
    FILE *flag = fopen("/flag.txt", "r");
    if (flag) {
        char line[128] = {};
        fgets(line, sizeof(line), flag);
        puts(line);
        fclose(flag);
    }
}

Farm* create_farm(FarmForm *form) {
    form->description_pointer = form->description; // exploit helper
    form->name_pointer = form->name;

    puts("=== Create your farm ===");
    printf("Farm name: ");
    read_line(form->name, sizeof(form->name)+16, true);

    printf("Farm description: ");
    read_line(form->description, sizeof(form->description) - 1, false);

    Farm* farm = new (std::nothrow) Farm(form->name, form->description);
    if (!farm) {
        printf("error creating farm\n");
        return nullptr;
    }

    puts("Farm created.");

    return farm;
}

void init() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    setvbuf(stdin, nullptr, _IONBF, 0);
    setvbuf(stderr, nullptr, _IONBF, 0);
}

void menu() {
    printf("1. Create farm\n2. Exit\n");
}

int main() {
    unsigned choice;
    Farm* farm = nullptr;
    FarmForm form{};

    init();

    while (true) {
        menu();
        printf(">");
        if (scanf("%u", &choice) < 0) {
            printf("error reading choice\n");
            continue;
        }
        getchar(); // read \n

        switch (choice)
        {
        case 1:
            farm = create_farm(&form);
            if (farm) {
                app_loop(farm);
                delete farm;
                farm = nullptr;
            }
            break;
        default:
            printf("Bye\n");
            return 2;
        }
    }
    return 0;
}
