#pragma once
#include "csomag.h"
#include "memtrace.h"
class SMSCsomag : public Csomag
{
	int ingyenSMS;
public:
	/*
	* Param�ter n�lk�l h�vhat� konstruktor.
	*/
	SMSCsomag() : Csomag(), ingyenSMS(0) {}

	/*
	* T�bb param�teres konstruktor.
	*/
	SMSCsomag(const String& nev, int perc, int SMS, int iSMS) : Csomag(nev, perc, SMS), ingyenSMS(iSMS) {}


	/*
	* Visszaadja az ingyenSMS adattagot.
	*/
	int getIngyenSMS() const { return ingyenSMS; }

	/*
	* Kisz�m�tja a h�napban fizetend� �sszeget az elk�ld�tt SMS-ek�rt egy param�ter alapj�n.
	* Bemeneti argumentum:
	*		SMSdb: az �gyf�l �ltal elk�ld�tt SMS-ek sz�ma
	* Visszat�r�si �rt�k: a h�napban fizetend� �sszeg
	*/
	int kiszamSMS(int SMSdb) override;

	/*
	* Ki�rja a param�terk�nt kapott ostreamre az SMScsomag oszt�ly adattagjait tabulatorral elv�lasztva.
	* Bemeneti argumentum: ostream, amire �r a f�ggv�ny
	* Visszat�r�si �rt�k: nincs
	*/
	void print(std::ostream& os) const override;

    /*
   * Ki�rja a param�terk�nt kapott ostreamre az SMSCsomag oszt�ly adattagjait a felhasznalo szamara.
   * Bemeneti argumentum: ostream, amire �r a f�ggv�ny
   * Visszat�r�si �rt�k: nincs
   */
    void printFelhasznalo(std::ostream& os) const override;

    /// A `clone` fuggveny felelos az aktualis objektum dinamikus masolatának letrehozasaert.
    /// @return SMSCsomag* - ez az ujonnan letrehozott masolatot tartalmazo pointer
    SMSCsomag* clone() override{
        return new SMSCsomag(nev, percdij, SMSdij, ingyenSMS);
    }


	/*
	* SMSCsomag oszt�ly destruktora.
	*/
	~SMSCsomag() override {}
};

