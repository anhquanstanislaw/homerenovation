#ifndef HOME_RENOVATION_PROJECT_MANAGER_H
#define HOME_RENOVATION_PROJECT_MANAGER_H
#pragma once

#include <vector>
#include <functional>

#include "Project.h"
#include "../utils/IdGenerator.h"

// Forward declarations
class TaskManager;

// ProjectManager owns every Project in the system.
//
// Invariants:
//   - Project addresses are unique. Calling project(...) with an existing address
//     updates the existing record instead of creating a duplicate.
//   - Task pointers in projects are non-owning (owned by TaskManager).
//   - All heap memory (address, clientName) is owned by the manager.
//
// Copy semantics: deep copy (rule of three) - produces fully independent projects.
class ProjectManager {
private:
    Project* head;
    IdGenerator idGen;
    TaskManager* taskManager;  // back-reference for cascading deletion
    const int MAX_PROJECTS = 5;

    // Frees the heap memory of one Project (its strings + the node).
    static void clearProjectMemory(Project* p);
    
    // Returns a deep-copied Project node.
    static Project* copyProject(const Project* other);

public:
    explicit ProjectManager(TaskManager* taskManager = nullptr);
    ~ProjectManager();

    // Deep copy
    ProjectManager(const ProjectManager& other);
    ProjectManager& operator=(const ProjectManager& other);

    // CRUD - adds or updates a project with the given address
    Project* project(const char* address, const char* clientName);

    // Read operations
    std::vector<Project*> getAllProjectsCollection() const;
    Project* findProjectByAddress(const char* address) const;
    Project* findProjectById(uint32_t id) const;
    
    // Filtering helpers
    static std::vector<Project*> filterProjects(
        const std::vector<Project*>& projects,
        const std::function<bool(Project*)>& predicate
    );
    
    static std::vector<Project*> findProjectsByClient(
        const char* clientName,
        const std::vector<Project*>& projects
    );

    // Task management
    bool addTaskToProject(uint32_t projectId, RenovationTask* task);
    bool addTaskToProject(uint32_t projectId, uint32_t taskId);
    bool removeTaskFromProject(uint32_t projectId, uint32_t taskId);
    
    // Business logic
    int getProjectTaskCount(uint32_t projectId) const;
    double calculateProjectCost(uint32_t projectId) const;

    // Delete operations
    bool deleteProject(uint32_t projectId);
    void deleteAllProjects();

    // Display helpers
    static void displayProject(const Project* p);
    void displayProjectList() const;

    // Wires the manager into the TaskManager for cascading deletion.
    void setTaskManager(TaskManager* mgr);
};

#endif
