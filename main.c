#include "ConsoleInterface.h"
#include "Tests.h"
#include <string.h>

int main(int argc, char* argv[]) {
    if (argc > 1 && strcmp(argv[1], "--test") == 0) {
        runAllTests();
    } else {
        runConsoleInterface();
    }
    return 0;
}