#pragma once
#include "string.h"
#include "memtrace.h"

class Csomag
{
protected:
	String nev;
	int percdij;
	int SMSdij;
public:

    ///Csomag osztály paraméter nélküli konstruktora.
	Csomag() : nev(""), percdij(0), SMSdij(0) {}


	/// Csomag osztály 3 paraméteres konstruktora.
	Csomag(const String& nev, int perc, int SMS) : nev(nev), percdij(perc), SMSdij(SMS) {}


	/// Visszaadja a nev adattagot.
    String& getNev() { return nev; }


	/// Visszadja a percdij adattagot.
	int getPerc() const { return percdij; }

	/// Visszaadja az SMSdij adattagot.
	int getSMS() const { return SMSdij; }


	/// Kiszámítja a hónapban fizetendõ összeget a lebeszélt percekért egy paraméter alapján.
	///	@param p - az ügyfél által lebeszélt percek a hónapban
	/// @return a hónapban fizetendõ összeg
	virtual double kiszamPerc(double p);


	/// Kiszámítja a hónapban fizetendõ összeget az elküldött SMS-ekért egy paraméter alapján.
	/// @param SMSdb - az ügyfél által elküldött SMS-ek száma
	/// @return: a hónapban fizetendõ összeg
	virtual int kiszamSMS(int SMSdb);


	/// Kiírja a paraméterként kapott ostreamre a Csomag osztály adattagjait szóközzel elválasztva.
	/// @param os - ostream, amire ír a függvény
	virtual void print(std::ostream& os) const;

    /// Kiírja a parameterkent kapott ostreamre a Csomag osztály adattagjait a felhasznalo szamara.
    /// @param os - ostream, amire ír a függvény
    virtual void printFelhasznalo(std::ostream& os) const;

    /// A `clone` fuggveny felelos az aktualis objektum dinamikus masolatanak letrehozasaert.
    /// @return Csomag* - ez az ujonnan letrehozott masolatot tartalmazo pointer
    virtual Csomag* clone(){
        return new Csomag(nev, percdij, SMSdij);
    }


	/// Csomag osztály virtuális destruktora.
	virtual ~Csomag() {}

};

