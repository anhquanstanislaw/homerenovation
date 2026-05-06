#ifndef HOME_RENOVATION_TASK_MANAGER_H
#define HOME_RENOVATION_TASK_MANAGER_H
#pragma once

#include <vector>
#include <functional>

#include "RenovationTask.h"
#include "../utils/IdGenerator.h"

// Forward declaration
class ProjectManager;

// TaskManager owns every RenovationTask in the system.
//
// Invariants:
//   - All heap memory (description) is owned by the manager.
//   - Contractor pointers are non-owning (owned by ContractorManager).
//
// Copy semantics: deep copy (rule of three) - produces fully independent tasks.
class TaskManager {
private:
    RenovationTask* head;
    IdGenerator idGen;

    // Frees the heap memory of one RenovationTask (its strings + the node).
    static void clearTaskMemory(RenovationTask* t);
    
    // Returns a deep-copied RenovationTask node.
    static RenovationTask* copyTask(const RenovationTask* other);

public:
    explicit TaskManager();
    ~TaskManager();

    // Deep copy
    TaskManager(const TaskManager& other);
    TaskManager& operator=(const TaskManager& other);

    // CRUD - adds a new task
    RenovationTask* createTask(const char* description, double estimatedDuration);

    // Read operations
    std::vector<RenovationTask*> getAllTasksCollection() const;
    RenovationTask* findTaskById(uint32_t id) const;
    std::vector<RenovationTask*> findTasksByStatus(TaskStatus status) const;
    std::vector<RenovationTask*> findTasksByContractor(uint32_t contractorId) const;
    
    // Filtering helpers
    static std::vector<RenovationTask*> filterTasks(
        const std::vector<RenovationTask*>& tasks,
        const std::function<bool(RenovationTask*)>& predicate
    );

    // Update operations
    bool updateTaskStatus(uint32_t taskId, TaskStatus newStatus);
    bool assignContractor(uint32_t taskId, Contractor* contractor);
    bool unassignContractor(uint32_t taskId);

    // Business logic
    double calculateTaskCost(uint32_t taskId) const;

    // Delete operations
    bool deleteTask(uint32_t taskId);
    void deleteAllTasks();

    // Display helpers
    static void displayTask(const RenovationTask* t);
    void displayTaskList() const;
};

#endif
