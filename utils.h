
#include "tarolo.hpp"
#include <iostream>

#ifndef MOBIL_SZOLGALTATO_CLION_UTILS_H
#define MOBIL_SZOLGALTATO_CLION_UTILS_H
/// Ide tartoznak azok a globalis fuggvenyeim, amelyek valamelyik funkcionak az altevekenysegeiben segítenek.
/// Segedfuggvenyek


/// Segedfuggveny az adatok beolvasásához a konzolról.
/// Beolvassa és visszaadja egy Stringben a felhasználó által beírt szöveget EOF-ig
/// @param is - referencia az istream-re
/// @param end - a karakter, ameddig a fuggveny olvas
/// @return String, amiben a felhasználó által megadott sor van
String getLine(std::istream& is, char end);

/// Segedfuggveny az adatok beolvasásához a konzolról.
/// Szetvagja a parameterkent kapott stringet a parameterkent kapott karakter menten
/// String Taroloban adja vissza a szetvagassal kapott stringeket
/// @param characters - a szetvagando String referenciaja
/// @param c - a karakter, ami menten splitel a fuggveny
/// @return String Tarolo, amiben a szetvagott stringek vannak
Tarolo<String> split(String& characters, char c);



#endif //MOBIL_SZOLGALTATO_CLION_UTILS_H
