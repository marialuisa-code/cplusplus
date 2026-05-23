#include <QFile>
#include <QTextStream>
#include <QDebug>
#include "data.h"

void Data::readList(const QString &filename)
{
    QFile myfile (filename);
    if (myfile.open(QIODevice::ReadOnly | QFile::Text))
    {
        QTextStream in(&myfile);
        in.readLine();
        in.readLine();
        in.readLine();
        in.readLine();
        in.readLine();

        QString id;
        int cl, ag, sx, sv;
        while (!in.atEnd())
        {
            in >> id;
            in >> cl;
            in >> ag;
            in >> sx;
            in >> sv;
            passengers.append(Passenger(id, cl, ag, sx, sv));
            qWarning() << passengers.last();
        }
        myfile.close();
    }

    else {
        qCritical() << "Unable to open file" << filename << ": error"
                    << myfile.error() << "," << myfile.errorString();
        qFatal("Exiting...");
    }
}
