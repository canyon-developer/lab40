// COMSC 210 - Lab 40, Student Task Planner
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

class Task {
public:
    int id;
    string title;
    string course;
    string dueDate;
    int priority;       // 1 = high, 2 = medium, 3 = low
    bool completed;
};

bool hasText(const string& value) {
    return value.find_first_not_of(" \t\r") != string::npos;
}

bool loadTasks(vector<Task>& tasks) {
    ifstream file("tasks.txt");
    if (!file) {
        cerr << "Could not open tasks.txt. Run the planner from its project folder.\n";
        return false;
    }

    string line;
    int lineNumber = 0;
    while (getline(file, line)) {
        ++lineNumber;
        istringstream row(line);
        Task task;
        string extra;
        if (!(row >> task.id >> quoted(task.title) >> quoted(task.course)
                  >> task.dueDate >> task.priority >> task.completed) || row >> extra ||
            task.id < 1 || !hasText(task.title) || !hasText(task.course) ||
            task.priority < 1 || task.priority > 3) {
            cerr << "Could not read task on line " << lineNumber << ".\n";
            return false;
        }
        for (const Task& saved : tasks) {
            if (task.id == saved.id) {
                cerr << "Duplicate task ID on line " << lineNumber << ".\n";
                return false;
            }
        }
        tasks.push_back(task);
    }
    if (file.bad()) {
        cerr << "Error reading tasks.txt.\n";
        return false;
    }
    return true;
}

void showTasks(const vector<Task>& tasks) {
    cout << "\nID | Course | Due date | Priority | Status | Title\n";
    for (const Task& task : tasks) {
        cout << task.id << " | " << task.course << " | " << task.dueDate << " | "
             << task.priority << " | " << (task.completed ? "Done" : "Open")
             << " | " << task.title << '\n';
    }
}

int main() {
    vector<Task> tasks;
    if (!loadTasks(tasks))
        return 1;

    cout << "Student Task Planner\nLoaded " << tasks.size() << " tasks.\n";
    string choice;
    while (true) {
        cout << "\n1. View all tasks\n2. View unfinished tasks\n3. View completed tasks\n"
             << "4. Add a task\n5. Search by ID\n6. Edit a task\n7. Mark a task complete\n"
             << "8. Recommend the next task\n9. Undo the last change\n0. Exit\nChoice: ";
        if (!getline(cin, choice) || choice == "0")
            break;
        if (choice == "1")
            showTasks(tasks);
        else if (choice.size() == 1 && choice >= "2" && choice <= "9")
            cout << "coming soon\n";
        else
            cout << "Please choose a number from 0 to 9.\n";
    }
    cout << "Goodbye!\n";
    return 0;
}
