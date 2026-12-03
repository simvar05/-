#include <iostream>
#include "Date.h"
#include "Person.h"
#include "Student.h"
#include "Major.h"
#include "Grade.h"
#include "AcademicCalendar.h"
#include "UniversalPortal.h"
#include <limits>
#include <thread>
#include <chrono>
#include <cmath>

void clearCinLine() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::vector<std::string> readCourses(const std::string& label) {
    std::vector<std::string> courses;
    int count = 0;

    std::cout << "How many " << label << "? ";
    while (!(std::cin >> count) || count < 0) {
        std::cout << "Invalid number. Enter 0 or a positive integer: ";
        clearCinLine();
    }
  clearCinLine();

    for (int i = 0; i < count; ++i) {
        std::string course;
        std::cout << "  " << label << " #" << (i + 1) << ": ";
        std::getline(std::cin, course);
        courses.push_back(course);
    }
clearCinLine();
    return courses;
}


void printMenu() {
    std::cout << "\n------------------- UNIVERSAL PORTAL------------------\n";
    std::cout << "--- Students & Majors ---\n";
    std::cout << "1.  Add Student\n";
    std::cout << "2.  Remove Student by Faculty Number\n";
    std::cout << "3.  Find Student by Faculty Number\n";
    std::cout << "4.  Add Major\n";
    std::cout << "5.  List Students by Major\n";
    std::cout << "6.  Show All Majors\n";
    std::cout << "7.  Show Major's GPA\n";

    std::cout << "\n--- Grades & GPA ---\n";
    std::cout << "8.  Calculate Student GPA\n";
    std::cout << "9.  Add Grade to Student\n";
    

    std::cout << "\n--- Academic Calendar ---\n";
    std::cout << "10.   Add Academic Event\n";
    std::cout << "11.   Show All Academic Events\n";
 
    std::cout << "\n--- Transcripts & File Export ---\n";
    std::cout << "12. Generate Academic Transcript (Console)\n";
    std::cout << "13. Export Student Data to File\n";

    std::cout << "\n0.  Exit\n";
    std::cout << "---------------------------------------------------\n";
    std::cout << "Choose an option: ";
}


int main(){

 
  UniversalPortal portal;
  
  
portal.loadMajorsFromFile("src/major.txt");

portal.loadStudentsFromFile("src/student.txt");


portal.loadAcademicCalendarFromFile("src/event.txt");

  while(true){
    int choice;
    printMenu();
    do{
        
        std::cin>>choice;
        clearCinLine();
    }while(choice<0 && choice>11);

  if(!choice){
    std::cout<<"Bye!";
    break;
  }

  switch (choice)
  {

  case 1:{

    std::string name, egn, birth, facultyNum, typeEduc, majorName;
    int groupNum, courseNum = 1;



    std::cout << "Name: ";
    std::getline(std::cin, name);

    while(true){
    std::cout << "EGN: ";
    std::getline(std::cin, egn);
    bool sameNum=false;
    for(const auto& student: portal.getStudents()){
      if(egn==student.getEgn()){
        std::cout<<"Two students can't have same EGN: "<<egn<<" Try again!\n";
        sameNum=true;
        break;
      }
    }
    if(!sameNum){
      break;
    }
    }

    std::cout << "Birth date (DD.MM.YYYY): ";
    std::getline(std::cin, birth);

    while(true){
    std::cout << "Faculty Number: ";
    std::getline(std::cin, facultyNum);
    bool sameNum=false;
    for(const auto& student: portal.getStudents()){
      if(facultyNum==student.getFacultyNum()){
        std::cout<<"Two students can't have same faculty number: "<<facultyNum<<" Try again!\n";
        sameNum=true;
        break;
      }
    }
    if(!sameNum){
      break;
    }
    }


    std::cout<< "Major: ";
    std::getline(std::cin,majorName);

    const Major* major=nullptr;
    for(const auto& majorPortal: portal.getMajors()){
      if(majorPortal.getName()==majorName){
           major=&majorPortal;
           break;
      }
    }
    if(major==nullptr){

      throw std::invalid_argument("No major with such a name!");
    }

    std::cout << "Group: ";
    std::cin >> groupNum;
    
   clearCinLine();
    std::cout << "Education type (Regular / Part-time): ";
    std::getline(std::cin, typeEduc);

    try{
    
    Student student(name,egn,birth,facultyNum,groupNum,courseNum,*major,typeEduc);
    
    portal.addStudent(student);
    
    portal.saveToStudent("src/student.txt");
    
    }
    catch(const std::exception& e){
     std::cout << "ERROR: " << e.what() << "\n";
    }
    break;
  }


  case 2:{

  std::string facultyNum;
  std::cout<<"\nWrite down the faculty number: ";
  std::cin>>facultyNum;
  portal.removeStudentByFacultyNumber(facultyNum);  
  portal.saveToStudent("src/student.txt");  
  break;
  }

  case 3:{

    std::string facultyNum;
    std::cout<<"\nWrite down the faculty number: ";
    std::cin>>facultyNum;
    Student* student=portal.findStudentByFacultyNum(facultyNum);
    if(student==nullptr){
      std::cout<<"Student with faculty number: "<< facultyNum<<" does not exist!";
    }
    else{
      std::cout<<"-----Student--------";
    std::cout<<*student<<"\n";
    }
    break;
  }

  case 4:
  {
      
    std::string name;
    std::cout<<"Major name: "<<std::flush;
    std::getline(std::cin,name);

    std::vector<std::string> mandatoryCourses=readCourses("mandatory course/s");
    std::vector<std::string> electiveCourses=readCourses("elective course/s");

    int allCredits;
    std::cout<<"Credits: ";
    std::cin>>allCredits;

    Major major(name,mandatoryCourses,electiveCourses,allCredits);
    portal.addMajor(major);
    portal.saveToMajor("src/major.txt");
    std::cout<<"Major added successful!";
    break;
  }

  case 5:
  {
    std::string majorName; 
    std::cout<<"Major's Name: "<<std::flush;
    std::getline(std::cin,majorName);
    std::cout << "Stored majors:\n";
for (const auto& m : portal.getMajors()) {
    std::cout << " - [" << m.getName() << "] (len=" << m.getName().size() << ")\n";
}
    const Major* major=nullptr;
    for(const auto& majorPortal:portal.getMajors()){
      if(majorPortal.getName()==majorName){
        major=&majorPortal;
        break;
      }
    }
    if(major==nullptr){

      throw std::invalid_argument("No major with such a name!");
    }

    const std::vector<Student> students=portal.getStudentsByMajor(*major);
    if (students.empty()) {
    std::cout << "Students in Major " << major->getName() << "\n[]\n";
    break;
}
    std::cout<<"Students in Major "<<major->getName()<<"\n[";
    for(auto it=students.begin(); it!=students.end();++it){
      if(std::next(it)==students.end()){
        std::cout<<it->getName()<<"]";
        break;
      }
      std::cout<<it->getName()<<", ";
    }
      break;
  }

  case 6:{

   const std::vector<Major> majors=portal.getMajors();
   std::cout<<"All majors: ";
   for( const auto& major:majors){
    std::cout<<major;
   }
   break;
  }

  case 7:{

     std::string name;
    std::cout<<"Major name: "<<std::flush;
    std::getline(std::cin,name);

    
    portal.showMajorGPA(name);
    break;

  }

  case 8:
  {
    std::string fn;
    std::cout<<"Faculty Number: ";
    std::getline(std::cin,fn);
    std::cout<<"The student with name "<<portal.findStudentByFacultyNum(fn)->getName()<<" has GPA: "<<round(portal.GPA(fn)*10.0)/10.0;
    break;
  }

  case 9:
   {

    std::string fn, course, majorName,dateStr,type;
     int value;
     std::cout<<"Faculty Number: ";
     std::getline(std::cin,fn);
     std::cout<<"Course's name: ";
     std::getline(std::cin,course);
     std::cout<<"Major name: ";
     std::getline(std::cin,majorName);
     std::cout<<"Value: ";
     std::cin>>value;
     clearCinLine();
     std::cout<<"Date(DD.MM.YYYY): ";
     std::getline(std::cin,dateStr);
     std::cout<<"Type(exam, course project, etc.): ";
     std::getline(std::cin,type);
     Grade g(value,course,dateStr,type);
     portal.addGrade(fn,majorName,course,g);
     portal.saveToStudent("src/student.txt");
    break;


   }

  case 10:{

    std::string academicPeriod;
    std::string startDate;
    std::string endDate;

    std::cout << "Academic Period: ";
    std::getline(std::cin, academicPeriod);

    std::cout << "Start Date (DD.MM.YYYY): ";
    std::getline(std::cin,startDate);

    std::cout << "End Date (DD.MM.YYYY): ";
    std::getline(std::cin,endDate);
     AcademicCalendar event(academicPeriod,startDate,endDate);
     portal.addAcademicEvent(event);
     std::cout<<"The events is added!";
     portal.saveToAcademicCalendar("src/event.txt");
    break;
  }


  case 11:{
    portal.showAllAcademicEvents();
    break;
  }

  case 12:{

   std::string facultyNum;
    std::string academicPeriod;

    std::cout << "Faculty Number: ";
    std::getline(std::cin, facultyNum);

    std::cout << "Academic Period: ";
    std::getline(std::cin, academicPeriod);
try{
  portal.generateAcademicTranscript(facultyNum,academicPeriod,std::cout);
}
catch (const std::invalid_argument& e) {
        std::cerr << "Error: " << e.what() << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << "\n";
    }
    break;
  }

  case 13:{
      std::ofstream MyFile("src/NewStudentFile.txt");
       std::string facultyNum;
    std::string academicPeriod;

    std::cout << "Faculty Number: ";
    std::getline(std::cin, facultyNum);

    std::cout << "Academic Period: ";
    std::getline(std::cin, academicPeriod);
    portal.OutFileStreamStudent(MyFile,facultyNum,academicPeriod);
    break;
  }
 

  default:
    break;
  }
  std::cout<<"\nLoading.....\n";
std::this_thread::sleep_for(std::chrono::seconds(10));

}



}
