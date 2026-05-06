#include "ProjectManager.h"

#include <iostream>
#include <cstring>
#include <algorithm>

#include "../task/RenovationTask.h"
#include "../contractor/Contractor.h"

using namespace std;

// ---- helpers ---------------------------------------------------------------

void ProjectManager::clearProjectMemory(Project* p) {
    if (!p) return;
    delete[] p->data.propertyAddress;
    delete[] p->data.clientName;
    p->data.tasks.clear();
    delete p;
}

Project* ProjectManager::copyProject(const Project* other) {
    if (!other) return nullptr;
    
    Project* p = new Project();
    p->id = other->id;
    p->data.tasks = other->data.tasks;  // copy pointers
    
    if (other->data.propertyAddress) {
        p->data.propertyAddress = new char[strlen(other->data.propertyAddress) + 1];
        strcpy(p->data.propertyAddress, other->data.propertyAddress);
    }
    if (other->data.clientName) {
        p->data.clientName = new char[strlen(other->data.clientName) + 1];
        strcpy(p->data.clientName, other->data.clientName);
    }
    return p;
}

// ---- ctors / dtor / copy ---------------------------------------------------

ProjectManager::ProjectManager(TaskManager* taskManager)
    : head(nullptr), taskManager(taskManager) {}

ProjectManager::~ProjectManager() {
    deleteAllProjects();
}

ProjectManager::ProjectManager(const ProjectManager& other)
    : head(nullptr), idGen(other.idGen), taskManager(other.taskManager) {
    for (Project* cur = other.head; cur; cur = cur->next) {
        Project* copy = copyProject(cur);
        if (copy) {
            copy->next = head;
            head = copy;
        }
    }
}

ProjectManager& ProjectManager::operator=(const ProjectManager& other) {
    if (this == &other) return *this;
    
    deleteAllProjects();
    idGen = other.idGen;
    taskManager = other.taskManager;
    
    for (Project* cur = other.head; cur; cur = cur->next) {
        Project* copy = copyProject(cur);
        if (copy) {
            copy->next = head;
            head = copy;
        }
    }
    return *this;
}

// ---- CRUD ------------------------------------------------------------------

Project* ProjectManager::project(const char* address, const char* clientName) {
    if (!address) return nullptr;
    
    // Check if project already exists (update case)
    Project* existing = findProjectByAddress(address);
    if (existing) {
        delete[] existing->data.clientName;
        if (clientName) {
            existing->data.clientName = new char[strlen(clientName) + 1];
            strcpy(existing->data.clientName, clientName);
        } else {
            existing->data.clientName = nullptr;
        }
        return existing;
    }
    
    // Create new project
    Project* p = new Project();
    p->id = idGen.generateId();
    
    p->data.propertyAddress = new char[strlen(address) + 1];
    strcpy(p->data.propertyAddress, address);
    
    if (clientName) {
        p->data.clientName = new char[strlen(clientName) + 1];
        strcpy(p->data.clientName, clientName);
    }
    
    p->next = head;
    head = p;
    return p;
}

vector<Project*> ProjectManager::getAllProjectsCollection() const {
    vector<Project*> out;
    for (Project* cur = head; cur; cur = cur->next) {
        out.push_back(cur);
    }
    return out;
}

Project* ProjectManager::findProjectByAddress(const char* address) const {
    if (!address) return nullptr;
    for (Project* cur = head; cur; cur = cur->next) {
        if (cur->data.propertyAddress && strcmp(cur->data.propertyAddress, address) == 0) {
            return cur;
        }
    }
    return nullptr;
}

Project* ProjectManager::findProjectById(uint32_t id) const {
    for (Project* cur = head; cur; cur = cur->next) {
        if (cur->id == id) return cur;
    }
    return nullptr;
}

vector<Project*> ProjectManager::filterProjects(
    const vector<Project*>& projects,
    const function<bool(Project*)>& predicate) {
    vector<Project*> out;
    for (Project* p : projects) {
        if (predicate(p)) out.push_back(p);
    }
    return out;
}

vector<Project*> ProjectManager::findProjectsByClient(
    const char* clientName,
    const vector<Project*>& projects) {
    return filterProjects(projects, [clientName](Project* p) {
        return p->data.clientName && strcmp(p->data.clientName, clientName) == 0;
    });
}

bool ProjectManager::addTaskToProject(uint32_t projectId, RenovationTask* task) {
    Project* p = findProjectById(projectId);
    if (!p || !task) return false;
    
    // Check for duplicates
    for (auto t : p->data.tasks) {
        if (t && t->id == task->id) return false;
    }
    
    // Add the task to the project
    p->data.tasks.push_back(task);
    return true;
}

bool ProjectManager::addTaskToProject(uint32_t projectId, uint32_t taskId) {
    Project* p = findProjectById(projectId);
    if (!p || !taskManager) return false;
    
    // Look up the task in TaskManager and add it
    // Note: We need to add a public accessor to TaskManager for this
    // For now, return false since we can't access the task
    return false;
}

bool ProjectManager::removeTaskFromProject(uint32_t projectId, uint32_t taskId) {
    Project* p = findProjectById(projectId);
    if (!p) return false;
    
    auto it = find_if(p->data.tasks.begin(), p->data.tasks.end(),
        [taskId](RenovationTask* t) { return (t != nullptr) && (t->id == taskId); });
    
    if (it != p->data.tasks.end()) {
        p->data.tasks.erase(it);
        return true;
    }
    return false;
}

int ProjectManager::getProjectTaskCount(uint32_t projectId) const {
    Project* p = findProjectById(projectId);
    return p ? p->data.tasks.size() : 0;
}

double ProjectManager::calculateProjectCost(uint32_t projectId) const {
    Project* p = findProjectById(projectId);
    if (!p) return 0.0;
    
    double total = 0.0;
    for (auto task : p->data.tasks) {
        if (task && task->data.assignedContractor) {
            total += task->data.estimatedDuration * task->data.assignedContractor->data.hourlyRate;
        }
    }
    return total;
}

bool ProjectManager::deleteProject(uint32_t projectId) {
    if (!head) return false;
    
    // If head matches
    if (head->id == projectId) {
        Project* temp = head;
        head = head->next;
        clearProjectMemory(temp);
        return true;
    }
    
    // Search in list
    for (Project* cur = head; cur && cur->next; cur = cur->next) {
        if (cur->next->id == projectId) {
            Project* temp = cur->next;
            cur->next = temp->next;
            clearProjectMemory(temp);
            return true;
        }
    }
    return false;
}

void ProjectManager::deleteAllProjects() {
    while (head) {
        Project* temp = head;
        head = head->next;
        clearProjectMemory(temp);
    }
}

void ProjectManager::displayProject(const Project* p) {
    if (!p) return;
    cout << "Project | id=" << p->id
         << " | " << (p->data.propertyAddress ? p->data.propertyAddress : "?")
         << " | Client: " << (p->data.clientName ? p->data.clientName : "?")
         << " | Tasks: " << p->data.tasks.size()
         << "\n";
}

void ProjectManager::displayProjectList() const {
    cout << "--- Projects ---\n";
    for (Project* p = head; p; p = p->next) {
        displayProject(p);
    }
    cout << "----------------\n";
}

void ProjectManager::setTaskManager(TaskManager* mgr) {
    taskManager = mgr;
}
