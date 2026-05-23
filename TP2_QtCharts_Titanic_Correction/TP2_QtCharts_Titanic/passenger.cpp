#include "passenger.h"

Passenger::Passenger(const QString &id, int cl, int ag, int sx, int sv) :
    iden(id), classe(cl), age(ag), sex(sx), survived(sv)
{}

QDebug operator<< (QDebug qd, const Passenger& p) {
    qd << p.iden << ": Age " << p.age << " Classe " << p.classe
       << ": Sexe " << p.sex << " Survivant " << p.survived;
    return qd;
}
