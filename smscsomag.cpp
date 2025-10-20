#include "smscsomag.h"

int SMSCsomag::kiszamSMS(int SMSdb)
{
	return (SMSdb > ingyenSMS) ? (SMSdb - ingyenSMS) * getSMS() : 0;
}

void SMSCsomag::print(std::ostream& os) const
{
	os << "scs" << "\t" << nev << "\t" << percdij << "\t" << SMSdij << "\t" << ingyenSMS;
}


void SMSCsomag::printFelhasznalo(std::ostream &os) const {
    Csomag::printFelhasznalo(os);
    os << "\t" << "Ingyen kuldheto SMS-ek szama: " << ingyenSMS;
}


