// main.cpp
// Demonstration of the Home Renovation Management System
//
// The program showcases:
//   * Contractor management (hiring, specializations, rates)
//   * Task creation and assignment to contractors
//   * Project management (organizing tasks by property)
//   * Cost calculation and status tracking
//   * Cascading updates across managers

#include <iostream>

#include "company/RenovationCompany.h"

using namespace std;

// Small helper to print section headers.
static void banner(const char* title) {
    cout << "\n=========== " << title << " ===========\n";
}

int main() {
    // ---- 1. Initialize the company -----------------------------------------
    RenovationCompany company;

    // ---- 2. Hire contractors -----------------------------------------------
    banner("Hiring Contractors");
    Contractor* cJohn   = company.hireContractor("John Smith",    "Plumbing",  50.00);
    Contractor* cMary   = company.hireContractor("Mary Johnson",  "Electrical", 55.00);
    Contractor* cBob    = company.hireContractor("Bob Wilson",    "Carpentry",  45.00);
    Contractor* cAlice  = company.hireContractor("Alice Brown",   "Plumbing",   48.00);
    company.displayContractors();

    // ---- 3. Create renovation tasks ----------------------------------------
    banner("Creating Renovation Tasks");
    RenovationTask* taskPlumbingFixture = company.createTask("Install new bathroom fixtures", 5.0);
    RenovationTask* taskWiring          = company.createTask("Rewire kitchen outlets", 8.0);
    RenovationTask* taskFlooring        = company.createTask("Replace hardwood flooring", 12.0);
    RenovationTask* taskPipeRepair      = company.createTask("Repair main water pipe", 3.0);
    company.displayTasks();

    // ---- 4. Assign tasks to contractors -----------------------------------
    banner("Assigning Tasks to Contractors");
    cout << "Assigning bathroom fixtures to John Smith...\n";
    company.assignTaskToContractor(taskPlumbingFixture->id, cJohn->id);
    
    cout << "Assigning wiring to Mary Johnson...\n";
    company.assignTaskToContractor(taskWiring->id, cMary->id);
    
    cout << "Assigning flooring to Bob Wilson...\n";
    company.assignTaskToContractor(taskFlooring->id, cBob->id);
    
    cout << "Assigning pipe repair to Alice Brown...\n";
    company.assignTaskToContractor(taskPipeRepair->id, cAlice->id);
    company.displayTasks();

    // ---- 5. Create renovation projects ------------------------------------
    banner("Starting Renovation Projects");
    Project* projDowntown = company.startProject("123 Main Street", "Sarah Mitchell");
    Project* projSuburban = company.startProject("456 Oak Avenue", "Tom Anderson");
    company.displayProjects();

    // ---- 6. Assign tasks to projects --------------------------------------
    banner("Organizing Tasks into Projects");
    cout << "Adding bathroom and plumbing tasks to Downtown project...\n";
    company.addTaskToProject(projDowntown->id, taskPlumbingFixture->id);
    company.addTaskToProject(projDowntown->id, taskPipeRepair->id);
    
    cout << "Adding electrical and flooring tasks to Suburban project...\n";
    company.addTaskToProject(projSuburban->id, taskWiring->id);
    company.addTaskToProject(projSuburban->id, taskFlooring->id);
    company.displayProjects();

    // ---- 7. Calculate costs -----------------------------------------------
    banner("Project Cost Estimates");
    double downtownCost = company.getProjectCost(projDowntown->id);
    double suburbanCost = company.getProjectCost(projSuburban->id);
    cout << "Downtown project (123 Main Street): $" << downtownCost << "\n";
    cout << "Suburban project (456 Oak Avenue): $" << suburbanCost << "\n";
    cout << "Total estimated revenue: $" << (downtownCost + suburbanCost) << "\n";

    // ---- 8. Complete tasks ------------------------------------------------
    banner("Completing Tasks");
    cout << "Marking bathroom fixtures as completed...\n";
    company.completeTask(taskPlumbingFixture->id);
    
    cout << "Marking wiring as completed...\n";
    company.completeTask(taskWiring->id);
    company.displayTasks();

    // ---- 9. Final company status ------------------------------------------
    company.displayCompanyStatus();

    cout << "All renovation projects managed successfully!\n";
    return 0;
}
