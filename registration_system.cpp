#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

struct Course {
    int id;
    string name;
    int credits;

    Course() {}

    Course(int i, string n, int c) {
        id = i;
        name = n;
        credits = c;
    }
};

class RegistrationSystem {

private:

    static const int MAX_CREDITS = 20;
    static const int MAX_COURSES = 8;

    Course availableCourses[MAX_COURSES];
    Course enrolledCourses[MAX_COURSES];

    int enrolledCount;
    int totalCredits;

    void printDivider(char ch = '-', int width = 50) const {
        for(int i=0;i<width;i++)
            cout<<ch;
        cout<<endl;
    }

    bool isCourseEnrolled(int courseId) const {

        for(int i=0;i<enrolledCount;i++)
            if(enrolledCourses[i].id == courseId)
                return true;

        return false;
    }

    int findAvailableIndex(int courseId) const {

        for(int i=0;i<MAX_COURSES;i++)
            if(availableCourses[i].id == courseId)
                return i;

        return -1;
    }

    int findEnrolledIndex(int courseId) const {

        for(int i=0;i<enrolledCount;i++)
            if(enrolledCourses[i].id == courseId)
                return i;

        return -1;
    }

public:

    RegistrationSystem() {

        totalCredits = 0;
        enrolledCount = 0;

        availableCourses[0] = Course(101,"Data Structures",4);
        availableCourses[1] = Course(102,"Object Oriented Programming",3);
        availableCourses[2] = Course(103,"Database Management Systems",3);
        availableCourses[3] = Course(104,"Computer Networks",3);
        availableCourses[4] = Course(105,"Operating Systems",4);
        availableCourses[5] = Course(106,"Software Engineering",3);
        availableCourses[6] = Course(107,"Discrete Mathematics",3);
        availableCourses[7] = Course(108,"Digital Logic Design",2);
    }

    void displayAvailableCourses() const {

        cout<<endl;
        printDivider('=');
        cout<<"AVAILABLE COURSES\n";
        printDivider('=');

        cout<<left
            <<setw(6)<<"ID"
            <<setw(35)<<"Course Name"
            <<setw(10)<<"Credits"
            <<"Status"<<endl;

        printDivider();

        for(int i=0;i<MAX_COURSES;i++) {

            cout<<left
                <<setw(6)<<availableCourses[i].id
                <<setw(35)<<availableCourses[i].name
                <<setw(10)<<availableCourses[i].credits;

            if(isCourseEnrolled(availableCourses[i].id))
                cout<<"Enrolled";
            else
                cout<<"Available";

            cout<<endl;
        }

        printDivider();

        cout<<"Total Credits: "<<totalCredits<<" / "<<MAX_CREDITS<<endl;
    }

    void registerCourse() {

        displayAvailableCourses();

        int id;
        cout<<"\nEnter Course ID: ";
        cin>>id;

        int idx = findAvailableIndex(id);

        if(idx == -1) {
            cout<<"Course not found.\n";
            return;
        }

        if(isCourseEnrolled(id)) {
            cout<<"Already enrolled.\n";
            return;
        }

        Course course = availableCourses[idx];

        if(totalCredits + course.credits > MAX_CREDITS) {
            cout<<"Credit limit exceeded.\n";
            return;
        }

        enrolledCourses[enrolledCount] = course;
        enrolledCount++;

        totalCredits += course.credits;

        cout<<"Course Registered Successfully.\n";
    }

    void dropCourse() {

        if(enrolledCount == 0) {
            cout<<"No courses enrolled.\n";
            return;
        }

        int id;
        cout<<"Enter Course ID to drop: ";
        cin>>id;

        int idx = findEnrolledIndex(id);

        if(idx == -1) {
            cout<<"You are not enrolled in this course.\n";
            return;
        }

        totalCredits -= enrolledCourses[idx].credits;

        for(int i=idx;i<enrolledCount-1;i++)
            enrolledCourses[i] = enrolledCourses[i+1];

        enrolledCount--;

        cout<<"Course dropped successfully.\n";
    }

    void viewEnrolledCourses() const {

        cout<<endl;
        printDivider('=');
        cout<<"YOUR COURSES\n";
        printDivider('=');

        if(enrolledCount == 0) {
            cout<<"No courses enrolled.\n";
            return;
        }

        for(int i=0;i<enrolledCount;i++) {

            cout<<left
                <<setw(6)<<enrolledCourses[i].id
                <<setw(35)<<enrolledCourses[i].name
                <<enrolledCourses[i].credits<<endl;
        }

        printDivider();

        cout<<"Total Credits: "<<totalCredits<<endl;
    }
};

void displayMenu() {

    cout<<"\nCOURSE REGISTRATION SYSTEM\n";
    cout<<"1 Register Course\n";
    cout<<"2 Drop Course\n";
    cout<<"3 View Enrolled Courses\n";
    cout<<"4 Exit\n";
    cout<<"Enter choice: ";
}

int main() {

    RegistrationSystem system;

    int choice;

    do {

        displayMenu();
        cin>>choice;

        switch(choice) {

            case 1:
                system.registerCourse();
                break;

            case 2:
                system.dropCourse();
                break;

            case 3:
                system.viewEnrolledCourses();
                break;

            case 4:
                cout<<"Exiting program.\n";
                break;

            default:
                cout<<"Invalid choice.\n";
        }

    } while(choice != 4);

    return 0;
}