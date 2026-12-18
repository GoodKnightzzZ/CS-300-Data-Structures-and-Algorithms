//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Gabriel Gianetta
// Description : ABCU Advising Assistance Program
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// Keep each course and its prerequisites together.
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

// Each node holds a course and references to its children.
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(const Course& newCourse) {
        course = newCourse;
        left = nullptr;
        right = nullptr;
    }
};

class BinarySearchTree {
private:
    Node* root;

    bool insertCourse(Node*& node, const Course& course);
    void deleteTree(Node* node);
    bool validatePrerequisites(Node* node) const;
    void printInOrder(const Node* node) const;

public:
    BinarySearchTree();
    ~BinarySearchTree();

    // Prevent accidental copying of the tree.
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    bool Insert(const Course& course);
    const Course* Search(const string& courseNumber) const;
    bool LoadCourses(const string& fileName);

    void PrintCourseList() const;
    void PrintCourseInformation(const string& courseNumber) const;
};

// Start with an empty tree.
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

// Release the memory used by the tree.
BinarySearchTree::~BinarySearchTree() {
    deleteTree(root);
}

// Delete the children before deleting their parent.
void BinarySearchTree::deleteTree(Node* node) {
    if (node == nullptr) {
        return;
    }

    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

// Place each course according to its course number.
bool BinarySearchTree::insertCourse(Node*& node, const Course& course) {
    if (node == nullptr) {
        node = new Node(course);
        return true;
    }

    // Course numbers must be unique.
    if (course.courseNumber == node->course.courseNumber) {
        return false;
    }

    if (course.courseNumber < node->course.courseNumber) {
        return insertCourse(node->left, course);
    }

    return insertCourse(node->right, course);
}

bool BinarySearchTree::Insert(const Course& course) {
    return insertCourse(root, course);
}

// Follow the tree until the requested course is found.
const Course* BinarySearchTree::Search(const string& courseNumber) const {
    const Node* current = root;

    while (current != nullptr) {
        if (courseNumber == current->course.courseNumber) {
            return &current->course;
        }

        if (courseNumber < current->course.courseNumber) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return nullptr;
}

// Make sure every prerequisite refers to an existing course.
bool BinarySearchTree::validatePrerequisites(Node* node) const {
    if (node == nullptr) {
        return true;
    }

    if (!validatePrerequisites(node->left)) {
        return false;
    }

    for (const string& prerequisite : node->course.prerequisites) {
        if (Search(prerequisite) == nullptr) {
            cout << "Error: Prerequisite " << prerequisite
                 << " for " << node->course.courseNumber
                 << " was not found." << endl;

            return false;
        }
    }

    return validatePrerequisites(node->right);
}
// Remove unnecessary whitespace from a field.
string trim(const string& value) {
    size_t first = value.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        return "";
    }

    size_t last = value.find_last_not_of(" \t\r\n");

    return value.substr(first, last - first + 1);
}

// Keep course numbers consistent regardless of capitalization.
string toUpperCase(string value) {
    for (char& character : value) {
        character = static_cast<char>(
            toupper(static_cast<unsigned char>(character)));
    }

    return value;
}

// Separate the fields while preserving any empty values.
vector<string> splitCSV(const string& line) {
    vector<string> fields;
    size_t start = 0;
    size_t position;

    while ((position = line.find(',', start)) != string::npos) {
        fields.push_back(trim(line.substr(start, position - start)));
        start = position + 1;
    }

    fields.push_back(trim(line.substr(start)));

    return fields;
}

// Read and validate the course information before keeping it.
bool BinarySearchTree::LoadCourses(const string& fileName) {
    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error: Unable to open " << fileName << endl;
        return false;
    }

    // Keep the existing tree intact until the new file passes validation.
    BinarySearchTree tempTree;

    string line;
    int lineNumber = 0;
    int courseCount = 0;

    while (getline(file, line)) {
        lineNumber++;

        vector<string> fields = splitCSV(line);

        // Every course needs at least a number and a title.
        if (fields.size() < 2) {
            cout << "Error: Invalid record on line "
                 << lineNumber << "." << endl;
            return false;
        }

        // Only the course number and title are required.
        if (fields[0].empty() || fields[1].empty()) {
            cout << "Error: Missing information on line "
                 << lineNumber << "." << endl;
            return false;
        }

        Course course;

        course.courseNumber = toUpperCase(fields[0]);
        course.courseName = fields[1];

        // Store prerequisite numbers and skip unused fields.
        for (size_t i = 2; i < fields.size(); i++) {
            if (!fields[i].empty()) {
                course.prerequisites.push_back(toUpperCase(fields[i]));
            }
        }

        if (!tempTree.Insert(course)) {
            cout << "Error: Duplicate course number "
                 << course.courseNumber << " on line "
                 << lineNumber << "." << endl;
            return false;
        }

        courseCount++;
    }

    if (file.bad() || !file.eof()) {
        cout << "Error: Unable to finish reading the file." << endl;
        return false;
    }

    file.close();

    if (courseCount == 0) {
        cout << "Error: The file contains no courses." << endl;
        return false;
    }

    // Check prerequisites after all courses have been loaded.
    if (!tempTree.validatePrerequisites(tempTree.root)) {
        return false;
    }

    // Replace the previous tree only after successful validation.
    swap(root, tempTree.root);

    cout << courseCount << " courses loaded successfully." << endl;

    return true;
}
// Visit the left subtree, current course, and right subtree in order.
void BinarySearchTree::printInOrder(const Node* node) const {
    if (node == nullptr) {
        return;
    }

    printInOrder(node->left);

    cout << node->course.courseNumber << ", "
         << node->course.courseName << endl;

    printInOrder(node->right);
}

// Display the curriculum in alphanumeric order.
void BinarySearchTree::PrintCourseList() const {
    cout << "\nHere is the course list:\n" << endl;

    printInOrder(root);
}

// Display an individual course and its prerequisites.
void BinarySearchTree::PrintCourseInformation(
        const string& courseNumber) const {

    const Course* course = Search(toUpperCase(trim(courseNumber)));

    if (course == nullptr) {
        cout << "Course not found." << endl;
        return;
    }

    cout << "\n" << course->courseNumber << ", "
         << course->courseName << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    cout << "Prerequisites:" << endl;

    // Look up each prerequisite to retrieve its full title.
    for (const string& prerequisiteID : course->prerequisites) {
        const Course* prerequisite = Search(prerequisiteID);

        if (prerequisite != nullptr) {
            cout << "  " << prerequisite->courseNumber << ", "
                 << prerequisite->courseName << endl;
        }
    }
}
int main() {
    BinarySearchTree courses;

    bool loaded = false;
    string choice;
    string fileName;
    string courseNumber;

    cout << "Welcome to the course planner." << endl;

    while (true) {
        cout << "\n1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl;

        cout << "\nWhat would you like to do? ";

        if (!getline(cin, choice)) {
            break;
        }

        choice = trim(choice);

        if (choice == "1") {
            cout << "Enter the course data file name: ";

            if (!getline(cin, fileName)) {
                break;
            }

            // Keep previously loaded courses if a new file fails.
            if (courses.LoadCourses(trim(fileName))) {
                loaded = true;
            }
        }

        else if (choice == "2") {
            // Course information must be loaded before displaying it.
            if (!loaded) {
                cout << "Please load the course data first." << endl;
            } else {
                courses.PrintCourseList();
            }
        }

        else if (choice == "3") {
            if (!loaded) {
                cout << "Please load the course data first." << endl;
            } else {
                cout << "What course do you want to know about? ";

                if (!getline(cin, courseNumber)) {
                    break;
                }

                courses.PrintCourseInformation(courseNumber);
            }
        }

        else if (choice == "9") {
            break;
        }

        else {
            cout << choice << " is not a valid option." << endl;
        }
    }

    cout << "\nThank you for using the course planner!" << endl;

    return 0;
}
