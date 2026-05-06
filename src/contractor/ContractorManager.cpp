#include "ContractorManager.h"

#include <iostream>
#include <cstring>

using namespace std;

// ---- helpers ---------------------------------------------------------------

void ContractorManager::clearContractorMemory(Contractor* c) {
    if (!c) return;
    delete[] c->data.name;
    delete[] c->data.specialization;
    delete c;
}

Contractor* ContractorManager::copyContractor(const Contractor* other) {
    if (!other) return nullptr;
    
    Contractor* c = new Contractor();
    c->id = other->id;
    c->data.hourlyRate = other->data.hourlyRate;
    
    if (other->data.name) {
        c->data.name = new char[strlen(other->data.name) + 1];
        strcpy(c->data.name, other->data.name);
    }
    if (other->data.specialization) {
        c->data.specialization = new char[strlen(other->data.specialization) + 1];
        strcpy(c->data.specialization, other->data.specialization);
    }
    return c;
}

// ---- ctors / dtor / copy ---------------------------------------------------

ContractorManager::ContractorManager() : head(nullptr) {}

ContractorManager::~ContractorManager() {
    deleteAllContractors();
}

ContractorManager::ContractorManager(const ContractorManager& other)
    : head(nullptr), idGen(other.idGen) {
    for (Contractor* cur = other.head; cur; cur = cur->next) {
        Contractor* copy = copyContractor(cur);
        if (copy) {
            copy->next = head;
            head = copy;
        }
    }
}

ContractorManager& ContractorManager::operator=(const ContractorManager& other) {
    if (this == &other) return *this;
    
    deleteAllContractors();
    idGen = other.idGen;
    
    for (Contractor* cur = other.head; cur; cur = cur->next) {
        Contractor* copy = copyContractor(cur);
        if (copy) {
            copy->next = head;
            head = copy;
        }
    }
    return *this;
}

// ---- CRUD ------------------------------------------------------------------

Contractor* ContractorManager::contractor(const char* name, const char* specialization, double hourlyRate) {
    if (!name) return nullptr;
    
    // Check if contractor already exists (update case)
    Contractor* existing = findContractorByName(name);
    if (existing) {
        delete[] existing->data.specialization;
        if (specialization) {
            existing->data.specialization = new char[strlen(specialization) + 1];
            strcpy(existing->data.specialization, specialization);
        } else {
            existing->data.specialization = nullptr;
        }
        existing->data.hourlyRate = hourlyRate;
        return existing;
    }
    
    // Create new contractor
    Contractor* c = new Contractor();
    c->id = idGen.generateId();
    c->data.hourlyRate = hourlyRate;
    
    c->data.name = new char[strlen(name) + 1];
    strcpy(c->data.name, name);
    
    if (specialization) {
        c->data.specialization = new char[strlen(specialization) + 1];
        strcpy(c->data.specialization, specialization);
    }
    
    c->next = head;
    head = c;
    return c;
}

vector<Contractor*> ContractorManager::getAllContractorsCollection() const {
    vector<Contractor*> out;
    for (Contractor* cur = head; cur; cur = cur->next) {
        out.push_back(cur);
    }
    return out;
}

Contractor* ContractorManager::findContractorByName(const char* name) const {
    if (!name) return nullptr;
    for (Contractor* cur = head; cur; cur = cur->next) {
        if (cur->data.name && strcmp(cur->data.name, name) == 0) {
            return cur;
        }
    }
    return nullptr;
}

Contractor* ContractorManager::findContractorById(uint32_t id) const {
    for (Contractor* cur = head; cur; cur = cur->next) {
        if (cur->id == id) return cur;
    }
    return nullptr;
}

vector<Contractor*> ContractorManager::filterContractors(
    const vector<Contractor*>& contractors,
    const function<bool(Contractor*)>& predicate) {
    vector<Contractor*> out;
    for (Contractor* c : contractors) {
        if (predicate(c)) out.push_back(c);
    }
    return out;
}

vector<Contractor*> ContractorManager::findContractorsBySpecialization(
    const char* specialization,
    const vector<Contractor*>& contractors) {
    return filterContractors(contractors, [specialization](Contractor* c) {
        return c->data.specialization && strcmp(c->data.specialization, specialization) == 0;
    });
}

vector<Contractor*> ContractorManager::findContractorsByMaxRate(
    double maxRate,
    const vector<Contractor*>& contractors) {
    return filterContractors(contractors, [maxRate](Contractor* c) {
        return c->data.hourlyRate <= maxRate;
    });
}

bool ContractorManager::deleteContractor(uint32_t contractorId) {
    if (!head) return false;
    
    // If head matches
    if (head->id == contractorId) {
        Contractor* temp = head;
        head = head->next;
        clearContractorMemory(temp);
        return true;
    }
    
    // Search in list
    for (Contractor* cur = head; cur && cur->next; cur = cur->next) {
        if (cur->next->id == contractorId) {
            Contractor* temp = cur->next;
            cur->next = temp->next;
            clearContractorMemory(temp);
            return true;
        }
    }
    return false;
}

void ContractorManager::deleteAllContractors() {
    while (head) {
        Contractor* temp = head;
        head = head->next;
        clearContractorMemory(temp);
    }
}

void ContractorManager::displayContractor(const Contractor* c) {
    if (!c) return;
    cout << "Contractor | id=" << c->id
         << " | " << (c->data.name ? c->data.name : "?")
         << " | " << (c->data.specialization ? c->data.specialization : "General")
         << " | $" << c->data.hourlyRate << "/hr\n";
}

void ContractorManager::displayContractorList() const {
    cout << "--- Contractors ---\n";
    for (Contractor* c = head; c; c = c->next) {
        displayContractor(c);
    }
    cout << "-------------------\n";
}
