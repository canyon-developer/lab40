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

bool loadTasks(vector<Task>& tasks) {
    ifstream file("tasks.txt");
    if (!file) {
        cerr << "Could not open tasks.txt. Run the planner from its project folder.\n";
        return false;
    }

    string line;
    while (getline(file, line)) {
        istringstream row(line);
        Task task;
        if (!(row >> task.id >> quoted(task.title) >> quoted(task.course)
                  >> task.dueDate >> task.priority >> task.completed))
            return false;
        tasks.push_back(task);
    }
    return true;
}

int main() {
    vector<Task> tasks;
    if (!loadTasks(tasks))
        return 1;

    cout << "Student Task Planner\nLoaded " << tasks.size() << " tasks.\n";
    return 0;
}
