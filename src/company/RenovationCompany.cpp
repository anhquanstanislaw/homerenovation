#include "RenovationCompany.h"

#include <iostream>

using namespace std;

RenovationCompany::RenovationCompany()
    : contractorMgr(), taskMgr(), projectMgr(&taskMgr) {}

RenovationCompany::~RenovationCompany() {}

// ---- Contractor Management -------------------------------------------------

Contractor* RenovationCompany::hireContractor(const char* name, const char* specialization, double hourlyRate) {
    if (hourlyRate <= 0) return nullptr;
    return contractorMgr.contractor(name, specialization, hourlyRate);
}

bool RenovationCompany::fireContractor(uint32_t contractorId) {
    return contractorMgr.deleteContractor(contractorId);
}

void RenovationCompany::displayContractors() const {
    contractorMgr.displayContractorList();
}

// ---- Task Management -------------------------------------------------------

RenovationTask* RenovationCompany::createTask(const char* description, double estimatedDuration) {
    if (!description || estimatedDuration <= 0) return nullptr;
    return taskMgr.createTask(description, estimatedDuration);
}

bool RenovationCompany::assignTaskToContractor(uint32_t taskId, uint32_t contractorId) {
    Contractor* c = contractorMgr.findContractorById(contractorId);
    if (!c) return false;
    return taskMgr.assignContractor(taskId, c);
}

bool RenovationCompany::completeTask(uint32_t taskId) {
    return taskMgr.updateTaskStatus(taskId, COMPLETED);
}

void RenovationCompany::displayTasks() const {
    taskMgr.displayTaskList();
}

// ---- Project Management ----------------------------------------------------

Project* RenovationCompany::startProject(const char* address, const char* clientName) {
    auto allProjects = projectMgr.getAllProjectsCollection();
    if (allProjects.size() >= MAX_PROJECTS) {
        cout << "Error: Maximum number of active projects reached (" << MAX_PROJECTS << ")\n";
        return nullptr;
    }
    return projectMgr.project(address, clientName);
}

bool RenovationCompany::addTaskToProject(uint32_t projectId, uint32_t taskId) {
    return projectMgr.addTaskToProject(projectId, taskId);
}

double RenovationCompany::getProjectCost(uint32_t projectId) const {
    return projectMgr.calculateProjectCost(projectId);
}

void RenovationCompany::displayProjects() const {
    projectMgr.displayProjectList();
}

// ---- Company Status --------------------------------------------------------

void RenovationCompany::displayCompanyStatus() const {
    cout << "\n========== COMPANY STATUS ==========\n";
    displayContractors();
    displayProjects();
    displayTasks();
    cout << "====================================\n\n";
}

// ---- Business Logic --------------------------------------------------------

void RenovationCompany::autoAssignContractors(uint32_t projectId, const char* requiredSpecialization) {
    if (!requiredSpecialization) return;
    
    Project* proj = projectMgr.findProjectById(projectId);
    if (!proj) return;
    
    auto contractors = contractorMgr.getAllContractorsCollection();
    auto qualified = ContractorManager::findContractorsBySpecialization(requiredSpecialization, contractors);
    
    if (qualified.empty()) {
        cout << "No contractors found with specialization: " << requiredSpecialization << "\n";
        return;
    }
    
    // Assign first available contractor (simple heuristic)
    Contractor* selectedContractor = qualified[0];
    
    // Auto-assign to all unassigned tasks of this type
    auto allTasks = taskMgr.getAllTasksCollection();
    for (RenovationTask* t : allTasks) {
        if (t && t->data.status == PENDING && t->data.assignedContractor == nullptr) {
            taskMgr.assignContractor(t->id, selectedContractor);
            cout << "Auto-assigned task " << t->id << " to " << selectedContractor->data.name << "\n";
        }
    }
}
