#ifndef HOME_RENOVATION_PROJECT_H
#define HOME_RENOVATION_PROJECT_H
#pragma once

#include <vector>

// Forward declarations
struct RenovationTask;

// ProjectData groups all copyable information about a project.
// `propertyAddress` and `clientName` are heap-allocated C-strings (manager owns them).
struct ProjectData {
    char* propertyAddress{nullptr};
    char* clientName{nullptr};
    std::vector<RenovationTask*> tasks;  // non-owning pointers to tasks
};

// Project is a node in ProjectManager's intrusive linked list.
//   id        - unique identifier issued by ProjectManager.
//   data      - project info (heap-owned strings + task references).
//   next      - intrusive singly-linked-list pointer.
struct Project {
    uint32_t id{0};
    ProjectData data{};
    Project* next{nullptr};
};

#endif
