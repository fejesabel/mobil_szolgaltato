
#include "menuvezerles.h"
#include "adatbazis.h"
#include "utils.h"
#include "smscsomag.h"
#include "perccsomag.h"

void fomenu_kiir() {
    std::cout << std::endl << "1. Dijcsomagok kezelese" << std::endl
              << "2. Ugyfelek kezelese" << std::endl
              << "3. Mentes es kilepes" << std::endl;
    std::cout << std::endl << "Adjon meg egy menupontot: ";

}


void almenu1(Adatbazis& adatb) {
    int menuszam;
    String menu;
    std::cout << std::endl << "1. Dijcsomag hozzaadasa" << std::endl
              << "2. Dijcsomag torlese" << std::endl
              << "3. Dijcsomag listazasa" << std::endl
              << "4. Vissza a fomenure" << std::endl;
    std::cout << std::endl << "Adjon meg egy almenupontot: ";
    std::cin >> menu;
    try{
        menuszam = std::stoi(menu.c_str());
    }
    catch(std::invalid_argument const& ex){
        std::cout << std::endl << "Hibas formatum" << std::endl;
        return;

    }
    catch(std::out_of_range const& ex){
        std::cout << std::endl << "Hibas formatum" << std::endl;
        return;
    }
    switch (menuszam) {
        case 1: {
            std::cout << std::endl << "Adja meg a felvenni kivant csomag fajtajat (alap vagy sms vagy perc): ";
            String fajta;
            std::cin >> fajta;
            if (fajta == String("alap")) {
                String nev, SMS, p;
                std::cout << std::endl << "Adja meg a felvenni kivant csomag tulajdonsagait:" << std::endl << "Nev: ";
                std::cin.get(); // Azert kell, hogy a '\n'-t ne olvassa bele a nev-be a getLine
                nev = getLine(std::cin, '\n');
                std::cout << std::endl << "Perc-dij: ";
                std::cin >> p;
                int perc, SMSdij;
               try{
                   perc= std::stoi(p.c_str());
                   if(perc < 0){
                       throw std::invalid_argument("Negativ ertek");
                   }
               }
               catch(std::invalid_argument const& ex){
                   std::cout << std::endl << "Hibas formatum" << std::endl;
                   return;
               }
               catch(std::out_of_range const& ex){
                   std::cout << std::endl << "Hibas formatum" << std::endl;
                   return;
               }
                std::cout << std::endl << "SMS-dij: ";
               std::cin >> SMS;
                try{
                    SMSdij= std::stoi(SMS.c_str());
                    if(SMSdij < 0){
                        throw std::invalid_argument("Negativ ertek");
                    }
                }
                catch(std::invalid_argument const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                catch(std::out_of_range const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                bool bennevan = false;
                for (int i = 0; i < adatb.csomagok.size(); ++i) {
                    if(adatb.csomagok[i]->getNev() == nev) { // Nem lehet ket ugyanolyan nevu Csomag az adatbazisban
                        bennevan = true;
                        break;
                    }
                }
                if(bennevan){
                    std::cout << "Mar van felveve ilyen csomag";
                }
                else {
                    Csomag* cs = new Csomag(nev, perc, SMSdij);
                    adatb.csomagok.push_back(cs);
                }
            }
            else if (fajta == String("sms")) {
                std::cout << std::endl
                          << "Adja meg a felvenni kivant csomag tulajdonsagait:" << std::endl << "Nev: ";
                String nev, p, SMS, iSMS;
                int percdij, SMSdij, iSMSdb;
                std::cin.get(); // Azert kell, hogy a '\n'-t ne olvassa bele a nev-be a getLine
                nev = getLine(std::cin, '\n');
                std::cout << std::endl << "Perc-dij: ";
                std::cin >> p;
                try{
                    percdij = std::stoi(p.c_str());
                    if(percdij < 0){
                        throw std::invalid_argument("Negativ ertek");
                    }
                }
                catch(std::invalid_argument const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                catch(std::out_of_range const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                std::cout << std::endl << "SMS-dij: ";
                std::cin >> SMS;
                try{
                    SMSdij = std::stoi(SMS.c_str());
                    if(SMSdij < 0){
                        throw std::invalid_argument("Negativ ertek");
                    }
                }
                catch(std::invalid_argument const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                catch(std::out_of_range const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                std::cout << std::endl << "Ingyen SMS db: ";
                std::cin >> iSMS;
                try{
                    iSMSdb = std::stoi(iSMS.c_str());
                    if(iSMSdb < 0){
                        throw std::invalid_argument("Negativ ertek");
                    }
                }
                catch(std::invalid_argument const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                catch(std::out_of_range const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                bool bennevan = false;
                for (int i = 0; i < adatb.csomagok.size(); ++i) {
                    if(adatb.csomagok[i]->getNev() == nev) { // Nem lehet ket ugyanolyan nevu Csomag az adatbazisban
                        bennevan = true;
                        break;
                    }
                }
                if(bennevan){
                    std::cout << "Mar van felveve ilyen csomag";
                }
                else {
                    Csomag* scs =  new SMSCsomag(nev, percdij, SMSdij, iSMSdb);
                    adatb.csomagok.push_back(scs);
                }

            } else if (fajta == String("perc")) {
                std::cout << std::endl
                          << "Adja meg a felvenni kivant csomag tulajdonsagait:" << std::endl << "Nev: ";
                String nev, p, SMS, iP;
                int percdij, SMSdij;
                double iPerc;
                std::cin.get(); // Azert kell, hogy a '\n'-t ne olvassa bele a nev-be a getLine
                nev = getLine(std::cin, '\n');
                std::cout << std::endl << "Perc-dij: ";
                std::cin >> p;
                try{
                    percdij = std::stoi(p.c_str());
                    if(percdij < 0){
                        throw std::invalid_argument("Negativ ertek");
                    }
                }
                catch(std::invalid_argument const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                catch(std::out_of_range const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                std::cout << std::endl << "SMS-dij: ";
                std::cin >> SMS;
                try{
                    SMSdij = std::stoi(SMS.c_str());
                    if(SMSdij < 0){
                        throw std::invalid_argument("Negativ ertek");
                    }
                }
                catch(std::invalid_argument const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                catch(std::out_of_range const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                std::cout << std::endl << "Ingyen lebeszelheto percek: ";
                std::cin >> iP;
                try{
                    iPerc = std::stod(iP.c_str());
                    if(iPerc < 0){
                        throw std::invalid_argument("Negativ ertek");
                    }
                }
                catch(std::invalid_argument const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                catch(std::out_of_range const& ex){
                    std::cout << std::endl << "Hibas formatum" << std::endl;
                    return;
                }
                bool bennevan = false;
                for (int i = 0; i < adatb.csomagok.size(); ++i) {
                    if(adatb.csomagok[i]->getNev() == nev) { // Nem lehet ket ugyanolyan nevu Csomag az adatbazisban
                        bennevan = true;
                        break;
                    }
                }
                if(bennevan){
                    std::cout << "Mar van felveve ilyen csomag";
                }
                else {
                    Csomag* pcs = new PercCsomag(nev, percdij, SMSdij, iPerc);
                    adatb.csomagok.push_back(pcs);
                }
            }
            else {
                std::cout << std::endl << "Nincs ilyen fajta csomag" << std::endl;
            }
        }
        break;

        case 2: {
            std::cout << std::endl << "Adja meg a torolni kivant csomag nevet: ";
            String nev;
            std::cin.get();
            nev = getLine(std::cin, '\n');
            int i;
            for(i = 0; i < adatb.csomagok.size(); i++){
                if(adatb.csomagok[i]->getNev() == nev){
                    break;
                }
            }
            try{
                for (int j = 0; j < adatb.ugyfelek.size(); j++) {
                    if(adatb.ugyfelek[j].getCsomag() == adatb.csomagok[i]){
                        adatb.ugyfelek[j].setCsomag(nullptr);
                    }
                }
                adatb.csomagok.remove_at(i);
            }
            catch(std::out_of_range& ex){
                std::cout << std::endl << "Nem sikerult a torles, nincs ilyen csomag az adatbazisban" << std::endl;
                return;
            }
            std::cout << std::endl << "Sikeres torles" << std::endl;

        }

        break;

        case 3:
            if(adatb.csomagok.size() == 0){
                std::cout << std::endl << "Nincs meg felveve csomag az adatbazisba" << std::endl;
            }
            else{
                for (int i = 0; i < adatb.csomagok.size(); ++i) {
                   adatb.csomagok[i]->printFelhasznalo(std::cout);
                   std::cout << std::endl;
                }
            }
            break;

        case 4:
        break;

        default:
            std::cout << std::endl << "Rossz menuszamot adott meg" << std::endl;
            break;
    }
}

void almenu2(Adatbazis& adatb){
    int menuszam;
    String menu;
    std::cout << std::endl << "1. Ugyfel hozzaadasa" << std::endl
              << "2. Ugyfel torlese" << std::endl
              << "3. Ugyfel dijcsomagjanak megvaltoztatasa" << std::endl
              << "4. Adott ugyfel listazasa (a havi fizetendo oszeggel egyutt)" << std::endl
              << "5. Osszes ugyfel listazasa (a havi fizetendo oszeggel egyutt)"  << std::endl
              << "6. Vissza a fomenure"  << std::endl
              << std::endl << "Adjon meg egy almenupontot: ";
    std::cin >> menu;
    try{
        menuszam = std::stoi(menu.c_str());
    }
    catch(std::invalid_argument const& ex){
        std::cout << std::endl << "Hibas formatum" << std::endl;
        return;
    }
    catch(std::out_of_range const& ex){
        std::cout << std::endl << "Hibas formatum" << std::endl;
        return;
    }
    switch (menuszam) {
        case 1:{
            std::cout << std::endl << "Adja meg a felvenni kivant ugyfel adatait: (nev, cim, telefonszam, dijcsomagnev, kuldott SMSdb, lebeszelt percek): "
                        << std::endl << "Nev: ";
            String nev, cim, telefonszam, dijcsomagnev, SMS, p;
            int SMSdb;
            double perc;
            std::cin.get();
            nev = getLine(std::cin,'\n');
            std::cout << std::endl << "Cim: ";
            cim = getLine(std::cin,'\n');
            std::cout << std::endl << "Telefonszam: ";
            std::cin >> telefonszam;
            std::cout << std::endl << "Dijcsomag neve: ";
            std::cin.get();
            dijcsomagnev = getLine(std::cin,'\n');
            std::cout << std::endl << "Honapban kuldott SMS darabszama: ";
            std::cin >> SMS;
            try{
                SMSdb = std::stoi(SMS.c_str());
                if(SMSdb < 0){
                    throw std::invalid_argument("Negativ ertek");
                }
            }
            catch(std::invalid_argument const& ex){
                std::cout << std::endl << "Hibas formatum" << std::endl;
                return;
            }
            catch(std::out_of_range const& ex){
                std::cout << std::endl << "Hibas formatum" << std::endl;
                return;
            }
            std::cout << std::endl << "Honapban lebeszelt percek: ";
            std::cin >> p;
            try{
                perc = std::stod(p.c_str());
                if(perc < 0){
                    throw std::invalid_argument("Negativ ertek");
                }
            }
            catch(std::invalid_argument const& ex){
                std::cout << std::endl << "Hibas formatum" << std::endl;
                return;
            }
            catch(std::out_of_range const& ex){
                std::cout << std::endl << "Hibas formatum" << std::endl;
                return;
            }
            int i;

            for (i = 0; i < adatb.csomagok.size(); i++) {
                if(adatb.csomagok[i]->getNev() == dijcsomagnev){
                    break;
                }
            }
            try{
                adatb.csomagok[i];
            }
            catch(std::out_of_range& ex){
                std::cout << std::endl << "Nincs ilyen csomag az adatbazisban, amit az ugyfelhez rendelt" << std::endl;
                return;
            }
            Ugyfel u(nev, cim, telefonszam, adatb.csomagok[i], SMSdb, perc);
            bool bennevan = false;
            for (int j = 0; j < adatb.ugyfelek.size(); ++j) {
                if(adatb.ugyfelek[j].getTelefon() == u.getTelefon()){
                    bennevan = true;
                    break;
                }
            }
            if(bennevan){
                std::cout << "Mar van felveve ilyen ugyfel";
            }
            else{
                adatb.ugyfelek.push_back(u);
            }
        }
        break;
        case 2: {
            std::cout << "Adja meg a torolni kivant ugyfel telefonszamat: ";
            String telefonszam;
            std::cin >> telefonszam;
            bool torolve = false;
            for (int i = 0; i < adatb.ugyfelek.size(); i++) {
                if (adatb.ugyfelek[i].getTelefon() == telefonszam) {
                    adatb.ugyfelek.remove_at(i);
                    torolve = true;
                    break;
                }
            }
            if (torolve) {
                std::cout << std::endl << "Sikeres torles" << std::endl;
            } else {
                std::cout << std::endl << "Nem sikerult a torles, nincs ilyen ugyfel az adatbazisban" << std::endl;
            }
        }
            break;
        case 3: {
            std::cout << "Adja meg az ugyfel telefonszamat: ";
            String telefonszam, dijcsomagnev;
            std::cin >> telefonszam;
            std::cout <<"Adja meg az ugyfel uj csomagjanak a nevet: ";
            std::cin.get();
            dijcsomagnev = getLine(std::cin,'\n');
            int i;
            for (i = 0; i < adatb.csomagok.size(); i++) {
                if(adatb.csomagok[i]->getNev() == dijcsomagnev){
                    break;
                }
            }
            try{
                adatb.csomagok[i];
            }
            catch(std::out_of_range& ex){
                std::cout << std::endl << "Nincs ilyen csomag az adatbazisban, amit az ugyfelhez rendelt" << std::endl;
                return;
            }
            int j;
            for (j = 0; j < adatb.ugyfelek.size(); j++) {
                if(adatb.ugyfelek[j].getTelefon() == telefonszam){
                    adatb.ugyfelek[j].setCsomag(adatb.csomagok[i]);
                    break;
                }
            }
            try{
                adatb.ugyfelek[j];
            }
            catch(std::out_of_range& ex){
                std::cout << std::endl << "Nincs ilyen ugyfel az adatbazisban" << std::endl;
                return;
            }

        }
            break;
        case 4:{
            std::cout << "Adja meg az ugyfel telefonszamat: ";
            String telefonszam, dijcsomagnev;
            std::cin >> telefonszam;
            for (int i = 0; i < adatb.ugyfelek.size(); ++i) {
                if(adatb.ugyfelek[i].getTelefon() == telefonszam){
                    adatb.ugyfelek[i].printFelhasznalo(std::cout);
                    if(adatb.ugyfelek[i].havikoltseg() != -1){
                        std::cout << "\tHavikoltseg: " << adatb.ugyfelek[i].havikoltseg() << "Ft" << std::endl;
                    }
                    else{
                        std::cout << "\tHavikoltseg: Nincs az ugyfelhez csomag hozzaadva" << std::endl;
                    }
                    break;
                }
            }
        }
            break;
        case 5:
            if(adatb.ugyfelek.size() == 0){
                std::cout << std::endl << "Nincs meg felveve ugyfel az adatbazisba" << std::endl;
            }
            else{
                for (int i = 0; i < adatb.ugyfelek.size(); ++i) {
                    adatb.ugyfelek[i].printFelhasznalo(std::cout);
                    if(adatb.ugyfelek[i].havikoltseg() != -1){
                        std::cout << "\tHavikoltseg: " <<  adatb.ugyfelek[i].havikoltseg() << " Ft" << std::endl;
                    }
                    else{
                        std::cout << "\tHavikoltseg: Nincs az ugyfelhez csomag hozzaadva" << std::endl;
                    }
                    std::cout << std::endl << std::endl << std::endl;
                }
            }
            break;
        case 6:
            break;
        default:
            std::cout << std::endl << "Rossz menuszamot adott meg" << std::endl;
            break;
    }
}

