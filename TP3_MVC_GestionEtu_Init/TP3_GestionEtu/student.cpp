#include "student.h"

/**
 * @brief Constructor of the Sudent class
*/
Student::Student(QString cardID, QString lastname, QString firstname, QString department, QString bac):
    cardID(cardID), lastname(lastname), firstname(firstname), department(department), bac(bac)
{
}

/**
 * @brief Print the student information
*/
QDebug operator<<(QDebug os, const Student& dt)
{
    os << dt.cardID << " " << dt.lastname << " " << dt.firstname << " " << dt.department << " " << dt.bac ;

    return os;
}
