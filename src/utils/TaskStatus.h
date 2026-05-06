#ifndef HOME_RENOVATION_TASK_STATUS_H
#define HOME_RENOVATION_TASK_STATUS_H
#pragma once

// Status of a renovation task throughout its lifecycle.
enum TaskStatus {
    PENDING,    // Not yet assigned or started
    ACTIVE,     // Currently in progress
    COMPLETED   // Work finished
};

#endif
