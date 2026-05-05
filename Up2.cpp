#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// Structure to store student information
struct Student {
    string name;
    string department;
    int year;
    int age;
    string gender;
    double currentGPA; // New field for Current GPA
};

// Global map to store student data (ID -> Student Info)
map<int, Student> studentDB = {
    {1602719, {"YASCHILAL ENYEW", "Software Engineering", 2, 20, "Male", 3.98}},
    {1601698, {"HANAN SEID", "Software Engineering ", 2, 20, "Female", 3.98}},
    {1602091, {"MERDOKYOS SEMENEH", "Software Engineering", 2, 20, "Male", 3.98}},
    {1601314, {"DUNIYA ESSA", "Software Engineering", 2, 20, "Female", 3.98}},
    {1601866, {"KIDEST KIBERTIE", "Software Engineering", 2, 20, "Female", 3.98}},
    {1601197, {"CHALACHEW AKILEW", "Information Technology", 2, 20, "Male", 3.98}},
    {1602334, {"ROBEL AGMAS", "Software Engineering", 2, 20, "Male", 3.98}},
    {1601988, {"MEAZASELASIE TADELE", "Software Engineering", 2, 20, "Female", 3.98}},
    {1601791, {"HOSAENA BELAY", "Software Engineering", 2, 20, "Female", 3.98}}

};
// Global vector to store available books
vector<string> books = {
    "Fundamentals of Software Engineering",
    "Statistics and Probability ",
    "Discrete Mathematics and Combinatory",
    "Economics",
    "Entrepreneurship",
    "Inclusiveness and Diversity",
    "Fundamentals of C++ Programming "
};

// Admin password
const string adminPassword = "worke2025";

// Function declarations
void usage();
void about();
void mainMenu();
void login();
void adminLogin();
void manageStudentAccounts();
void acl(int studentID);
void displayInfo(int studentID);
void listStudents();
void searchStudentByName();
void editStudentInfo(int studentID);
void addNewStudent();
void deleteStudent(int studentID);
void resource();
void GPA();
void searchBook();
void listBooks();

int main() {
    mainMenu();
    return 0;
}

// Main menu with three options
void mainMenu() {
    int choice;
while(choice!=5 && choice!=4 && choice!=3){
        cout<<"\nWelcome to the Section B Group2 C++ project!!!\n\n";
        cout << "\n Main Menu:\n";
        cout << "1. Login to Account (for student)\n";
        cout << "2. Login to Manage Student Accounts (for Admin)\n";
        cout << "3. Usage and Guidance(for users) " << endl;
        cout << "4. About Us(Group) \n";
        cout << "5.Exit  ";
        cout << "\nEnter your choice:" << endl;
        cin >> choice;

        switch (choice) {
            case 1:
                login();
                break;
            case 2:
                adminLogin();
                break;
                case 3:
                usage();
                break;
                case 4:
                about();
                break;
                case 5:
                cout << "Exiting the program. Thank you Teacher!!!\nGoodbye!" << endl;
                break;
            default:
                cout << "Invalid option. Please try again.\n";
        }
    }
}

// Login for students
void login() {
    int studentID;
    cout << "Please enter your Student ID: ";
    cin >> studentID;

    if (studentDB.find(studentID) != studentDB.end()) {
        cout << "\nWelcome to your account, " << studentDB[studentID].name << "!" << endl;
        acl(studentID);
    } else {
        cout << "Invalid Student ID. Please try again!" << endl;
    }
}

// Admin login with password
void adminLogin() {
    string enteredPassword;
    cout << "Please enter the admin password: ";
    cin >> enteredPassword;

    if (enteredPassword == adminPassword) {
        cout << "Admin login successful!" << endl;
        manageStudentAccounts();
    } else {
        cout << "Invalid admin password. Access denied!" << endl;
    }
}

// Admin interface to manage student accounts
void manageStudentAccounts() {
    int choice;
    while (true) {
        cout << "\nManage Student Accounts:\n";
        cout << "1. List of Student Names and IDs (Alphabetical Order)\n";
        cout << "2. Search Student by Name\n";
        cout << "3. Edit Student Info\n";
        cout << "4. Add New Student\n";
        cout << "5. Delete Student Info\n";
        cout << "6. Exit to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                listStudents();
                break;
            case 2:
                searchStudentByName();
                break;
            case 3: {
                int studentID;
                cout << "Enter the Student ID to edit: ";
                cin >> studentID;
                if (studentDB.find(studentID) != studentDB.end()) {
                    editStudentInfo(studentID);
                } else {
                    cout << "Student ID not found!\n";
                }
                break;
            }
            case 4:
                addNewStudent();
                break;
            case 5: {
                int studentID;
                cout << "Enter the Student ID to delete: ";
                cin >> studentID;
                deleteStudent(studentID);
                break;
            }
            case 6:
                return;
            default:
                cout << "Invalid option. Please try again.\n";
        }
    }
}

// List students in alphabetical order
void listStudents() {
    vector<pair<int, string>> studentList;

    // Collect student names and IDs
    for (const auto& [id, student] : studentDB) {
        studentList.push_back({id, student.name});
    }

    // Sort the list alphabetically by name
    sort(studentList.begin(), studentList.end(),
         [](const pair<int, string>& a, const pair<int, string>& b) {
             return a.second < b.second;
         });

    // Display the sorted list
    cout << "\n--- List of Students (Alphabetical Order) ---\n";
    for (const auto& [id, name] : studentList) {
        cout << "ID: " << id << ", Name: " << name << endl;
    }
    cout << "---------------------------------------------\n";
}

// Search for a student by name
void searchStudentByName() {
    string query;
    bool found = false;

    cout << "Enter the name of the student to search: ";
    cin.ignore(); // Ignore leftover newline
    getline(cin, query);

    cout << "\nSearch Results:\n";
    for (const auto& [id, student] : studentDB) {
        if (student.name.find(query) != string::npos) {
            cout << "ID: " << id << ", Name: " << student.name << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No student found with the name containing \"" << query << "\".\n";
    }
}

// Edit student information
void editStudentInfo(int studentID) {
    Student& student = studentDB[studentID];
    cout << "Editing information for " << student.name << ":\n";
    cout << "Enter new name (or press Enter to skip): ";
    cin.ignore();
    string name;
    getline(cin, name);
    if (!name.empty()) student.name = name;

    cout << "Enter new department (or press Enter to skip): ";
    string department;
    getline(cin, department);
    if (!department.empty()) student.department = department;

    cout << "Enter new year (or 0 to skip): ";
    int year;
    cin >> year;
    if (year > 0) student.year = year;

    cout << "Enter new age (or 0 to skip): ";
    int age;
    cin >> age;
    if (age > 0) student.age = age;

    cout << "Enter new gender (or press Enter to skip): ";
    cin.ignore();
    string gender;
    getline(cin, gender);
    if (!gender.empty()) student.gender = gender;

    cout << "Enter new GPA (or -1 to skip): ";
    double gpa;
    cin >> gpa;
    if (gpa >= 0) student.currentGPA = gpa;

    cout << "Student information updated successfully!\n";
}

// Add a new student
void addNewStudent() {
    int studentID;
    cout << "Enter a unique Student ID: ";
    cin >> studentID;

    if (studentDB.find(studentID) != studentDB.end()) {
        cout << "Student ID already exists. Please try again.\n";
        return;
    }

    Student newStudent;
    cin.ignore(); // Clear input buffer
    cout << "Enter student name: ";
    getline(cin, newStudent.name);

    cout << "Enter department: ";
    getline(cin, newStudent.department);

    cout << "Enter year: ";
    cin >> newStudent.year;

    cout << "Enter age: ";
    cin >> newStudent.age;

    cout << "Enter GPA: ";
    cin >> newStudent.currentGPA;

    cin.ignore(); // Clear input buffer
    cout << "Enter gender: ";
    getline(cin, newStudent.gender);

    studentDB[studentID] = newStudent;
    cout << "New student added successfully!\n";
}

// Delete a student
void deleteStudent(int studentID) {
    if (studentDB.find(studentID) != studentDB.end()) {
        studentDB.erase(studentID);
        cout << "Student deleted successfully!\n";
    } else {
        cout << "Student ID not found!\n";
    }
}

// Account list options for students
void acl(int studentID) {
    int option;
    cout << "\nChoose from the list:\n1.My Information \n2.GPA Calculator\n3.Resource materials\n4.Exit\n";
    cin >> option;

    switch (option) {
        case 1:
            displayInfo(studentID);
            break;
        case 2:
        GPA();

            break;
            case 3:
            resource();
            break;
            case 4:
            cout << "Exiting your account. Goodbye!" << endl;
            break;
        default:
            cout << "Invalid option. Please try again!\n";
            acl(studentID);
            break;
    }
}



    // Function to display student information
void displayInfo(int studentID) {
    Student& student = studentDB[studentID]; // Get the student's information
    cout << "\n--- Student Information ---\n";
    cout << "Name: " << student.name << endl;
    cout << "Department: " << student.department << endl;
    cout << "Year: " << student.year << endl;
    cout << "Age: " << student.age << endl;
    cout << "Gender: " << student.gender << endl;
    cout << "currentGPA :"<< student.currentGPA<<endl;
}



    // Function to compute GPA
void GPA(){
int x;
double s1=0,s2=0,GPA;
cout << "Enter amount of courses :";
cin>>x;
cout<<endl;
if(x>0){
	int s[x];
    int c[x];
    int w[x];
    for(int i =0;i<x;i++){
    cout<<"Enter Course "<<i+1<<" Mark :";
    cin>>s[i];
    cout<<"Enter Course "<<i+1<<" Credit hour:";
    cin>>c[i];
    cout << endl;
    if(s[i]>=85 && s[i]<=100){w[i]=4*c[i];}
    else if (s[i]>=80 && s[i]<=84.9){w[i]=3.75*c[i];}
    else if (s[i]>=75 && s[i]<=79.9){w[i]=3.5*c[i];}
    else if (s[i]>=70 && s[i]<=74.9){w[i]=3*c[i];}
    else if (s[i]>=65 && s[i]<=69.9){w[i]=2.75*c[i];}
    else if (s[i]>=60 && s[i]<=64.9){w[i]=2.5*c[i];}
    else if (s[i]>=50 && s[i]<=59.9){w[i]=2*c[i];}
    else if (s[i]>=40 && s[i]<=49.9){w[i]=1*c[i];}
    else  if (s[i]>=0 && s[i]<=39.9){w[i]=0*c[i];}
    else {cout << "You entered invalid mark!\nPlease try again!" << endl;}
     }
     for(int k=0;k<x;k++){
    s1+=w[k];
    s2+=c[k];}
     GPA=(s1/s2);
cout << "Your GPA is....  GPA:"<<GPA << endl;}
else {cout << "You entered invalid number of courses!\nPlease try again!" << endl;}
}

// Function to manage resource materials
void resource() {
    int choice;
    cout << "\nResource Materials:\n1. List of all books\n2. Search for a book\n3. Exit\n";
    cin >> choice;

    switch (choice) {
        case 1:
            listBooks();
            break;
        case 2:
            searchBook();
            break;
        case 3:
            cout << "Returning to main menu...\n";
            break;
        default:
            cout << "Invalid option. Please try again.\n";
            resource();
            break;
    }
}

// Function to list all available books
void listBooks() {
    cout << "\n--- List of Available Books ---\n";
    for (const auto& book : books) {
        cout << "- " << book << endl;
    }
    cout << "--------------------------------\n";
}

// Function to search for a specific book
void searchBook() {
    string query;
    bool found = false;

    cout << "Enter the name of the book to search: ";
    cin.ignore(); // Ignore leftover newline character
    getline(cin, query);

    for (const auto& book : books) {
        if (book.find(query) != string::npos) {
            cout << "Book found: " << book << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Book not found.\n";
    }
}
void about(){
string name[]={"   Name                    ID","1.Yaschilal Enyew      ...   1602719" ,"2.Merdokyos Semeneh   ...   1602091","3.Hanan Seid           ...   1601698","4.Robel Agmas           ... 1602334","5.Meazaselasie Tadele  ...   1601988",
                "6.Duniya Essa          ...   1601314","7.Kidest Kibertie      ...   1601866","8.Chalachew Akilew     ...   1601197","9.Tigist Dejen          ...   1602589",
                "10.Hosaena Belay        ...   1601791"};
cout << "\n  \tWe are section B Group2  Software Engineering Students the following name is members who participate in the project " << endl;
for(int i=0;i<11;i++){cout <<"\n\t"<<name[i]<< endl;}
}

void usage(){
string usg1[]={"\n Welcome to the Section B Group2 C++ project!!!\n\n How this project work?\n #1 is for  students they can login to thier account using thier ID eg ID:1602719,16002334 etc..."
," then after login.\n\n. Students can access thier information such as department,age,gender,gpa and so on",
"\n\n. Students able to calculate GPA by giving amount of course,credit hour, and class mark then based on the input the GPA will be calculated",
"\n\n. Students can get list of resource materials(books) and find book by name\n\n Note: if you search book by name,the first Letter must be Uppercase. eg.C++ or Economics\n"};


for(int i=0;i<4;i++){cout<<usg1[i];}

string usg2[]={"\n #2 is for only adminstrator who manage students account\nAdminstrator can login using password in this project the default password is worke2025 "
," then after login.\n\n. Admin can access list of student in alphabetical order\n. Admin can search student by name \nNB:Student name is written by Capital letter so you must search name by Uppercase\n",
"\n. admin can add new students to the system",
"\n. admin can delete students from the system\n. admin can edit student infornation"};


for(int i=0;i<4;i++){cout<<usg2[i];}




}


