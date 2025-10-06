#include <bits/stdc++.h>
using namespace std;
enum Status {
    Planning,
    InProgress,
    Done
};

struct Task {
    string title;
    string description;
    string date;
    string category;
    Status status;
    bool is_done = false;
};

void show_menu();
Task create_task();
void print_tasks(const vector<Task>& tasks);
void delete_task(vector<Task>& tasks);
void edit_task(vector<Task>& tasks);

void show_menu() {
    cout << "\n----- WELCOME -----\n";
    cout << "Tell me what do you want:\n";
    cout << "1 - Create Task\n";
    cout << "2 - Print Tasks\n";
    cout << "3 - Delete Task\n";
    cout << "4 - Edit Task\n";
    cout << "5 - Exit\n";
    cout << "--------------------\n";
}

Task create_task() {
    Task task;
    cin.ignore(); // clear buffer
    cout << "Enter Task Title: ";
    getline(cin, task.title);

    cout << "Enter Description: ";
    getline(cin, task.description);

    cout << "Enter Date: ";
    getline(cin, task.date);

    cout << "Enter Category: ";
    getline(cin, task.category);

    task.status = Planning;
    task.is_done = false;

    cout << "\n✅ Task Created Successfully!\n";
    return task;
}

void print_tasks(const vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "\nNo tasks available.\n";
        return;
    }

    cout << "\n----- TASK LIST -----\n";
    for (int i = 0; i < (int)tasks.size(); i++) {
        cout << i + 1 << ". " << tasks[i].title << "\n"
             << "   Description: " << tasks[i].description << "\n"
             << "   Date: " << tasks[i].date << "\n"
             << "   Category: " << tasks[i].category << "\n"
             << "   Status: ";
        switch (tasks[i].status) {
            case Planning: cout << "Planning"; break;
            case InProgress: cout << "In Progress"; break;
            case Done: cout << "Done"; break;
        }
        cout << "\n----------------------\n";
    }
}

void delete_task(vector<Task>& tasks) {
    print_tasks(tasks);
    if (tasks.empty()) return;

    cout << "Enter the task number to delete: ";
    int index;
    cin >> index;

    if (index < 1 || index > (int)tasks.size()) {
        cout << "Invalid task number!\n";
        return;
    }

    tasks.erase(tasks.begin() + index - 1);
    cout << "🗑️  Task deleted successfully!\n";
}

void edit_task(vector<Task>& tasks) {
    print_tasks(tasks);
    if (tasks.empty()) return;

    cout << "Enter the task number to edit: ";
    int index;
    cin >> index;
    cin.ignore();

    if (index < 1 || index > (int)tasks.size()) {
        cout << "Invalid task number!\n";
        return;
    }

    Task &task = tasks[index - 1];
    cout << "Editing Task: " << task.title << "\n";

    cout << "Enter new title (or press enter to keep \"" << task.title << "\"): ";
    string new_title;
    getline(cin, new_title);
    if (!new_title.empty()) task.title = new_title;

    cout << "Enter new description (or press enter to keep current): ";
    string new_desc;
    getline(cin, new_desc);
    if (!new_desc.empty()) task.description = new_desc;

    cout << "Enter new date (or press enter to keep current): ";
    string new_date;
    getline(cin, new_date);
    if (!new_date.empty()) task.date = new_date;

    cout << "Enter new category (or press enter to keep current): ";
    string new_cat;
    getline(cin, new_cat);
    if (!new_cat.empty()) task.category = new_cat;

    cout << "Change status? (1=Planning, 2=In Progress, 3=Done, 0=Skip): ";
    int st;
    cin >> st;
    if (st == 1) task.status = Planning;
    else if (st == 2) task.status = InProgress;
    else if (st == 3) task.status = Done;

    cout << "✅ Task updated successfully!\n";
}

int main() {
    vector<Task> task_list;
    int choice;

    while (true) {
        show_menu();
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                task_list.push_back(create_task());
                break;
            case 2:
                print_tasks(task_list);
                break;
            case 3:
                delete_task(task_list);
                break;
            case 4:
                edit_task(task_list);
                break;
            case 5:
                cout << "👋 Exiting program. Goodbye!\n";
                return 0;
            default:
                cout << "❌ Invalid choice. Try again.\n";
        }
    }
}
