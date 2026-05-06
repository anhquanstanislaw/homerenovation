// TaskManagerTest.cpp
// Tests for creating tasks, assigning contractors, and tracking status

#include <iostream>
#include <cstring>
#include "task/TaskManager.h"
#include "contractor/ContractorManager.h"
#include "utils/TaskStatus.h"

using namespace std;

void testTaskManager() {
    cout << "  [Test 1] Can we create a task?\n";
    {
        TaskManager taskMgr;
        RenovationTask* task = taskMgr.createTask("Install plumbing fixtures", 5.0);
        
        if (task == nullptr) throw "Failed to create task";
        if (task->id == 0) throw "Task has invalid ID";
        if (strcmp(task->data.description, "Install plumbing fixtures") != 0) {
            throw "Task description is wrong";
        }
        if (task->data.estimatedDuration != 5.0) throw "Task duration is wrong";
        if (task->data.status != PENDING) throw "New task should be PENDING";
        
        cout << "    ✓ Task created: " << task->data.description << " (ID: " << task->id << ")\n";
    }

    cout << "  [Test 2] Can we create multiple tasks?\n";
    {
        TaskManager taskMgr;
        RenovationTask* t1 = taskMgr.createTask("Plumbing work", 5.0);
        RenovationTask* t2 = taskMgr.createTask("Electrical work", 8.0);
        RenovationTask* t3 = taskMgr.createTask("Carpentry work", 12.0);
        
        if (t1->id == t2->id || t2->id == t3->id || t1->id == t3->id) {
            throw "Tasks have duplicate IDs";
        }
        
        cout << "    ✓ Created 3 tasks with unique IDs\n";
    }

    cout << "  [Test 3] Can we find a task by ID?\n";
    {
        TaskManager taskMgr;
        RenovationTask* original = taskMgr.createTask("Install fixtures", 5.0);
        uint32_t id = original->id;
        
        RenovationTask* found = taskMgr.findTaskById(id);
        if (found == nullptr) throw "Failed to find task by ID";
        if (found->id != id) throw "Found task has wrong ID";
        
        cout << "    ✓ Found task by ID: " << id << "\n";
    }

    cout << "  [Test 4] Can we get all tasks?\n";
    {
        TaskManager taskMgr;
        taskMgr.createTask("Plumbing work", 5.0);
        taskMgr.createTask("Electrical work", 8.0);
        taskMgr.createTask("Carpentry work", 12.0);
        
        vector<RenovationTask*> all = taskMgr.getAllTasksCollection();
        if (all.size() != 3) throw "getAllTasksCollection returned wrong count";
        
        cout << "    ✓ Retrieved all 3 tasks\n";
    }

    cout << "  [Test 5] Can we assign a contractor to a task?\n";
    {
        TaskManager taskMgr;
        ContractorManager contractorMgr;
        
        Contractor* contractor = contractorMgr.contractor("John Smith", "Plumbing", 50.0);
        RenovationTask* task = taskMgr.createTask("Install fixtures", 5.0);
        
        bool assigned = taskMgr.assignContractor(task->id, contractor);
        if (!assigned) throw "Failed to assign contractor to task";
        if (task->data.assignedContractor != contractor) throw "Task not pointing to correct contractor";
        
        cout << "    ✓ Contractor assigned to task\n";
    }

    cout << "  [Test 6] Can we unassign a contractor from a task?\n";
    {
        TaskManager taskMgr;
        ContractorManager contractorMgr;
        
        Contractor* contractor = contractorMgr.contractor("John Smith", "Plumbing", 50.0);
        RenovationTask* task = taskMgr.createTask("Install fixtures", 5.0);
        
        taskMgr.assignContractor(task->id, contractor);
        bool unassigned = taskMgr.unassignContractor(task->id);
        
        if (!unassigned) throw "Failed to unassign contractor";
        if (task->data.assignedContractor != nullptr) throw "Contractor still assigned";
        
        cout << "    ✓ Contractor unassigned from task\n";
    }

    cout << "  [Test 7] Can we update task status?\n";
    {
        TaskManager taskMgr;
        RenovationTask* task = taskMgr.createTask("Install fixtures", 5.0);
        
        if (task->data.status != PENDING) throw "New task should be PENDING";
        
        bool updated = taskMgr.updateTaskStatus(task->id, ACTIVE);
        if (!updated) throw "Failed to update status to ACTIVE";
        if (task->data.status != ACTIVE) throw "Status not changed to ACTIVE";
        
        updated = taskMgr.updateTaskStatus(task->id, COMPLETED);
        if (!updated) throw "Failed to update status to COMPLETED";
        if (task->data.status != COMPLETED) throw "Status not changed to COMPLETED";
        
        cout << "    ✓ Task status updated: PENDING → ACTIVE → COMPLETED\n";
    }

    cout << "  [Test 8] Can we find tasks by status?\n";
    {
        TaskManager taskMgr;
        RenovationTask* t1 = taskMgr.createTask("Task 1", 5.0);
        RenovationTask* t2 = taskMgr.createTask("Task 2", 8.0);
        RenovationTask* t3 = taskMgr.createTask("Task 3", 12.0);
        
        taskMgr.updateTaskStatus(t1->id, COMPLETED);
        taskMgr.updateTaskStatus(t2->id, ACTIVE);
        // t3 stays PENDING
        
        auto pending = taskMgr.findTasksByStatus(PENDING);
        if (pending.size() != 1) throw "Wrong number of PENDING tasks";
        
        auto active = taskMgr.findTasksByStatus(ACTIVE);
        if (active.size() != 1) throw "Wrong number of ACTIVE tasks";
        
        auto completed = taskMgr.findTasksByStatus(COMPLETED);
        if (completed.size() != 1) throw "Wrong number of COMPLETED tasks";
        
        cout << "    ✓ Found tasks by status: 1 PENDING, 1 ACTIVE, 1 COMPLETED\n";
    }

    cout << "  [Test 9] Can we find tasks by contractor?\n";
    {
        TaskManager taskMgr;
        ContractorManager contractorMgr;
        
        Contractor* john = contractorMgr.contractor("John Smith", "Plumbing", 50.0);
        Contractor* mary = contractorMgr.contractor("Mary Johnson", "Electrical", 55.0);
        
        RenovationTask* t1 = taskMgr.createTask("Plumbing task", 5.0);
        RenovationTask* t2 = taskMgr.createTask("Plumbing task 2", 3.0);
        RenovationTask* t3 = taskMgr.createTask("Electrical task", 8.0);
        
        taskMgr.assignContractor(t1->id, john);
        taskMgr.assignContractor(t2->id, john);
        taskMgr.assignContractor(t3->id, mary);
        
        auto johnsTasks = taskMgr.findTasksByContractor(john->id);
        if (johnsTasks.size() != 2) throw "Wrong number of John's tasks";
        
        auto marysTasks = taskMgr.findTasksByContractor(mary->id);
        if (marysTasks.size() != 1) throw "Wrong number of Mary's tasks";
        
        cout << "    ✓ Found 2 tasks for John, 1 task for Mary\n";
    }

    cout << "  [Test 10] Can we calculate task cost (hours × hourly rate)?\n";
    {
        TaskManager taskMgr;
        ContractorManager contractorMgr;
        
        Contractor* john = contractorMgr.contractor("John Smith", "Plumbing", 50.0);
        RenovationTask* task = taskMgr.createTask("Install fixtures", 5.0);  // 5 hours
        
        taskMgr.assignContractor(task->id, john);
        
        double cost = taskMgr.calculateTaskCost(task->id);
        double expected = 5.0 * 50.0;  // 250.0
        
        if (cost != expected) {
            throw "Task cost calculation is wrong";
        }
        
        cout << "    ✓ Cost calculated correctly: 5 hours × $50/hour = $" << cost << "\n";
    }

    cout << "  [Test 11] Does task without contractor return zero cost?\n";
    {
        TaskManager taskMgr;
        RenovationTask* task = taskMgr.createTask("Install fixtures", 5.0);
        
        double cost = taskMgr.calculateTaskCost(task->id);
        if (cost != 0.0) throw "Unassigned task should cost 0";
        
        cout << "    ✓ Unassigned task has zero cost\n";
    }

    cout << "  [Test 12] Can we delete a task?\n";
    {
        TaskManager taskMgr;
        RenovationTask* task = taskMgr.createTask("Install fixtures", 5.0);
        uint32_t id = task->id;
        
        bool deleted = taskMgr.deleteTask(id);
        if (!deleted) throw "Failed to delete task";
        
        RenovationTask* found = taskMgr.findTaskById(id);
        if (found != nullptr) throw "Task still exists after deletion";
        
        cout << "    ✓ Task deleted successfully\n";
    }

    cout << "  All Task Manager tests passed!\n";
}
