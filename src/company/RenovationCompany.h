#ifndef HOME_RENOVATION_COMPANY_H
#define HOME_RENOVATION_COMPANY_H
#pragma once

#include "../contractor/ContractorManager.h"
#include "../task/TaskManager.h"
#include "../project/ProjectManager.h"

// RenovationCompany is the top-level manager that coordinates all subsystems.
//
// It manages:
//   - Contractors (skilled workers)
//   - Tasks (units of work)
//   - Projects (property renovation assignments)
//
// The company enforces business rules and coordinates between managers.
class RenovationCompany {
private:
    ContractorManager contractorMgr;
    TaskManager taskMgr;
    ProjectManager projectMgr;
    
    const int MAX_PROJECTS = 5;

public:
    RenovationCompany();
    ~RenovationCompany();

    // Contractor management
    Contractor* hireContractor(const char* name, const char* specialization, double hourlyRate);
    bool fireContractor(uint32_t contractorId);
    void displayContractors() const;

    // Task management
    RenovationTask* createTask(const char* description, double estimatedDuration);
    bool assignTaskToContractor(uint32_t taskId, uint32_t contractorId);
    bool completeTask(uint32_t taskId);
    void displayTasks() const;

    // Project management
    Project* startProject(const char* address, const char* clientName);
    bool addTaskToProject(uint32_t projectId, uint32_t taskId);
    double getProjectCost(uint32_t projectId) const;
    void displayProjects() const;

    // Company status
    void displayCompanyStatus() const;
    
    // Business logic
    void autoAssignContractors(uint32_t projectId, const char* requiredSpecialization);
};

#endif
