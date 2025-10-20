#include "ugyfel.h"
#include <cmath>

Ugyfel& Ugyfel::operator=(const Ugyfel& rhs_u)
{
    if (this != &rhs_u) {
        nev = rhs_u.nev;
        cim = rhs_u.cim;
        telefonszam = rhs_u.telefonszam;
        SMSdb = rhs_u.SMSdb;
        perc = rhs_u.perc;
        dijcsomag = rhs_u.dijcsomag;

    }
    return *this;
}

void Ugyfel::print(std::ostream& os) const
{
    if(dijcsomag != nullptr){
        os << nev << "\t" << cim << "\t" << telefonszam << "\t" << dijcsomag->getNev() << "\t" << SMSdb << "\t" << perc;
    }
    else{
        os << nev << "\t" << cim << "\t" << telefonszam << "\t" << "nullptr" << "\t" << SMSdb << "\t" << perc;
    }

}

void Ugyfel::printFelhasznalo(std::ostream &os) const {
    if(dijcsomag != nullptr){
        os << "Nev: " << nev << "\t" << "Cim: " << cim << "\t" << "Telefonszam: " << telefonszam << "\t"
        << "Dijcsomag: " << dijcsomag->getNev() << "\t" << "A honapban kuldott SMS-ek szama: "<< SMSdb << "\t" << "A honapban lebeszelt percek szama: " << perc;
    }
    else{
        os << "Nev: " << nev << "\t" << "Cim: " << cim << "\t" << "Telefonszam: " << telefonszam << "\t"
           << "Dijcsomag: nincs" << "\t" << "A honapban kuldott SMS-ek szama: "<< SMSdb << "\t" << "A honapban lebeszelt percek szama: " << perc;
    }

}


int Ugyfel::havikoltseg()
{
    if(dijcsomag != nullptr){
        return std::round(dijcsomag->kiszamPerc(perc) + dijcsomag->kiszamSMS(SMSdb));
    }
    else{
       return -1;
    }
}

