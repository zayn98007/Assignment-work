#include<iostream>
#include<stdlib.h>
#include<fstream>
#include<vector>
using namespace std;
class employee
{
public:
string name;
string role;
double salary;
int id;
employee(int id,string name,string role)
{
    this->id=id;
    this->name=name;
    this->role=role;
    setsalary(role);
}

virtual double setsalary(string role)
{
    if(role=="Manager"){
        salary=250000;
    }
    else if(role=="Develepor"){
        salary=200000;
    }
    else if(role=="Intern"){
        salary=25000;
    }
    else{
        salary=100000;
    }
}
virtual void displayinfo()
{
    cout<<"ID: "<<id<<endl<<"Name: "<<name<<endl<<"Role: "<<role<<endl<<"Salary: "<<salary<<"Pkr"<<endl;
}

string getrole(){
    return role;
}

string getname(){
    return name;
}
int getid()const{
    return id;
}

    void updatesalary(const string& newRole) {
        role = newRole;  
        if (newRole == "Manager") {
            salary = 250000; 
        } else if (newRole == "Developer") {
            salary = 200000;  
        } else if (newRole == "Intern") {
            salary = 25000;  
        } else {
            salary = 100000;  
        }
    }

    double getsalary() const{
        return salary;
    }
};

class manager:public employee
{
    public:
    manager(int id,string name):employee(id,name,"Manager"){
        setsalary("Manager");
    }

};
 class developer:public employee{
    public:
    developer(int id,string name):employee(id,name,"Developer"){
        setsalary("Developer");
    }

 };

 class intern:public employee{
    public:
    intern(int id,string name):employee(id,name,"Intern"){
        setsalary("Intern");
    }
 };

 class payrollsystem{
    public:
    double calculatesalary(employee* employee,double bonus,double deduction){
        double basesalary= employee->getsalary();
        double finalsalary= basesalary + bonus - deduction;
        return finalsalary;
    }

 };

 class employeemanagementsystem{

    public:
    
    vector<employee*>employees;
    void addemployee(employee* employee){
        employees.push_back(employee);
    }


    void removeemployee(int id) {
    


        for (auto it = employees.begin(); it !=employees.end();++it)
        {
            if ((*it)->getid()==id)
            {
                employees.erase(it);
                cout<<"Employee with ID: "<<id<<" removed."<<endl;
                return;

            }
        
        } cout<<"Employee with ID: "<<id<<" not found"<<endl;
}

    void updateemployeedetail(int id,string newname,string newrole){
        for(auto& employee : employees){
            if(employee->getid()==id){
            employee->updatesalary(newrole);
            cout<<"Updated employee Details"<<endl;
            employee->displayinfo();
            return;
            }
        }
        cout<<"Employee with ID: "<<id<<" not found."<<endl;
    }
    void viewemployeelist(){
        for(auto&employee: employees){
            employee->displayinfo();
        }
    }

    void generateemployeereport(){
        cout<<"Employee report: "<<endl;
        for(auto&employee: employees){
            employee->displayinfo();
        }
    }
 };


int main() {
    employeemanagementsystem ems;
    payrollsystem payroll;

    int choice, id;
    string name, role;
    double bonus, deduction;

    while (true) {
        cout << "\nEmployee Management System Menu: \n";
        cout << "1. Add Employee\n";
        cout << "2. Remove Employee\n";
        cout << "3. Update Employee Details\n";
        cout << "4. View Employee List\n";
        cout << "5. Generate Employee Report\n";
        cout << "6. Calculate Salary\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "\nEnter Employee ID: ";
                cin >> id;
                cout << "Enter Employee Name: ";
                cin >> name;
                cout << "Enter Employee Role (Manager/Developer/Intern): ";
                cin >> role;
                if (role == "Manager") {
                    ems.addemployee(new manager(id, name));
                } else if (role == "Developer") {
                    ems.addemployee(new developer(id, name));
                } else if (role == "Intern") {
                    ems.addemployee(new intern(id, name));
                } else {
                    cout << "Invalid Role!" << endl;
                }
                break;

            case 2:
                cout << "\nEnter Employee ID to remove: ";
                cin >> id;
                ems.removeemployee(id);
                break;

            case 3:
                cout << "\nEnter Employee ID to update: ";
                cin >> id;
                cout << "Enter new name: ";
                cin >> name;
                cout << "Enter new role (Manager/Developer/Intern): ";
                cin >> role;
                ems.updateemployeedetail(id, name, role);
                break;

            case 4:
                cout << "\nEmployee List: \n";
                ems.viewemployeelist();
                break;

            case 5:
                cout << "\nGenerating Employee Report: \n";
                ems.generateemployeereport();
                break;

            case 6:
                cout << "\nEnter Employee ID to calculate salary: ";
                cin >> id;
                cout << "Enter bonus: ";
                cin >> bonus;
                cout << "Enter deduction: ";
                cin >> deduction;
                for (auto& emp : ems.employees) {
                    if (emp->getid() == id) {
                        double finalSalary = payroll.calculatesalary(emp, bonus, deduction);
                        cout << "Final salary of employee with ID " << id << ": " << finalSalary << " Pkr" << endl;
                        break;
                    }
                }
                break;

            case 7:
                cout << "Exiting the system. Goodbye!" << endl;
                exit(0);

            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }

    return 0;
}