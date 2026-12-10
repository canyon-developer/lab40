// COMSC 210 - Lab 40, Student Task Planner
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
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

bool validDate(const string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;
    for (size_t i = 0; i < date.size(); ++i) {
        if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9'))
            return false;
    }

    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));
    if (year == 0 || month < 1 || month > 12)
        return false;
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))
        daysInMonth[1] = 29;
    return day >= 1 && day <= daysInMonth[month - 1];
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
                  >> task.dueDate >> task.priority >> task.completed) || (row >> extra) ||
            task.id < 1 || !hasText(task.title) || !hasText(task.course) ||
            !validDate(task.dueDate) || task.priority < 1 || task.priority > 3) {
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

enum class TaskView { All, Unfinished, Completed };

void showTasks(const vector<Task>& tasks, TaskView view) {
    const string priorityNames[] = {"High", "Medium", "Low"};
    cout << "\nID  Course     Due date    Priority  Status  Title\n";
    int shown = 0;
    for (const Task& task : tasks) {
        if ((view == TaskView::Unfinished && task.completed) ||
            (view == TaskView::Completed && !task.completed))
            continue;
        cout << left << setw(2) << task.id << "  " << setw(9) << task.course << "  "
             << task.dueDate << "  " << setw(8) << priorityNames[task.priority - 1] << "  "
             << setw(6) << (task.completed ? "Done" : "Open") << "  " << task.title << '\n';
        ++shown;
    }
    cout << shown << (shown == 1 ? " task shown.\n" : " tasks shown.\n");
}

bool readText(const string& prompt, string& value) {
    cout << prompt;
    while (getline(cin, value)) {
        if (hasText(value))
            return true;
        cout << "Please enter a value.\n" << prompt;
    }
    return false;
}

void addTask(vector<Task>& tasks) {
    int largestId = 0;
    for (const Task& saved : tasks)
        largestId = max(largestId, saved.id);
    if (largestId == numeric_limits<int>::max()) {
        cout << "Cannot assign a higher task ID.\n";
        return;
    }

    Task task;
    task.id = largestId + 1;
    task.completed = false;
    if (!readText("Title: ", task.title) || !readText("Course: ", task.course))
        return;
    while (true) {
        if (!readText("Due date (YYYY-MM-DD): ", task.dueDate))
            return;
        if (validDate(task.dueDate))
            break;
        cout << "Please enter a valid calendar date.\n";
    }
    string priority;
    while (true) {
        if (!readText("Priority (1 = high, 2 = medium, 3 = low): ", priority))
            return;
        if (priority == "1" || priority == "2" || priority == "3")
            break;
        cout << "Please enter 1, 2, or 3.\n";
    }
    task.priority = stoi(priority);
    tasks.push_back(task);
    cout << "Added task " << task.id << " for this session.\n";
}

int main() {
    vector<Task> tasks;
    if (!loadTasks(tasks))
        return 1;

    cout << "Student Task Planner\nLoaded " << tasks.size() << " tasks.\n";
    string choice;
    while (cin) {
        cout << "\n1. View all tasks\n2. View unfinished tasks\n3. View completed tasks\n"
             << "4. Add a task\n5. Search by ID\n6. Edit a task\n7. Mark a task complete\n"
             << "8. Recommend the next task\n9. Undo the last change\n0. Exit\nChoice: ";
        if (!getline(cin, choice) || choice == "0")
            break;
        if (choice == "1")
            showTasks(tasks, TaskView::All);
        else if (choice == "2")
            showTasks(tasks, TaskView::Unfinished);
        else if (choice == "3")
            showTasks(tasks, TaskView::Completed);
        else if (choice == "4")
            addTask(tasks);
        else if (choice.size() == 1 && choice >= "5" && choice <= "9")
            cout << "coming soon\n";
        else
            cout << "Please choose a number from 0 to 9.\n";
    }
    cout << "Goodbye!\n";
    return 0;
}
