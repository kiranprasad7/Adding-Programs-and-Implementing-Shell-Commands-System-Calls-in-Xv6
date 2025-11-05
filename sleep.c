#include "types.h"
#include "stat.h"
#include "user.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf(2, "Please Use sleep and then a positive integer for <ticks> count\n");
        exit();
    }

    int ticks = atoi(argv[1]);
    if (ticks <= 0) {
        printf(2, "Invalid tick count (it should be a positive integer): %d\n", ticks);
        exit();
    }

    sleep(ticks);
    exit();
}
