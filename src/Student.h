#pragma once

#include <string>
#include <iostream>
#include "Person.h" 
#include <map>
#include "Grade.h"
#include "Major.h"

class Student: public Person{

    private:
    std::string facultyNum;
    int groupNum;
    int courseNum;
    std::string type_educ;
    Major major;
    std::map<std::string, Grade> grades;

    public:
    Student();
    ~Student();
    Student(const std::string& name, const std::string& egn, const std::string& birth,const std::string& facultyNum, int groupNum, int courseNum, const Major& major, const std::string& type_educ);
   
    void setFacultyNum(const std::string& facultyNum);
    void setGroupNum(const int groupNum);
    void setCourseNum(const int courseNum);
    void setTypeEduc(const std::string& type_educ);
    void setMajor(const Major& major);
    const Major& getMajor() const;
    const std::string& getFacultyNum() const;
    int getGroupNum() const;
    int getCourseNum() const;
    int getSize() const;
    const std::string& getTypeEduc() const;
    void setGrades(const std::map<std::string, Grade> & grades);
    std::map<std::string, Grade>&  getGrades() ;
    const std::map<std::string,Grade>& getGrades() const;
    
    virtual void print(std::ostream& os) override;
   friend std::ostream& operator<<(std::ostream& os, Student& student);
    
};