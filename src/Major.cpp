#include <string>
#include <iostream>
#include <stdexcept>
#include <vector>
#include "Major.h"
#include <set>


void Major::setName(const std::string& name){

    if(name.empty()){
        throw std::invalid_argument("Must contain name of the major!");
    }
    else{
        this->name=name;
    }
}

void Major::setNecessaryCourses(const std::vector<std::string>& newCourse){
    
    necessaryCourses.clear();
    
        std::set<std::string> seen;
    necessaryCourses.clear();
    for(int i=0; i<newCourse.size(); i++){
        if(newCourse[i].empty()) 
        {continue;
        }
        if (!seen.insert(newCourse[i]).second){
            continue;
        }
        necessaryCourses.push_back(newCourse[i]);
    }
    this->necessaryCourses=newCourse;
    
    
}

void Major::setChoiceableCourses(const std::vector<std::string>& newCourse){
    
         choiceableCourses.clear();
        std::set<std::string> seen;
    choiceableCourses.clear();
    for(int i=0; i<newCourse.size(); i++){
        if(newCourse[i].empty()) 
        {continue;
        }
        if (!seen.insert(newCourse[i]).second){
           continue;
        }
        
     choiceableCourses.push_back(newCourse[i]);
    
    }
    this->choiceableCourses=newCourse;
}


void Major::setAllCredits(int allCredits){
    if(allCredits<=0 || allCredits>100){
        throw std::invalid_argument("The credits must be between 1 and 100!");
    }

    
    this->credits=allCredits;
}

Major::Major(): studentsCount(0){
    setName("None");
    setNecessaryCourses({"None"});
    setChoiceableCourses({"None"});
    setAllCredits(40);
}

Major::Major(std::string name, std::vector <std::string> necessaryCourses,std::vector <std::string> choiceableCourses, int credits){
         setName(name);
    setNecessaryCourses(necessaryCourses);
    setChoiceableCourses(choiceableCourses);
    setAllCredits(credits);
}

Major::~Major(){};

const std::string& Major::getName()const{

    return name;
}

    const std::vector<std::string>& Major::getMandatoryCourses()const{
       return necessaryCourses;
    }

    const std::vector<std::string>& Major::getElectiveCourses() const{
        return choiceableCourses; 
        }
    int Major::getStudentCount() const{
      return studentsCount;
    }
    int Major::getAllCredits() const{
      return credits;
    }

    std::ostream& operator<<(std::ostream& os, const Major& major){
        os<<"\n Major's Name: "<< major.getName()<<"    |     Courses: [";
        for(int i=0; i<major.getMandatoryCourses().size(); i++){
            if(i+1==major.getMandatoryCourses().size()){
                os<<major.getMandatoryCourses()[i];
            }
            os<<major.getMandatoryCourses()[i]<<",";
            
        }
        for(int i=0; i<major.getElectiveCourses().size(); i++){
            if(i+1==major.getElectiveCourses().size()){
                os<<major.getElectiveCourses()[i];
                break;
            }
            os<<major.getElectiveCourses()[i]<<",";
            
        }
        os<<"      |     Students' Count: "<<major.getStudentCount()<<"      |      All credits throughout the major: "<< major.getAllCredits()<<"\n";
        return os;
    }

     std::vector<std::string> Major::getAllCourses()const{
         std::vector<std::string> allCourses=necessaryCourses;
         allCourses.insert(allCourses.end(),choiceableCourses.begin(),choiceableCourses.end());
         return allCourses;
    }
