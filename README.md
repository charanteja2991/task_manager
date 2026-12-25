# Task Manager

### A Time-Aware Task Management System Built with C++

> **Don't just tell me what to do. Tell me what I can do with the time I have.**

## Overview

Task Manager is a productivity-focused application designed to help users organize, prioritize, and manage their daily activities efficiently.

Unlike conventional to-do list applications that primarily focus on storing and displaying tasks, this project emphasizes helping users decide what to work on next.

By considering factors such as task priority, estimated completion time, deadlines, and categories, the application allows users to retrieve relevant tasks based on their current availability.

The primary goal is to reduce decision fatigue, minimize procrastination, and make better use of available time.

## Features

- **Task Management:** Create, view, and delete tasks.
- **Priority-Based Organization:** Organize tasks according to their importance.
- **Time-Based Filtering:** Retrieve tasks that fit within a specified time duration.
- **Random Task Selection:** Randomly select tasks to help overcome decision paralysis.
- **Task Categorization:** Organize tasks using tags and keywords.
- **Task Completion Tracking:** Keep track of completed and pending activities.
- **Persistent Storage:** Store task information in a human-readable text file.
- **Command-Based Interface:** Interact with the application through terminal commands.

## How It Works

Each task contains the following information:

| Attribute | Description |
|---|---|
| Name | Unique task identifier |
| Description | Details about the task |
| Time | Estimated completion time |
| Priority | Importance of the task |
| Completed | Completion status |
| Tags | Associated categories and keywords |

Tasks can be retrieved and organized using different criteria, allowing users to find activities that match their available time and priorities.

## Available Commands

| Command                           | Alias                                                      | Description                           |
| --------------------------------- | ---------------------------------------------------------- | ------------------------------------- |
| `new`                             | —                                                          | Create a new task                     |
| `listall`                         | `showall`                                                  | Display all tasks                     |
| `pshow <priority> <priority/-/+>` | `showp`                                                    | Filter tasks by priority range        |
| `tshow <time> <time/-/+>`         | `showt`                                                    | Filter tasks by time range            |
| `listdone`                        | `listcompleted`                                            | Shows the tasks that are completed    |
| `showkw <task_names>`             | `kwshow`,`listkw`,`kwlist`,`lskw`,`kwls`,`findkw`,`kwfind` | Shows the tasks' keywords             |
| `find <task_names>`               | `search`                                                   | Find a task by name                   |
| `edit <task_names>`               | —                                                          | Edit an existing task                 |
| `delete <task_names>`             | `remove`                                                   | Delete a task                         |
| `done <task_names>`               | `completed`                                                | Mark a task as completed              |
| `undone <task_names>`             | —                                                          | Mark a completed task as inccompleted |
| `random`                          | —                                                          | Select a random task                  |
| `help`                            | —                                                          | Display available commands            |
| `exit`                            | —                                                          | Exit the application                  |

### Filtering Examples

- `pshow 5 2` – Show tasks from priority 5 to 2.
- `pshow 5 +` – Show tasks from priority 5 onwards.
- `pshow 5 -` – Show tasks from priority 5 backwards.
- `tshow 30m 2h` – Show tasks within the specified time range.
- `tshow 30m +` – Show tasks from 30 minutes onwards.
- `tshow 2h -` – Show tasks up to 2 hours.

**Note:** Task names containing spaces can be enclosed in double quotes.

## Technical Details

**Language:** C++

**Standard:** C++20

**Build System:** CMake

**Interface:** Command-Line Interface (CLI)

**Data Persistence:** Plain-text file storage

### C++ Concepts and Technologies

- STL Containers
- Vectors and Smart Pointers
- Associative Containers
- Lambda Expressions
- Iterators and Algorithms
- Sorting and Searching
- File I/O and Data Serialization
- Modular Programming
- Header and Source File Organization

## Data Storage

Task information is stored in `tasks.txt` using a pipe-separated format.

Example:

```text
Nightly_Test_Billing|Rebuild search indexes|1778461803|7|1|linux,network,storage
Nightly_Verify_Network|Tune memory allocation|1755804273|1|0|alert,auth,sysadmin
```

This approach keeps the data human-readable and allows users to inspect or modify task information using an ordinary text editor.

## Project Objectives

1. Develop an efficient and practical task management system.
2. Implement effective task prioritization and retrieval mechanisms.
3. Explore and apply appropriate C++ Standard Library data structures.
4. Improve task discovery through time-based filtering.
5. Provide persistent storage without depending on external databases or cloud services.
6. Encourage better time management and reduce decision fatigue.

## Building the Project

### Prerequisites

- A C++20-compatible compiler (GCC, Clang, or MSVC).
- CMake.
- A supported terminal environment.

### Compilation

Clone the repository:

```bash
git clone https://github.com/charanteja2991/task_manager
cd task_manager
```

Create a build directory:

```bash
cmake -S . -B build
```

Build the project:

```bash
cmake --build build
```

Run the executable:

```bash
./build/task_manager
```

*The executable path may vary depending on your CMake configuration.*

## Future Improvements

- More advanced task recommendation mechanisms.
- Deadline-aware task prioritization.
- Improved search and filtering capabilities.
- Recurring tasks and scheduling.
- GUI integration.
- Statistics and productivity insights.

## Motivation

The idea behind this project is simple: people often have tasks they want to complete but struggle to decide which one to work on at a particular moment.

Sometimes, there are only 15 minutes available. Sometimes, there are two hours. Instead of spending that time deciding what to do, Task Manager aims to make finding the next actionable task easier.

**The objective isn't simply to manage tasks. It's to make time more productive.**

---

*Built with C++20.*
