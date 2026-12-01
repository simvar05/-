#include <string>
#include <iostream>
#include "Student.h"
#include <stdexcept>
#include <cctype>

void Student::setFacultyNum(const std::string& facultyNum){

    if(facultyNum.empty()){
        this->facultyNum="[Faculty Number]";
    }
    else{

        if(facultyNum.length()!=9){
            throw std::invalid_argument("The lenght is invalid! Try again!");
        }
       
        int i=0;
    while(i!=facultyNum.length()){
        
        if(!std::isdigit(static_cast<unsigned char>(facultyNum[i]))){ 
            throw std::invalid_argument("Not a digit! Try again!");
        }
        i++;
    }
    this->facultyNum=facultyNum;
        
    }


}
    void Student::setGroupNum(const int groupNum){
                if(groupNum<=0){
                   this->groupNum=0;
                }
                else{
                    this->groupNum=groupNum;
                }
    }

    void Student::setCourseNum(const int courseNum){
        if(courseNum<=0 || courseNum>4){
            this->courseNum=0;
        }
        else{
            this->courseNum=courseNum;
        }
    }

    
    

   


 void Student::setTypeEduc(const std::string& type_educ){
    if(type_educ.empty()){
        this->type_educ="None";
    }
    else{
        (type_educ=="Regular" || type_educ=="Part-time")? this->type_educ=type_educ : throw std::invalid_argument("Not valid type of education!"); 
    }
 }

 void Student::setMajor(const Major& major){
    this->major=major;
 }

 const Major& Student::getMajor() const{
    return major;
 }

 Student::Student(): Person(){
    
    Major major;
    setFacultyNum("");
    setGroupNum(0);
    setCourseNum(0);
    setMajor(major);
    
    
 }
Student::~Student(){};

 Student::Student(const std::string& name, const std::string& egn, const std::string& birth,const std::string& facultyNum, int groupNum, int courseNum,const Major& major , const std::string& type_educ) : Person(name,egn,birth){
    setFacultyNum(facultyNum);
    setGroupNum(groupNum);
    setCourseNum(courseNum);
    setMajor(major);
    setTypeEduc(type_educ);
    setGrades({});
 }

 
const std::string& Student::getFacultyNum() const{
    return facultyNum;
}



int Student::getGroupNum()const {
   return groupNum;
}

int Student::getCourseNum() const{
    return courseNum;
}



const std::string& Student::getTypeEduc() const{
    return type_educ;
}


void Student::print(std::ostream& os)  {

    Person::print(os);
    os<<"\nFaculty Number: "<< getFacultyNum()<< "\nGroup Number: "<< getGroupNum()<<"\nCourse Number: " << getCourseNum() << "\nMajor: "<<getMajor().getName()<< "\nEducation plan: "<< getTypeEduc()<< "\n";
}

std::ostream& operator<<(std::ostream& os, Student& student){
    student.print(os);
    return os;
}

void Student::setGrades(const std::map<std::string,Grade>& grades){
               this->grades=grades;
}

const std::map<std::string, Grade>& Student::getGrades() const{
    return grades;
}

std::map<std::string, Grade>& Student::getGrades(){
    return grades;
}