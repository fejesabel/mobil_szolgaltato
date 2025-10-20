#pragma once
#include "tarolo.hpp"
#include "ugyfel.h"
#include "csomag.h"

struct Adatbazis
{
	Tarolo<Ugyfel> ugyfelek;
	Tarolo<Csomag*> csomagok;

    /// Fajlba irja az ugyfelek es csomagok tarolojanak adatait azert,
    /// hogy a serialize fuggveny vissza tudja olvasni az adatok, így ujra inditas soran nem vesznek el az adatok
    /// @param fajlnev - annak a fajlnak a neve, amibe kiir a fuggveny
	void serialize(std::ostream& os) const;

    /// Beolvassa az adatbazis ugyfelek es csomagok tarolojaba az adatokat
    /// @param fajlnev - annak a fajlnak a neve, amibol a fuggveny beolvas
	void deserialize(std::istream& is);

};


