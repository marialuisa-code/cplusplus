#include "promotion.h"

/**
 * @brief Constructor of the Promotion Class to manage the List of student
 * @param filename, path to the data CSV file
*/
Promotion::Promotion(QString filename)
{
    qDebug() << "[+] Promotion";

    // load CSV File here
    // replace the remaining lines
    students.append(Student("994","BAILLIVY","ADRIEN","11","S"));
    students.append(Student("779","BOULAND","ALEXIS","35","S"));
    students.append(Student("909","CHARPY","ARTHUR","69","STI"));
}


/**
 * @brief Function to add a student to the promotion list
 * @param etu The current student
*/
void Promotion::add(const Student &etu)
{

}

/**
 * @brief Function to remove a specific student
 * @param listText the student text as in the view list
*/
void Promotion::remove(const QString& listText)
{

}

/**
 * @brief Function to remove a specific student
 * @param etu The student to remove
*/
void Promotion::remove(const Student &etu)
{

}

/**
 * @brief Search the student according to his ID Card
 * @param cardID ID card of the student
 * @return Student
*/
Student Promotion::find(QString cardID) const
{
    return Student();
}

/**
 * @brief Print the student information
*/
QDebug operator<<(QDebug  os, const Promotion& dt)
{
    for (const Student& student : dt.students)
    {
        os << student << "\n";
    }

    return os;
}
