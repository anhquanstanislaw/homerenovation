#ifndef HOME_RENOVATION_CONTRACTOR_MANAGER_H
#define HOME_RENOVATION_CONTRACTOR_MANAGER_H
#pragma once

#include <vector>
#include <functional>

#include "Contractor.h"
#include "../utils/IdGenerator.h"

// ContractorManager owns every Contractor in the system.
//
// Invariants:
//   - Contractor names are unique. Calling contractor(...) with an existing name
//     updates the existing record instead of creating a duplicate.
//   - All heap memory (name, specialization) is owned by the manager.
//
// Copy semantics: deep copy (rule of three) - produces fully independent contractors.
class ContractorManager {
private:
    Contractor* head;
    IdGenerator idGen;

    // Frees the heap memory of one Contractor (its strings + the node).
    static void clearContractorMemory(Contractor* c);
    
    // Returns a deep-copied Contractor node.
    static Contractor* copyContractor(const Contractor* other);

public:
    explicit ContractorManager();
    ~ContractorManager();

    // Deep copy
    ContractorManager(const ContractorManager& other);
    ContractorManager& operator=(const ContractorManager& other);

    // CRUD - adds or updates a contractor with the given name
    Contractor* contractor(const char* name, const char* specialization, double hourlyRate);

    // Read operations
    std::vector<Contractor*> getAllContractorsCollection() const;
    Contractor* findContractorByName(const char* name) const;
    Contractor* findContractorById(uint32_t id) const;
    
    // Filtering helpers
    static std::vector<Contractor*> filterContractors(
        const std::vector<Contractor*>& contractors,
        const std::function<bool(Contractor*)>& predicate
    );
    
    static std::vector<Contractor*> findContractorsBySpecialization(
        const char* specialization,
        const std::vector<Contractor*>& contractors
    );
    
    static std::vector<Contractor*> findContractorsByMaxRate(
        double maxRate,
        const std::vector<Contractor*>& contractors
    );

    // Delete operations
    bool deleteContractor(uint32_t contractorId);
    void deleteAllContractors();

    // Display helpers
    static void displayContractor(const Contractor* c);
    void displayContractorList() const;
};

#endif
