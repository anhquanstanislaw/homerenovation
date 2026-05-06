#ifndef HOME_RENOVATION_CONTRACTOR_H
#define HOME_RENOVATION_CONTRACTOR_H
#pragma once

#include <cstdint>

// ContractorData groups all copyable information about a contractor.
// `name` and `specialization` are heap-allocated C-strings (manager owns them).
struct ContractorData {
    char* name{nullptr};
    char* specialization{nullptr};  // e.g., "Plumbing", "Electrical", "Carpentry"
    double hourlyRate{0.0};
};

// Contractor is a node in ContractorManager's intrusive linked list.
//   id        - unique identifier issued by ContractorManager.
//   data      - contractor info (heap-owned strings).
//   next      - intrusive singly-linked-list pointer.
struct Contractor {
    uint32_t id{0};
    ContractorData data{};
    Contractor* next{nullptr};
};

#endif
