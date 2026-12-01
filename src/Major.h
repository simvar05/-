#pragma once


#include <string>
#include <iostream>
#include <vector>


class Major{

    private:
    std::string name;
    int studentsCount;
    std::vector <std::string> necessaryCourses;
    std::vector <std::string> choiceableCourses;
    int credits;

    public:
    void setName(const std::string& name);
    void setNecessaryCourses(const std::vector< std::string>& newCourses);
    void setChoiceableCourses(const std::vector<std::string>& newCourses);
    void setAllCredits(int allCredits);
    Major(std::string name, std::vector <std::string> necessaryCourses,std::vector <std::string> choiceableCourses, int credits);
    Major();
    ~Major();
    const std::string& getName()const;
    const std::vector<std::string>& getMandatoryCourses()const ;
    const std::vector<std::string>& getElectiveCourses() const;
    std::vector<std::string> getAllCourses() const;
    int getStudentCount() const;
    int getAllCredits() const;
    friend std::ostream& operator<<(std::ostream& os,const Major& major);
    
};