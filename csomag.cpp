#include "csomag.h"


double Csomag::kiszamPerc(double p)
{
	return p * percdij;
}

int Csomag::kiszamSMS(int SMSdb)
{
	return SMSdb * SMSdij;
}

void Csomag::print(std::ostream& os) const
{
	os << "cs" << "\t" << nev << "\t" << percdij << "\t" << SMSdij;
}

void Csomag::printFelhasznalo(std::ostream &os) const {
    os << "Nev: " << nev << "\t" << "Percdij: " << percdij  << " Ft" << "\t" << "SMSdij: " << SMSdij << " Ft";
}
