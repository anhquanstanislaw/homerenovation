# Home Renovation Management System

A C++ system for managing home renovation projects, contractors, and tasks.

## Main Classes

### **Contractor** 
A skilled worker with a name, specialization (Plumbing, Electrical, etc.), and hourly rate.
- `id` — unique identifier
- `name` — contractor name
- `specialization` — type of work
- `hourlyRate` — cost per hour

### **RenovationTask**
A unit of work on a project (e.g., "Install fixtures").
- `id` — unique identifier
- `description` — what needs to be done
- `estimatedDuration` — hours needed
- `status` — PENDING, ACTIVE, or COMPLETED
- `assignedContractor` — who is doing it
- `cost` — calculated as duration × hourly rate

### **Project**
A renovation job at a property with a client.
- `id` — unique identifier
- `propertyAddress` — where the work happens
- `clientName` — who owns the property
- `tasks` — list of tasks in the project
- `totalCost` — sum of all task costs

### **ContractorManager, TaskManager, ProjectManager**
Each manager handles CRUD operations (Create, Read, Update, Delete) for its entity type.

---

## How to Build & Run

### Build the demo:
```bash
cd build
cmake ..
make renovation_demo
./renovation_demo
```

### Build and run tests:
```bash
cd build
cmake ..
make renovation_tests
./renovation_tests
```

---

## Tests

The project includes **34 simple tests** covering all main functionality:

### **Contractor Manager Tests** (10 tests)
- Hiring, finding, updating, and firing contractors
- Filtering by specialization and hourly rate

### **Task Manager Tests** (12 tests)
- Creating tasks and assigning contractors
- Updating task status (PENDING → ACTIVE → COMPLETED)
- Calculating task costs (duration × hourly rate)
- Finding tasks by status or contractor

### **Project Manager Tests** (12 tests)
- Creating projects and adding tasks
- Calculating project costs (sum of all task costs)
- Preventing duplicate tasks in a project

All tests output `✓` for passed and show exactly what is being tested.

---

## Quick Example

```cpp
// Create company
RenovationCompany company;

// Hire a contractor
Contractor* john = company.hireContractor("John Smith", "Plumbing", 50.0);

// Create a task (5 hours)
RenovationTask* task = company.createTask("Install fixtures", 5.0);

// Assign contractor to task (cost = 5 × $50 = $250)
company.assignTaskToContractor(task->id, john->id);

// Create a project
Project* proj = company.startProject("123 Main St", "Sarah Mitchell");

// Add task to project
company.addTaskToProject(proj->id, task->id);

// Get project cost ($250)
double cost = company.getProjectCost(proj->id);
```
