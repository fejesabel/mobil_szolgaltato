#include "perccsomag.h"


double PercCsomag::kiszamPerc(double p)
{
	return (p > ingyenPerc) ? (p - ingyenPerc) * getPerc() : 0;
}

void PercCsomag::print(std::ostream& os) const
{
	os << "pcs" << "\t" << nev << "\t" << percdij << "\t" << SMSdij << "\t" << ingyenPerc;
}



void PercCsomag::printFelhasznalo(std::ostream &os) const {
    Csomag::printFelhasznalo(os);
    os << "\t" << "Ingyen lebeszelheto percek: " << ingyenPerc << " perc";
}

