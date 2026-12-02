#include <string>
#include <iostream>
#include "Student.h"
#include "Grade.h"
#include "AcademicCalendar.h"
#include <vector>


class UniversalPortal{

    private:
    std::vector<Student> students;
    std::vector<AcademicCalendar> academicCalendar;
    std::vector<Major> majors;

    public:
    UniversalPortal();
    ~UniversalPortal();
   
    const std::vector<Student>& getStudents() const;
   const std::vector<AcademicCalendar>& getAcademicCalendar() const;
  std::vector<AcademicCalendar>& getAcademicCalendar(); 
    const std::vector<Major>& getMajors() const;
    void addStudent(const Student& newStudent);
    bool removeStudentByFacultyNumber(const std::string& facultyNum);
    Student* findStudentByFacultyNum(const std::string& facultyNum);
    const Student* findStudentByFacultyNum(const std::string& facultyNum) const;
    void addGrade(const std::string& facultyNum,const std::string& majorName,const std::string& course, const Grade& grade);
    double GPA(const std::string& facultyNum) const;
    void addAcademicEvent(const AcademicCalendar& academicCalendar);
    void addMajor(const Major& major);
    const std::vector<Student> getStudentsByMajor(const Major& major)const;
    void generateAcademicTranscript(const std::string& facultyNum,const std::string& aPeriod ,std::ostream& os)const;
    void OutFileStreamStudent(std::ofstream& filename, const std::string& facultyNum, const std::string& aPeriod) const;
    void saveToMajor(const std::string& majorFile) const;
    void saveToStudent(const std::string& studentFile) const;
    void saveToAcademicCalendar(const std::string& academicCalendarFile)const;
    void loadFromFile(const std::string& majorFile, const std::string& studentFile, const std::string& AcademicCalendar);
    void loadMajorsFromFile(const std::string& filename);
    void loadStudentsFromFile(const std::string& filename);
    void loadAcademicCalendarFromFile(const std::string& filename);
    void showAllAcademicEvents();
    void showMajorGPA(const std::string& majorName)const;
};