#ifndef HOME_RENOVATION_ID_GENERATOR_H
#define HOME_RENOVATION_ID_GENERATOR_H
#pragma once

#include <cstdint>

// Simple auto-incrementing ID generator for managers.
class IdGenerator {
private:
    uint32_t nextId;

public:
    IdGenerator();
    uint32_t generateId();
    void reset();
};

#endif
