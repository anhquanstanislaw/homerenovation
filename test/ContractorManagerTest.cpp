// ContractorManagerTest.cpp
// Tests for hiring contractors, finding them, and managing their info

#include <iostream>
#include <cstring>
#include "contractor/ContractorManager.h"

using namespace std;

void testContractorManager() {
    cout << "  [Test 1] Can we hire a contractor?\n";
    {
        ContractorManager mgr;
        Contractor* c = mgr.contractor("John Smith", "Plumbing", 50.0);
        
        // Check contractor was created
        if (c == nullptr) throw "Failed to create contractor";
        if (c->id == 0) throw "Contractor has invalid ID";
        if (strcmp(c->data.name, "John Smith") != 0) throw "Contractor name is wrong";
        if (strcmp(c->data.specialization, "Plumbing") != 0) throw "Contractor specialization is wrong";
        if (c->data.hourlyRate != 50.0) throw "Contractor hourly rate is wrong";
        
        cout << "    ✓ Contractor hired: " << c->data.name << " (ID: " << c->id << ")\n";
    }

    cout << "  [Test 2] Can we hire multiple contractors?\n";
    {
        ContractorManager mgr;
        Contractor* c1 = mgr.contractor("John Smith", "Plumbing", 50.0);
        Contractor* c2 = mgr.contractor("Mary Johnson", "Electrical", 55.0);
        Contractor* c3 = mgr.contractor("Bob Wilson", "Carpentry", 45.0);
        
        if (c1->id == c2->id || c2->id == c3->id || c1->id == c3->id) {
            throw "Contractors have duplicate IDs";
        }
        
        cout << "    ✓ Hired 3 contractors with unique IDs\n";
    }

    cout << "  [Test 3] Can we find a contractor by name?\n";
    {
        ContractorManager mgr;
        mgr.contractor("John Smith", "Plumbing", 50.0);
        mgr.contractor("Mary Johnson", "Electrical", 55.0);
        
        Contractor* found = mgr.findContractorByName("John Smith");
        if (found == nullptr) throw "Failed to find contractor by name";
        if (strcmp(found->data.name, "John Smith") != 0) throw "Found wrong contractor";
        
        cout << "    ✓ Found contractor 'John Smith' by name\n";
    }

    cout << "  [Test 4] Can we find a contractor by ID?\n";
    {
        ContractorManager mgr;
        Contractor* original = mgr.contractor("John Smith", "Plumbing", 50.0);
        uint32_t id = original->id;
        
        Contractor* found = mgr.findContractorById(id);
        if (found == nullptr) throw "Failed to find contractor by ID";
        if (found->id != id) throw "Found contractor has wrong ID";
        
        cout << "    ✓ Found contractor by ID: " << id << "\n";
    }

    cout << "  [Test 5] Does hiring with same name update existing contractor?\n";
    {
        ContractorManager mgr;
        Contractor* c1 = mgr.contractor("John Smith", "Plumbing", 50.0);
        uint32_t originalId = c1->id;
        
        Contractor* c2 = mgr.contractor("John Smith", "Electrical", 60.0);
        
        // Should be the same contractor (same ID), but updated
        if (c2->id != originalId) throw "Hiring same name created duplicate instead of updating";
        if (strcmp(c2->data.specialization, "Electrical") != 0) throw "Specialization not updated";
        if (c2->data.hourlyRate != 60.0) throw "Hourly rate not updated";
        
        cout << "    ✓ Hiring same name updates existing contractor\n";
    }

    cout << "  [Test 6] Can we get all contractors?\n";
    {
        ContractorManager mgr;
        mgr.contractor("John Smith", "Plumbing", 50.0);
        mgr.contractor("Mary Johnson", "Electrical", 55.0);
        mgr.contractor("Bob Wilson", "Carpentry", 45.0);
        
        vector<Contractor*> all = mgr.getAllContractorsCollection();
        if (all.size() != 3) throw "getAllContractorsCollection returned wrong count";
        
        cout << "    ✓ Retrieved all 3 contractors\n";
    }

    cout << "  [Test 7] Can we find contractors by specialization?\n";
    {
        ContractorManager mgr;
        mgr.contractor("John Smith", "Plumbing", 50.0);
        mgr.contractor("Alice Brown", "Plumbing", 48.0);
        mgr.contractor("Mary Johnson", "Electrical", 55.0);
        
        auto all = mgr.getAllContractorsCollection();
        auto plumbers = mgr.findContractorsBySpecialization("Plumbing", all);
        
        if (plumbers.size() != 2) throw "Wrong number of plumbers found";
        
        cout << "    ✓ Found 2 plumbers out of 3 contractors\n";
    }

    cout << "  [Test 8] Can we find contractors by max hourly rate?\n";
    {
        ContractorManager mgr;
        mgr.contractor("John Smith", "Plumbing", 50.0);
        mgr.contractor("Mary Johnson", "Electrical", 55.0);
        mgr.contractor("Bob Wilson", "Carpentry", 45.0);
        
        auto all = mgr.getAllContractorsCollection();
        auto cheapest = mgr.findContractorsByMaxRate(50.0, all);
        
        if (cheapest.size() != 2) throw "Wrong number of affordable contractors";
        
        cout << "    ✓ Found 2 contractors with rate <= $50/hour\n";
    }

    cout << "  [Test 9] Can we delete a contractor?\n";
    {
        ContractorManager mgr;
        Contractor* c = mgr.contractor("John Smith", "Plumbing", 50.0);
        uint32_t id = c->id;
        
        bool deleted = mgr.deleteContractor(id);
        if (!deleted) throw "Failed to delete contractor";
        
        Contractor* found = mgr.findContractorById(id);
        if (found != nullptr) throw "Contractor still exists after deletion";
        
        cout << "    ✓ Contractor deleted successfully\n";
    }

    cout << "  [Test 10] Does deleting non-existent contractor return false?\n";
    {
        ContractorManager mgr;
        bool deleted = mgr.deleteContractor(999);  // ID that doesn't exist
        if (deleted) throw "Should not delete non-existent contractor";
        
        cout << "    ✓ Correctly returned false for non-existent contractor\n";
    }

    cout << "  All Contractor Manager tests passed!\n";
}
