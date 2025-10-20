//
// Created by Ábel on 2024. 05. 18..
//

#ifndef MOBIL_SZOLGALTATO_CLION_MENUVEZERLES_H
#define MOBIL_SZOLGALTATO_CLION_MENUVEZERLES_H

#include "adatbazis.h"
#include "memtrace.h"

/// Ebbe a fájlba kerülnek a menüvezérlést segítõ globális függvényeimnek a deklarációja.



///Kiírja a konzolra a fõmenüt.
void fomenu_kiir();

/// Kiírja a csomagokhoz tartozó almenüpontokat a konzolra.
/// Bekéri a felhasználótól az általa kiválasztott almenüpont számát (1 és 4 közötti egész szám).
/// Elvégzi az adott menüpont alapján a megfelelõ funkciót a paraméterként kapott adatbázison.
/// @param adatb - az adatbazis referenciája
void almenu1(Adatbazis& adatb);

/// Kiírja az ügyfelekhez tartozó almenüpontokat a konzolra.
/// Bekéri a felhasználótól az általa kiválasztott almenüpont számát (1 és 4 közötti egész szám).
/// Elvégzi az adott menüpont alapján a megfelelõ funkciót a paraméterként kapott adatbázison.
/// @param adatb - az adatbazis referenciája
void almenu2(Adatbazis& adatb);





#endif //MOBIL_SZOLGALTATO_CLION_MENUVEZERLES_H
