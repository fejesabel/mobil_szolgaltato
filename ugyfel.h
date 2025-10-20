#pragma once
#include "csomag.h"
#include "memtrace.h"
class Ugyfel
{
	String nev;
	String cim;
	String telefonszam;
	Csomag* dijcsomag;
	int SMSdb;
	double perc;
	
public:
	/*
	* Ugyfel osztály paraméter nélkül hívható konstruktora.
	*/
	Ugyfel() : nev(""), cim(""), telefonszam(""), dijcsomag(), SMSdb(0), perc(0) {}

	/*
	* Ugyfel osztály több paraméteres konstruktora.
	*/
	Ugyfel(const String& nev, const String& cim, const String& tel, Csomag* csomag, int SMS = 0, double p = 0)
		: nev(nev), cim(cim), telefonszam(tel), dijcsomag(csomag), SMSdb(SMS), perc(p) {}

	/*
	* Ugyfel osztály másoló konstruktora.
	*/
	Ugyfel(const Ugyfel& u)
		: nev(u.nev), cim(u.cim), telefonszam(u.telefonszam), dijcsomag(u.dijcsomag), SMSdb(u.SMSdb), perc(u.perc) {}

	/*
	* "=" operátor túlterhelése az osztálynak.
	* Bemeneti argumentum: konstans referencia a jobb oldali Ugyfelre
	* Visszatérési érték: Ugyfel&, azért hogy láncolható legyen az operátor
	*/
	Ugyfel& operator=(const Ugyfel& rhs_u);


	/*
	* Visszadja a nev adattagot.
	*/
	String& getNev() { return nev; }
	
	/*
	* Visszadja a cim adattagot.
	*/
	String& getCim()  { return cim; }

	/*
	* Visszaadja a telefonszam adattagot.
	*/
	String& getTelefon()  { return telefonszam; }

	/*
	* Visszadja az SMSdb adattagot.
	*/
	int getSMS() const { return SMSdb; }

	/*
	* Visszaadja a perc adattagot.
	*/
	double getPerc() const { return perc; }

	/*
	* Visszaadja a dijcsomag adattagot.
	*/
	Csomag* getCsomag() const { return dijcsomag; }

	/// Megváltoztatja az Ugyfelhez tartozo csomagot
	/// Atallitja a dijcsomag pointert egy uj dijcsomagra
	/// @param newdijcsomag - az uj dijcsomagra mutato pointer
	void setCsomag(Csomag* newdijcsomag){
        dijcsomag = newdijcsomag;
    }


	/*
	* Kiírja a paraméterként kapott ostreamre az Ugyfel osztály adattagjait tabulatorral elválasztva.
	* Bemeneti argumentum: ostream, amire ír a függvény
	* Visszatérési érték: nincs
	*/
	void print(std::ostream& os) const;

    /*
	* Kiírja a paraméterként kapott ostreamre az Ugyfel osztály adattagjait a felhasznalo szamara.
	* Bemeneti argumentum: ostream, amire ír a függvény
	* Visszatérési érték: nincs
	*/
    void printFelhasznalo(std::ostream& os) const;


	/*
	* Kiszámítja és visszaadja az ügyfél által fizetendõ havi összeget mindennel együtt. Egészre kerítve adja vissza az összeget.
	* Visszatérési érték: a fizetendõ összeg egészre kerekítve
	*/
	int havikoltseg();



};

