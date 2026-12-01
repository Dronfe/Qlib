#include <iostream>
using namespace std; 


class student{
    private:
        string name;
        int rollNo;  
        int marks; 
    public:
        student(string n,int r ,int m){
            name = n;
            rollNo = r;
            marks = m; 
         } 
         void display(){ 
            cout << "Name  :"<<name <<"\n"; 
            cout << "rollNo:"<<rollNo<<"\n";
            cout << "Marks"<<marks<<"\n"; 
         } 
         void setMarks(int m){
            marks = m;
          }
          int getMarks() {
            return marks;
 }
};
int main() {
 // Creating objects
 student s1("Anu", 101, 85);
 student s2("Rahul", 102, 90);
 cout << "Student 1 Details:\n";
 s1.display();
 cout << "\nStudent 2 Details:\n";
 s2.display();
 // Updating marks of s1
 s1.setMarks(95);
 cout << "\nAfter updating Student 1 marks:\n";
 s1.display();
 return 0;

 }
