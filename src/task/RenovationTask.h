#ifndef HOME_RENOVATION_TASK_H
#define HOME_RENOVATION_TASK_H
#pragma once

#include <cstdint>
#include "../utils/TaskStatus.h"

// Forward declaration to avoid circular dependency.
struct Contractor;

// RenovationTaskData groups all copyable information about a task.
// `description` is heap-allocated C-string (manager owns it).
struct RenovationTaskData {
    char* description{nullptr};
    double estimatedDuration{0.0};  // in hours
    TaskStatus status{PENDING};
    Contractor* assignedContractor{nullptr};  // non-owning pointer
};

// RenovationTask is a node in TaskManager's intrusive linked list.
//   id        - unique identifier issued by TaskManager.
//   data      - task info (heap-owned strings).
//   next      - intrusive singly-linked-list pointer.
struct RenovationTask {
    uint32_t id{0};
    RenovationTaskData data{};
    RenovationTask* next{nullptr};
};

#endif
