#include "IdGenerator.h"

IdGenerator::IdGenerator() : nextId(1) {}

uint32_t IdGenerator::generateId() {
    return nextId++;
}

void IdGenerator::reset() {
    nextId = 1;
}
