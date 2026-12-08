#include "test_framework.hpp"

#include <iostream>

void registerCoreTests();
void registerPersistenceTests();
void registerSessionTests();

int main() {
    registerCoreTests();
    registerPersistenceTests();
    registerSessionTests();
    return test::runAll();
}