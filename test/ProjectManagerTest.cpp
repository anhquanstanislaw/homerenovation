// ProjectManagerTest.cpp
// Tests for creating projects, adding tasks, and calculating costs

#include <iostream>
#include <cstring>
#include "project/ProjectManager.h"
#include "task/TaskManager.h"
#include "contractor/ContractorManager.h"

using namespace std;

void testProjectManager() {
    cout << "  [Test 1] Can we create a project?\n";
    {
        ProjectManager projMgr;
        Project* proj = projMgr.project("123 Main Street", "John Doe");
        
        if (proj == nullptr) throw "Failed to create project";
        if (proj->id == 0) throw "Project has invalid ID";
        if (strcmp(proj->data.propertyAddress, "123 Main Street") != 0) {
            throw "Project address is wrong";
        }
        if (strcmp(proj->data.clientName, "John Doe") != 0) {
            throw "Project client name is wrong";
        }
        
        cout << "    ✓ Project created at " << proj->data.propertyAddress 
             << " for " << proj->data.clientName << "\n";
    }

    cout << "  [Test 2] Can we create multiple projects?\n";
    {
        ProjectManager projMgr;
        Project* p1 = projMgr.project("123 Main Street", "John Doe");
        Project* p2 = projMgr.project("456 Oak Avenue", "Jane Smith");
        Project* p3 = projMgr.project("789 Pine Road", "Bob Wilson");
        
        if (p1->id == p2->id || p2->id == p3->id || p1->id == p3->id) {
            throw "Projects have duplicate IDs";
        }
        
        cout << "    ✓ Created 3 projects with unique IDs\n";
    }

    cout << "  [Test 3] Can we find a project by ID?\n";
    {
        ProjectManager projMgr;
        Project* original = projMgr.project("123 Main Street", "John Doe");
        uint32_t id = original->id;
        
        Project* found = projMgr.findProjectById(id);
        if (found == nullptr) throw "Failed to find project by ID";
        if (found->id != id) throw "Found project has wrong ID";
        
        cout << "    ✓ Found project by ID: " << id << "\n";
    }

    cout << "  [Test 4] Can we get all projects?\n";
    {
        ProjectManager projMgr;
        projMgr.project("123 Main Street", "John Doe");
        projMgr.project("456 Oak Avenue", "Jane Smith");
        projMgr.project("789 Pine Road", "Bob Wilson");
        
        vector<Project*> all = projMgr.getAllProjectsCollection();
        if (all.size() != 3) throw "getAllProjectsCollection returned wrong count";
        
        cout << "    ✓ Retrieved all 3 projects\n";
    }

    cout << "  [Test 5] Can we add a task to a project?\n";
    {
        ProjectManager projMgr;
        TaskManager taskMgr;
        
        Project* proj = projMgr.project("123 Main Street", "John Doe");
        RenovationTask* task = taskMgr.createTask("Install plumbing", 5.0);
        
        bool added = projMgr.addTaskToProject(proj->id, task);
        if (!added) throw "Failed to add task to project";
        if (proj->data.tasks.size() != 1) throw "Task not in project's task list";
        if (proj->data.tasks[0] != task) throw "Wrong task in project";
        
        cout << "    ✓ Task added to project\n";
    }

    cout << "  [Test 6] Can we add multiple tasks to a project?\n";
    {
        ProjectManager projMgr;
        TaskManager taskMgr;
        
        Project* proj = projMgr.project("123 Main Street", "John Doe");
        RenovationTask* t1 = taskMgr.createTask("Plumbing", 5.0);
        RenovationTask* t2 = taskMgr.createTask("Electrical", 8.0);
        RenovationTask* t3 = taskMgr.createTask("Carpentry", 12.0);
        
        projMgr.addTaskToProject(proj->id, t1);
        projMgr.addTaskToProject(proj->id, t2);
        projMgr.addTaskToProject(proj->id, t3);
        
        if (proj->data.tasks.size() != 3) throw "Wrong number of tasks in project";
        
        cout << "    ✓ Added 3 tasks to project\n";
    }

    cout << "  [Test 7] Can we prevent adding same task twice?\n";
    {
        ProjectManager projMgr;
        TaskManager taskMgr;
        
        Project* proj = projMgr.project("123 Main Street", "John Doe");
        RenovationTask* task = taskMgr.createTask("Plumbing", 5.0);
        
        bool added1 = projMgr.addTaskToProject(proj->id, task);
        bool added2 = projMgr.addTaskToProject(proj->id, task);
        
        if (!added1) throw "Failed to add task first time";
        if (added2) throw "Should not add same task twice";
        if (proj->data.tasks.size() != 1) throw "Duplicate task was added";
        
        cout << "    ✓ Correctly prevented adding duplicate task\n";
    }

    cout << "  [Test 8] Can we calculate project cost (sum of all task costs)?\n";
    {
        ProjectManager projMgr;
        TaskManager taskMgr;
        ContractorManager contractorMgr;
        
        // Create contractors
        Contractor* john = contractorMgr.contractor("John Smith", "Plumbing", 50.0);
        Contractor* mary = contractorMgr.contractor("Mary Johnson", "Electrical", 55.0);
        
        // Create project
        Project* proj = projMgr.project("123 Main Street", "John Doe");
        
        // Create and assign tasks
        RenovationTask* t1 = taskMgr.createTask("Plumbing", 5.0);    // 5 × 50 = 250
        RenovationTask* t2 = taskMgr.createTask("Electrical", 8.0);  // 8 × 55 = 440
        
        taskMgr.assignContractor(t1->id, john);
        taskMgr.assignContractor(t2->id, mary);
        
        projMgr.addTaskToProject(proj->id, t1);
        projMgr.addTaskToProject(proj->id, t2);
        
        double cost = projMgr.calculateProjectCost(proj->id);
        double expected = 250.0 + 440.0;  // 690.0
        
        if (cost != expected) {
            throw "Project cost calculation is wrong";
        }
        
        cout << "    ✓ Project cost calculated: $" << cost 
             << " (250 + 440)\n";
    }

    cout << "  [Test 9] Can we handle project cost with unassigned tasks?\n";
    {
        ProjectManager projMgr;
        TaskManager taskMgr;
        ContractorManager contractorMgr;
        
        Contractor* john = contractorMgr.contractor("John Smith", "Plumbing", 50.0);
        
        Project* proj = projMgr.project("123 Main Street", "John Doe");
        RenovationTask* t1 = taskMgr.createTask("Plumbing", 5.0);    // Assigned: 250
        RenovationTask* t2 = taskMgr.createTask("Painting", 3.0);    // Unassigned: 0
        
        taskMgr.assignContractor(t1->id, john);
        // t2 not assigned
        
        projMgr.addTaskToProject(proj->id, t1);
        projMgr.addTaskToProject(proj->id, t2);
        
        double cost = projMgr.calculateProjectCost(proj->id);
        double expected = 250.0;  // Only assigned task counts
        
        if (cost != expected) {
            throw "Project cost with unassigned task is wrong";
        }
        
        cout << "    ✓ Project cost correctly includes only assigned tasks: $" 
             << cost << "\n";
    }

    cout << "  [Test 10] Does empty project have zero cost?\n";
    {
        ProjectManager projMgr;
        Project* proj = projMgr.project("123 Main Street", "John Doe");
        
        double cost = projMgr.calculateProjectCost(proj->id);
        if (cost != 0.0) throw "Empty project should cost 0";
        
        cout << "    ✓ Empty project has zero cost\n";
    }

    cout << "  [Test 11] Can we delete a project?\n";
    {
        ProjectManager projMgr;
        Project* proj = projMgr.project("123 Main Street", "John Doe");
        uint32_t id = proj->id;
        
        bool deleted = projMgr.deleteProject(id);
        if (!deleted) throw "Failed to delete project";
        
        Project* found = projMgr.findProjectById(id);
        if (found != nullptr) throw "Project still exists after deletion";
        
        cout << "    ✓ Project deleted successfully\n";
    }

    cout << "  [Test 12] Can we get tasks for a project?\n";
    {
        ProjectManager projMgr;
        TaskManager taskMgr;
        
        Project* proj = projMgr.project("123 Main Street", "John Doe");
        RenovationTask* t1 = taskMgr.createTask("Task 1", 5.0);
        RenovationTask* t2 = taskMgr.createTask("Task 2", 8.0);
        
        projMgr.addTaskToProject(proj->id, t1);
        projMgr.addTaskToProject(proj->id, t2);
        
        if (proj->data.tasks.size() != 2) throw "Wrong number of tasks in project";
        
        cout << "    ✓ Retrieved 2 tasks from project\n";
    }

    cout << "  All Project Manager tests passed!\n";
}
