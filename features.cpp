#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstdio>

using namespace std;


vector<string> split(string line)
{
    vector<string> data;
    string word;
    stringstream ss(line);

    while(getline(ss,word,'|'))
        data.push_back(word);

    return data;
}


class Person
{
protected:
    int id;
    string name;

public:

    void inputPerson()
    {
        cout<<"Enter ID: ";
        cin>>id;
        cin.ignore();

        cout<<"Enter Name: ";
        getline(cin,name);
    }
};


class Student : public Person
{
public:

    void addStudent()
    {
        int course;
        float fees;

        inputPerson();

        cout<<"Course ID: ";
        cin>>course;

        cout<<"Fees Paid: ";
        cin>>fees;

        ofstream file("students.txt",ios::app);

        file<<id<<"|"<<name<<"|"<<course<<"|0|0|"<<fees<<endl;

        file.close();

        cout<<"Student Added Successfully\n";
    }

    void viewStudents()
    {
        ifstream file("students.txt");
        if(!file)

        {
        cout<<"No student records found.\n";
        return;
        }

        string line;


        cout<<"\n--- STUDENT RECORDS ---\n";

        while(getline(file,line))
            cout<<line<<endl;

        file.close();
    }

    void updateAttendance()
    {
        int sid;

        cout<<"Student ID: ";
        cin>>sid;

        ifstream file("students.txt");
        ofstream temp("temp.txt");

        string line;

        while(getline(file,line))
        {
            vector<string> d=split(line);

            if(d.size()<6)
            continue;
            if(stoi(d[0])==sid)


            {
                cout<<"Attendance (%): ";
                cin>>d[3];
            }

            temp<<d[0]<<"|"<<d[1]<<"|"<<d[2]<<"|"<<d[3]<<"|"<<d[4]<<"|"<<d[5]<<endl;
        }

        file.close();
        temp.close();

        remove("students.txt");
        rename("temp.txt","students.txt");

        cout<<"Attendance Updated\n";
    }

    void addMarks()
    {
        int sid;

        cout<<"Student ID: ";
        cin>>sid;

        ifstream file("students.txt");
        ofstream temp("temp.txt");

        string line;

        while(getline(file,line))
        {

            vector<string> d=split(line);
            if(d.size()<6)
            continue;
            if(stoi(d[0])==sid)


            {
                cout<<"Marks: ";
                cin>>d[4];
            }

            temp<<d[0]<<"|"<<d[1]<<"|"<<d[2]<<"|"<<d[3]<<"|"<<d[4]<<"|"<<d[5]<<endl;
        }

        file.close();
        temp.close();

        remove("students.txt");
        rename("temp.txt","students.txt");

        cout<<"Marks Updated\n";
    }

    void generateResult()
    {
        int sid;

        cout<<"Student ID: ";
        cin>>sid;

        ifstream file("students.txt");

        string line;

        while(getline(file,line))
        {
            vector<string> d=split(line);
            
            if(d.size()<6)
            continue;
            if(stoi(d[0])==sid)


            {
                float marks=stof(d[4]);

                cout<<"\nName: "<<d[1]<<endl;
                cout<<"Marks: "<<marks<<endl;
                cout<<"Attendance: "<<d[3]<<"%\n";

                if(marks>=85)
                    cout<<"Grade: A\n";

                else if(marks>=70)
                    cout<<"Grade: B\n";

                else if(marks>=50)
                    cout<<"Grade: C\n";

                else if(marks>=40)
                    cout<<"Grade: D\n";

                else
                    cout<<"Result: FAIL\n";
            }
        }

        file.close();
    }

    void payFees()
    {
        int sid;
        float add;

        cout<<"Student ID: ";
        cin>>sid;

        ifstream file("students.txt");
        ofstream temp("temp.txt");

        string line;

        while(getline(file,line))
        {

            vector<string> d=split(line);
            
            if(d.size()<6)
            continue;
            if(stoi(d[0])==sid)


            {
                cout<<"Additional Fee: ";
                cin>>add;

                float total=stof(d[5])+add;
                d[5]=to_string(total);
            }

            temp<<d[0]<<"|"<<d[1]<<"|"<<d[2]<<"|"<<d[3]<<"|"<<d[4]<<"|"<<d[5]<<endl;
        }

        file.close();
        temp.close();

        remove("students.txt");
        rename("temp.txt","students.txt");

        cout<<"Fees Updated\n";
    }
};


class Faculty : public Person
{
public:

    void addFaculty()
    {
        int course;

        inputPerson();

        cout<<"Assigned Course ID: ";
        cin>>course;

        ofstream file("faculty.txt",ios::app);

        file<<id<<"|"<<name<<"|"<<course<<endl;

        file.close();

        cout<<"Faculty Added Successfully\n";
    }

    void viewFaculty()
    {

        ifstream file("faculty.txt");

        if(!file)

        {
        cout<<"No faculty records found.\n";
        return;
        }

        string line;


        cout<<"\n--- FACULTY RECORDS ---\n";

        while(getline(file,line))
            cout<<line<<endl;

        file.close();
    }
};


class Course
{
public:

    void addCourse()
    {
        int id,duration;
        string name;

        cout<<"Course ID: ";
        cin>>id;
        cin.ignore();

        cout<<"Course Name: ";
        getline(cin,name);

        cout<<"Duration (months): ";
        cin>>duration;

        ofstream file("courses.txt",ios::app);

        file<<id<<"|"<<name<<"|"<<duration<<endl;

        file.close();

        cout<<"Course Added\n";
    }

    void viewCourses()
    {

        ifstream file("courses.txt");
        if(!file)
        {
        cout<<"No course records found.\n";
        return;
        }

        string line;


        cout<<"\n--- COURSE RECORDS ---\n";

        while(getline(file,line))
            cout<<line<<endl;

        file.close();
    }
};


void adminMenu()
{
    Student s;
    Faculty f;
    Course c;

    int ch;

    do
    {
        cout<<"\nADMIN MENU\n";
        cout<<"1 Add Student\n";
        cout<<"2 View Students\n";
        cout<<"3 Add Faculty\n";
        cout<<"4 View Faculty\n";
        cout<<"5 Add Course\n";
        cout<<"6 View Courses\n";
        cout<<"7 Exit\n";

        if(!(cin>>ch))
        
        {
        cin.clear();
        cin.ignore(1000,'\n');
        cout<<"Invalid Input\n";
        continue;
        }

        switch(ch)
        {
            case 1:s.addStudent();break;
            case 2:s.viewStudents();break;
            case 3:f.addFaculty();break;
            case 4:f.viewFaculty();break;
            case 5:c.addCourse();break;
            case 6:c.viewCourses();break;
            case 7:break;
            default:cout <<" Invlaid choice\n";
        }


    }while(ch!=7);
}

void facultyMenu()
{
    Student s;
    int ch;

    do
    {
        cout<<"\nFACULTY MENU\n";
        cout<<"1 Record Attendance\n";
        cout<<"2 Enter Marks\n";
        cout<<"3 Exit\n";

        if(!(cin >> ch))
        {
        cin.clear();
        cin.ignore(1000,'\n');
        cout<<"Invalid input\n";
        continue;
        }

        switch(ch)
        {
            case 1:s.updateAttendance();break;
            case 2:s.addMarks();break;
            case 3:break;
            default: cout<<"Invalid choice\n";
        }

    }while(ch!=3);
}

void studentMenu()
{
    Student s;
    Course c;

    int ch;

    do
    {
        cout<<"\nSTUDENT MENU\n";
        cout<<"1 View Students\n";
        cout<<"2 Generate Result\n";
        cout<<"3 Pay Fees\n";
        cout<<"4 View Courses\n";
        cout<<"5 Exit\n";

        if(!(cin>>ch))

        {
        cin.clear();
        cin.ignore(1000,'\n');
        cout<<"Invalid input\n";
        continue;
       }

        switch(ch)
        {
            case 1:s.viewStudents();break;
            case 2:s.generateResult();break;
            case 3:s.payFees();break;
            case 4:c.viewCourses();break;
            case 5:break;
            default: cout<<"Invalid choice\n";
        }

    }while(ch!=5);
}


int main()
{
    int role;
    string user,pass;

    cout<<"===== UNIVERSITY ERP SYSTEM =====\n";
    cout<<"1 Admin\n2 Faculty\n3 Student\n";
    cout<<"Select Role: ";
    cin>>role;

    cout<<"Username: ";
    cin>>user;

    cout<<"Password: ";
    cin>>pass;

    if(role==1 && user=="admin" && pass=="admin123")
        adminMenu();

    else if(role==2 && user=="faculty" && pass=="fac123")
        facultyMenu();

    else if(role==3 && user=="student" && pass=="stu123")
        studentMenu();

    else
        cout<<"Invalid Login\n";

    return 0;
}