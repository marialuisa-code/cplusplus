#pragma once
#include <QList>
#include <QDebug>
#include "student.h"
#include "observer.h"

/**
 * @brief Promotion manage the list of students
 * @author Fabrice Jaillet
*/
class Promotion
{
private:
    QList<Student> students;

public:
    Promotion(QString filename);
    ~Promotion() { qDebug() << "[-] Promotion"; }

    void add(const Student&);
    void remove(const Student&);
    void remove(const QString &);

    Student find(QString) const;

    friend QDebug operator<<(QDebug os, const Promotion& dt);
};

QDebug operator<<(QDebug os, const Promotion& dt);

