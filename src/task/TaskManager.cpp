#include "TaskManager.h"

#include <iostream>
#include <cstring>

#include "../contractor/Contractor.h"

using namespace std;

// ---- helpers ---------------------------------------------------------------

void TaskManager::clearTaskMemory(RenovationTask* t) {
    if (!t) return;
    delete[] t->data.description;
    delete t;
}

RenovationTask* TaskManager::copyTask(const RenovationTask* other) {
    if (!other) return nullptr;
    
    RenovationTask* t = new RenovationTask();
    t->id = other->id;
    t->data.estimatedDuration = other->data.estimatedDuration;
    t->data.status = other->data.status;
    t->data.assignedContractor = other->data.assignedContractor;
    
    if (other->data.description) {
        t->data.description = new char[strlen(other->data.description) + 1];
        strcpy(t->data.description, other->data.description);
    }
    return t;
}

// ---- ctors / dtor / copy ---------------------------------------------------

TaskManager::TaskManager() : head(nullptr) {}

TaskManager::~TaskManager() {
    deleteAllTasks();
}

TaskManager::TaskManager(const TaskManager& other)
    : head(nullptr), idGen(other.idGen) {
    for (RenovationTask* cur = other.head; cur; cur = cur->next) {
        RenovationTask* copy = copyTask(cur);
        if (copy) {
            copy->next = head;
            head = copy;
        }
    }
}

TaskManager& TaskManager::operator=(const TaskManager& other) {
    if (this == &other) return *this;
    
    deleteAllTasks();
    idGen = other.idGen;
    
    for (RenovationTask* cur = other.head; cur; cur = cur->next) {
        RenovationTask* copy = copyTask(cur);
        if (copy) {
            copy->next = head;
            head = copy;
        }
    }
    return *this;
}

// ---- CRUD ------------------------------------------------------------------

RenovationTask* TaskManager::createTask(const char* description, double estimatedDuration) {
    if (!description || estimatedDuration <= 0) return nullptr;
    
    RenovationTask* t = new RenovationTask();
    t->id = idGen.generateId();
    t->data.estimatedDuration = estimatedDuration;
    t->data.status = PENDING;
    t->data.assignedContractor = nullptr;
    
    t->data.description = new char[strlen(description) + 1];
    strcpy(t->data.description, description);
    
    t->next = head;
    head = t;
    return t;
}

vector<RenovationTask*> TaskManager::getAllTasksCollection() const {
    vector<RenovationTask*> out;
    for (RenovationTask* cur = head; cur; cur = cur->next) {
        out.push_back(cur);
    }
    return out;
}

RenovationTask* TaskManager::findTaskById(uint32_t id) const {
    for (RenovationTask* cur = head; cur; cur = cur->next) {
        if (cur->id == id) return cur;
    }
    return nullptr;
}

vector<RenovationTask*> TaskManager::findTasksByStatus(TaskStatus status) const {
    vector<RenovationTask*> out;
    for (RenovationTask* cur = head; cur; cur = cur->next) {
        if (cur->data.status == status) out.push_back(cur);
    }
    return out;
}

vector<RenovationTask*> TaskManager::findTasksByContractor(uint32_t contractorId) const {
    vector<RenovationTask*> out;
    for (RenovationTask* cur = head; cur; cur = cur->next) {
        if (cur->data.assignedContractor && cur->data.assignedContractor->id == contractorId) {
            out.push_back(cur);
        }
    }
    return out;
}

vector<RenovationTask*> TaskManager::filterTasks(
    const vector<RenovationTask*>& tasks,
    const function<bool(RenovationTask*)>& predicate) {
    vector<RenovationTask*> out;
    for (RenovationTask* t : tasks) {
        if (predicate(t)) out.push_back(t);
    }
    return out;
}

bool TaskManager::updateTaskStatus(uint32_t taskId, TaskStatus newStatus) {
    RenovationTask* t = findTaskById(taskId);
    if (!t) return false;
    t->data.status = newStatus;
    return true;
}

bool TaskManager::assignContractor(uint32_t taskId, Contractor* contractor) {
    RenovationTask* t = findTaskById(taskId);
    if (!t || !contractor) return false;
    t->data.assignedContractor = contractor;
    t->data.status = ACTIVE;
    return true;
}

bool TaskManager::unassignContractor(uint32_t taskId) {
    RenovationTask* t = findTaskById(taskId);
    if (!t) return false;
    t->data.assignedContractor = nullptr;
    t->data.status = PENDING;
    return true;
}

double TaskManager::calculateTaskCost(uint32_t taskId) const {
    RenovationTask* t = findTaskById(taskId);
    if (!t || !t->data.assignedContractor) return 0.0;
    return t->data.estimatedDuration * t->data.assignedContractor->data.hourlyRate;
}

bool TaskManager::deleteTask(uint32_t taskId) {
    if (!head) return false;
    
    // If head matches
    if (head->id == taskId) {
        RenovationTask* temp = head;
        head = head->next;
        clearTaskMemory(temp);
        return true;
    }
    
    // Search in list
    for (RenovationTask* cur = head; cur && cur->next; cur = cur->next) {
        if (cur->next->id == taskId) {
            RenovationTask* temp = cur->next;
            cur->next = temp->next;
            clearTaskMemory(temp);
            return true;
        }
    }
    return false;
}

void TaskManager::deleteAllTasks() {
    while (head) {
        RenovationTask* temp = head;
        head = head->next;
        clearTaskMemory(temp);
    }
}

void TaskManager::displayTask(const RenovationTask* t) {
    if (!t) return;
    cout << "Task | id=" << t->id
         << " | " << (t->data.description ? t->data.description : "?")
         << " | " << t->data.estimatedDuration << "hrs"
         << " | status=" << t->data.status
         << " | contractor=" << (t->data.assignedContractor ? 
                (t->data.assignedContractor->data.name ? t->data.assignedContractor->data.name : "?") : "Unassigned")
         << "\n";
}

void TaskManager::displayTaskList() const {
    cout << "--- Renovation Tasks ---\n";
    for (RenovationTask* t = head; t; t = t->next) {
        displayTask(t);
    }
    cout << "------------------------\n";
}
