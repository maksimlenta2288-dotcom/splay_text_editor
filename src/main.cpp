#include "demo.h"

int main() {
    lab5::runExample();
    if (!lab5::runAllBenchmarks()) {
        return 1;
    }
    return 0;
}
