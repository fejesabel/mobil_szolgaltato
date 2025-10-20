#pragma once
#include "csomag.h"
#include "memtrace.h"
class PercCsomag : public Csomag
{
	double ingyenPerc;
public:
	/*
	* Paraméter nélkül hívható konstruktor.
	*/
	PercCsomag() :Csomag(), ingyenPerc(0) {}

	/*
	* Több paraméteres konstruktor.
	*/
	PercCsomag(const String& nev, int perc, int SMS, double iPerc) : Csomag(nev, perc, SMS), ingyenPerc(iPerc) {}

	/*
	* Visszaadja az ingyenPerc adattagot.
	*/
	double getIngyenPerc() const { return ingyenPerc; }

	/*
	* Kiszámítja a hónapban fizetendõ összeget a lebeszélt percekért egy paraméter alapján.
	* Bemeneti argumentum:
	*		p: az ügyfél által lebeszélt percek a hónapban
	* Visszatérési érték: a hónapban fizetendõ összeg
	*/
	double kiszamPerc(double p) override;

	/*
	* Kiírja a paraméterként kapott ostreamre a PercCsomag osztály adattagjait tabulatorral elválasztva.
	* Bemeneti argumentum: ostream, amire ír a függvény
	* Visszatérési érték: nincs
	*/
	void print(std::ostream& os) const override;

    /*
	* Kiírja a paraméterként kapott ostreamre a PercCsomag osztály adattagjait a felhasznalo szamara.
	* Bemeneti argumentum: ostream, amire ír a függvény
	* Visszatérési érték: nincs
	*/
    void printFelhasznalo(std::ostream& os) const override;

    /// A `clone` fuggveny felelos az aktualis objektum dinamikus masolatának letrehozasaert.
    /// @return PercCsomag* - ez az ujonnan letrehozott masolatot tartalmazo pointer
    PercCsomag* clone() override{
        return new PercCsomag(nev, percdij, SMSdij, ingyenPerc);
    }



	/*
	* PercCsomag osztály destruktora.
	*/
	~PercCsomag() override {}

};

