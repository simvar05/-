#include <string>
#include <iostream>
#include "UniversalPortal.h"
#include <cmath>
#include <stdexcept>
#include <vector>
#include <list>
#include <limits>
#include <cctype>


bool normalFacultyNum(const std::string& facultyNumber){
    if(facultyNumber.empty()){
            throw std::invalid_argument("The Faculty Number cant't be empty!");
        }
        else if(facultyNumber.length()!=9){
            throw std::invalid_argument("The lenght is invalid! Try again!");
        }
        else{
            for(char c:facultyNumber){
                if(!std::isdigit(static_cast<unsigned char>(c))) {
                    throw std::invalid_argument("The faculty number must contain only numbers!");
                }
            }
}
return true;
}




UniversalPortal::UniversalPortal(): students({}), academicCalendar({}),majors({}){};



UniversalPortal::~UniversalPortal(){};

const std::vector<Student>& UniversalPortal::getStudents() const{

    return  students;
}

    const std::vector<AcademicCalendar>& UniversalPortal::getAcademicCalendar() const{
 
        return academicCalendar;

    }
    std::vector<AcademicCalendar>& UniversalPortal::getAcademicCalendar(){

        return academicCalendar;
    }
    const std::vector<Major>& UniversalPortal::getMajors() const{

      return majors;

    }

    void UniversalPortal::addStudent(const Student& newStudent){
        for(int i=0;i<majors.size();i++){
            if(majors[i].getName()==newStudent.getMajor().getName()){
                students.push_back(newStudent);
                return;
            }
        
        }
        throw std::invalid_argument("That student doesn't belong here!");
    }

    bool UniversalPortal::removeStudentByFacultyNumber(const std::string& facultyNum){
        if(!normalFacultyNum(facultyNum)){
            throw std::invalid_argument("Not normal faculty number!");
        }
        for(auto it=students.begin(); it!=students.end();++it){
            if(it->getFacultyNum()==facultyNum){
               students.erase(it);
               std::cout<<"The student is removed successfully!";
               return true;
            }
        
    }
        throw std::invalid_argument("Can't find any student with that Faculty Number!");
    }


    Student* UniversalPortal::findStudentByFacultyNum(const std::string& facultyNum){
        
        if(normalFacultyNum(facultyNum)){
        for(auto it=students.begin(); it!=students.end();++it){
           if(it->getFacultyNum()==facultyNum){
            std::cout<<"";
            return &(*it);
           }
        }
    }
    
    return(nullptr);
    }

    const Student* UniversalPortal::findStudentByFacultyNum(const std::string& facultyNum) const{
        
        if(normalFacultyNum(facultyNum)){
        for(auto it=students.begin(); it!=students.end();++it){
           if(it->getFacultyNum()==facultyNum){
            
            return &(*it);
           }
        }
    }
    return(nullptr);
    }

    void UniversalPortal::addGrade(const std::string& facultyNum,const std::string& majorName,const std::string& course, const Grade& grade){

        if(!normalFacultyNum){
            throw std::invalid_argument("Not normal faculty Number!");
        }

        Student* student=findStudentByFacultyNum(facultyNum);
        Major major;
        bool noMajor=false;
        for(const auto& majorP:majors){
            if(majorP.getName()==majorName){
                 major=majorP;
                 noMajor=true;
                 break;
            }
        }
        if(!noMajor){
            std::cout<<"No major with this name: "<< majorName;
            return;
        }
         if(student->getMajor().getName()!=major.getName()){ 
            throw std::invalid_argument("This student doesn't have that course!");
         }
             for(const auto &courseMajor: major.getAllCourses()){
                if(courseMajor==course){
                    student->getGrades().insert({course,grade});
                }
             }
    }

    double UniversalPortal::GPA(const std::string& facultyNum) const{

        if(!normalFacultyNum){
            throw std::invalid_argument("Invalid faculty number"+ facultyNum);
        }
        Student student;
        bool noFacNum=false;
        for(const auto& studentP:students){
            if(studentP.getFacultyNum()==facultyNum){
               student=studentP;
               noFacNum=true;
               break;
            }
        }
        if(!noFacNum){
            throw std::invalid_argument("No student with a faculty number: "+facultyNum);
        }
        double average=0.0;
        for(const auto& grade: student.getGrades()){
            average=average+grade.second.getValue();
        }
        return average/student.getGrades().size();
    }

    
    

    void UniversalPortal::addMajor(const Major& newMajor){
        for(const auto& major: majors){
            if(major.getName()==newMajor.getName()){
                 throw std::invalid_argument("The major" +major.getName() + "is already in the list!");
            }
        }
        majors.push_back(newMajor);
    }

    const std::vector<Student> UniversalPortal::getStudentsByMajor(const Major& major)const{
        if(getStudents().empty()){
              throw std::invalid_argument("No Students enrolled!");
        }
        
        else{
            std::vector<Student> studentsInMajor;
        bool noStudentsInMajor=false;
        for(auto it=students.begin(); it!=students.end();++it){
           if(it->getMajor().getName()==major.getName()){
                  studentsInMajor.push_back(*it);
                  if(!noStudentsInMajor){
                    noStudentsInMajor=true;
                  }
           }
        }
        if(!noStudentsInMajor){
            throw std::invalid_argument("No students in major: " + major.getName());
        }
        return studentsInMajor;
    }
          
}

void UniversalPortal::addAcademicEvent(const AcademicCalendar& AcademicCalendar){
     for(const auto& calendar: academicCalendar){
        if(calendar.getAcademicPeriod()==AcademicCalendar.getAcademicPeriod()){
            throw std::invalid_argument("Cant have two same calendar events: "+ calendar.getAcademicPeriod());
        }
     }
     academicCalendar.push_back(AcademicCalendar);
}


void UniversalPortal::generateAcademicTranscript(const std::string& facultyNum,const std::string& aPeriod, std::ostream& os) const {
    bool noStudent=false;
    Student student;
    for(auto it=students.begin(); it!=students.end();++it){
      if(facultyNum==it->getFacultyNum()){
        student=(*it);
        noStudent=true;
        break;
      }
    }
    if(!noStudent){
        throw std::invalid_argument("No Student with faculty number: "+ facultyNum);
    }

    os<<"---------------------Academic Transcript-----------------------------------"<<"\n\n";
    os<<student;
    int passedCourses=0;
    double sumGrades;
    int missedCourses=0;
    bool isPassed;
    for(auto&[subject,grade]: student.getGrades()){
        int grade_val=grade.getValue();
        isPassed=(grade_val>3);
        (isPassed)? os<<"\nSubject: "<<subject<<"  Status: Passed!": os<<"\nSubject: "<<subject<<"  Status: Failed!";
        if(isPassed){
            passedCourses++;
        }
        
    }
    double sumAvg=round(GPA(facultyNum)*10.0)/10.0;
    os<<"\n\nGPA: "<< sumAvg;
    std::vector<std::string> mandatoryCourses=student.getMajor().getMandatoryCourses();
    for(const auto& mandatoryCourse: mandatoryCourses){
        const auto& req= student.getGrades().find(mandatoryCourse);
        if (req == student.getGrades().end() || req->second.getValue() < 3.0){
            missedCourses++;
        }
    }
    os<<"\nAll passed: "<< passedCourses<<"/"<<student.getGrades().size()<<"\n";
    (missedCourses==0)?os<<"\n\nAll completed! Congratulations!":os<<"\n\nYou still have course/s to be passed!";

     const AcademicCalendar* academicCalendar=nullptr;
    for(const auto& period: getAcademicCalendar()){
        if(period.getAcademicPeriod()==aPeriod){
          academicCalendar=&period;
          break;
        }
    }
    if(academicCalendar==nullptr){
        throw std::invalid_argument("No event in the calendar!");
    }
    os<<"\n                                Academic calendar of  "<<academicCalendar->getAcademicPeriod()<<"                      \n                           Start:"<<academicCalendar->getStartDateFormat()<<"\n                     End: "<<academicCalendar->getEndDateFormat()<<"\n\n";
    
    os<<"\n\n---------------------------------------------------------------------------------------------------\n\n";
    
}


void UniversalPortal::OutFileStreamStudent(std::ofstream& filename, const std::string& facultyNum, const std::string& aPeriod) const{
   generateAcademicTranscript(facultyNum,aPeriod,std::cout);
    std::ofstream& OutFile(filename);
    if(OutFile.is_open()){ 
        generateAcademicTranscript(facultyNum,aPeriod,OutFile);
        OutFile.close();
    }
    else{
        throw std::runtime_error("Could open the file!");
    }

}



void UniversalPortal::saveToAcademicCalendar(const std::string& academicCalendarFile)const{
     
     std::ofstream OutAcademicCalendar(academicCalendarFile);

    if(!OutAcademicCalendar.is_open()){
        throw std::runtime_error("Couldn't open the file "+ academicCalendarFile);
    }

    OutAcademicCalendar<<academicCalendar.size()<<"\n";
    for(const auto& AcademicCalendar:academicCalendar){
        OutAcademicCalendar<<AcademicCalendar.getAcademicPeriod()<<"\n";
        OutAcademicCalendar<<AcademicCalendar.getStartDateFormat()<<"\n";
        OutAcademicCalendar<<AcademicCalendar.getEndDateFormat()<<"\n";
    }
    OutAcademicCalendar.close();
}

void UniversalPortal::saveToStudent(const std::string& studentFile)const{
    
    std::ofstream OutStudent(studentFile);

    if(!OutStudent.is_open()){
        throw std::runtime_error("Couldn't open the file "+ studentFile);
    }
    
    
    if (students.size() == 0) {
    OutStudent << 0 << "\n";
    OutStudent.close();
    return;
}
    OutStudent<<students.size()<<"\n";
    
    for(const auto& student: students){
        OutStudent<<student.getName()<<"\n";
        OutStudent<<student.getEgn()<<"\n";
        OutStudent<<student.getBirthday()<<"\n";
        std::cout << "[SAVE BIRTH] [" << student.getBirthday() << "]\n";
        OutStudent<<student.getFacultyNum()<<"\n";
        OutStudent<<student.getGroupNum()<<"\n";
        OutStudent<<student.getCourseNum()<<"\n";
        OutStudent<< student.getTypeEduc() << "\n";
        OutStudent<<student.getMajor().getName()<<"\n";
        

        const auto& grades=student.getGrades();
        OutStudent<<grades.size()<<"\n";
        for(const auto& grade: grades){
           OutStudent<<grade.first<<"\n";
           OutStudent<<grade.second.getValue()<<"\n";
           OutStudent << grade.second.getDate()<<"\n";
           OutStudent<< grade.second.getType() <<"\n";
        }

    }
    OutStudent.close();

}


void UniversalPortal::saveToMajor(const std::string& majorFile) const{
     std::ofstream OutMajor(majorFile);
    
    

    if(!OutMajor.is_open()){
        throw std::runtime_error("Couldn't open the file "+ majorFile);
    }

    OutMajor<<majors.size()<<"\n";
    for(const auto& major: majors){
       OutMajor<<major.getName()<<"\n";
       

       const auto mandatoryCourses=major.getMandatoryCourses();
       OutMajor<<mandatoryCourses.size()<<"\n";
       for(const auto& mandatory:mandatoryCourses){
        OutMajor<<mandatory<<"\n";
       }

        const auto electiveCourses=major.getElectiveCourses();
       OutMajor<<electiveCourses.size()<<"\n";
       for(const auto& elective:electiveCourses){
        OutMajor<<elective<<"\n";
       }

       OutMajor<<major.getAllCredits()<<"\n";
       
    }

   

   
    
OutMajor.close(); 

}

void UniversalPortal::loadMajorsFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw std::runtime_error("Cannot open majors file: " + filename);
    }

    size_t majorsCount = 0;
    in >> majorsCount;
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    for (size_t i = 0; i < majorsCount; ++i) {
        std::string name;
        std::getline(in, name);

        size_t mandCount = 0;
        in >> mandCount;
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::vector<std::string> mandatoryCourses;
        for (size_t j = 0; j < mandCount; ++j) {
            std::string course;
            std::getline(in, course);
            mandatoryCourses.push_back(course);
        }

        size_t elecCount = 0;
        in >> elecCount;
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::vector<std::string> electiveCourses;
        for (size_t j = 0; j < elecCount; ++j) {
            std::string course;
            std::getline(in, course);
            electiveCourses.push_back(course);
        }

        int allCredits = 0;
        in >> allCredits;
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (allCredits < 1 || allCredits > 100) {
    allCredits = 60; 
}

        Major majorFromFile(name, mandatoryCourses, electiveCourses, allCredits);
        this->addMajor(majorFromFile);
        
    }
    in.close();
}


static void trimCR(std::string& s) {
    if (!s.empty() && s.back() == '\r') {
        s.pop_back();
    }
}

void UniversalPortal::loadStudentsFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw std::runtime_error("Cannot open students file: " + filename);
    }

    this->students.clear();

    size_t studentsCount = 0;
    if (!(in >> studentsCount)) {
        return;
    }
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
   
    for (size_t i = 0; i < studentsCount && in; ++i) {
        std::string name, egn, birthStr, facultyNum, typeEduc, majorName;
        int groupNum = 0, courseNum = 0;

        std::getline(in, name);
        trimCR(name);
        

        std::getline(in, egn);
        trimCR(egn);
        

        std::getline(in, birthStr);
        trimCR(birthStr);
        

        std::getline(in, facultyNum);
        trimCR(facultyNum);

        in >> groupNum;
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        in>>courseNum;
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::getline(in, typeEduc);
        trimCR(typeEduc);

        std::getline(in, majorName);
        trimCR(majorName);

        Major foundMajor;
        bool majorFound = false;
        for (const auto& m : this->majors) {
            if (m.getName() == majorName) {
                foundMajor = m;
                majorFound = true;
                break;
            }
        }
        if (!majorFound && !this->majors.empty()) {
            foundMajor = this->majors[0];
        }


        size_t gradesCount = 0;
        in >> gradesCount;
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::map<std::string, Grade> grades;
        for (size_t gIdx = 0; gIdx < gradesCount; ++gIdx) {
            std::string subj;
            std::getline(in, subj);
            trimCR(subj);
            std::cerr << "[g] grade " << gIdx << " " << subj << "\n";

            int gradeVal = 0;
            in >> gradeVal;
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::string gradeDateStr;
            std::getline(in, gradeDateStr);
            trimCR(gradeDateStr);

            std::string type;
            std::getline(in, type);
            trimCR(type);

            try {
                Grade g;
                g.setValue(gradeVal);
                g.setSubject(subj);
                g.setDate(gradeDateStr);
                g.setType(type);
                grades[subj] = g;
                
            } catch (const std::exception& e) {
                std::cerr << "Load Grade Error! " << e.what() << "\n";
            }
        }

       try {
        
        
    Student s(name, egn, birthStr, facultyNum, groupNum, courseNum, foundMajor, typeEduc);
    
    if (!grades.empty()) {
        s.setGrades(grades);
    }
    this->addStudent(s);
    
} catch (const std::exception& e) {
    std::cerr << "Exception " << e.what() << "\n";
} catch (...) {
    std::cerr << "Unknown Exception!\n";
}
 

    }
    
in.close();     
    
}

void UniversalPortal::loadAcademicCalendarFromFile(const std::string& filename){
     std::ifstream in(filename);
    if (!in.is_open()) {
        throw std::runtime_error("Cannot open calendar file: " + filename);

    }
    size_t calendarCount=0;
    in>>calendarCount;
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    for(size_t count=0;count<calendarCount;count++){
        std::string academicPeriod, startDate, endDate;
        std::getline(in, academicPeriod);
        std::getline(in,startDate);
        std::getline(in,endDate);
        AcademicCalendar academicCalendar(academicPeriod,startDate,endDate);
        this->addAcademicEvent(academicCalendar);
    }
in.close();
}
void UniversalPortal::loadFromFile(const std::string& majorFile,
                                   const std::string& studentFile,
                                   const std::string& AcademicCalendar) {

try {
        loadMajorsFromFile(majorFile);
    } catch (const std::exception& e) {
        std::cerr << "[LOAD MAJORS ERROR] " << e.what() << "\n";
    }

    try {
        loadStudentsFromFile(studentFile);
    } catch (const std::exception& e) {
        std::cerr << "[LOAD STUDENTS ERROR] " << e.what() << "\n";
    }

    try {
        loadAcademicCalendarFromFile(AcademicCalendar);
    } catch (const std::exception& e) {
        std::cerr << "[LOAD CALENDAR ERROR] " << e.what() << "\n";
    }
}

void UniversalPortal::showAllAcademicEvents(){
    
    if(getAcademicCalendar().empty()){
         throw std::invalid_argument("No events in the Portal!");
    }
    for(const auto& event: getAcademicCalendar()){
        std::cout<<event;
    }
}

 void UniversalPortal::showMajorGPA(const std::string& majorName)const{
     Major majorGPA;
    for(const auto& major:majors){
        if(major.getName()==majorName){
            majorGPA=major;
            break;
        }
    }
    const std::vector<Student> majorStudents=getStudentsByMajor(majorGPA);
  if(majorStudents.empty()){
    throw std::invalid_argument("No students in major "+ majorGPA.getName());  
}
double averageMajorGPA=0.0;
for(const auto& student: majorStudents){\
    if(!student.getGrades().empty()){
    averageMajorGPA+=GPA(student.getFacultyNum());
}
}
averageMajorGPA=averageMajorGPA/majorStudents.size();
std::cout<<"\nThe GPA in major "<<majorGPA.getName()<<" is: "<<averageMajorGPA<<"\n";
}
