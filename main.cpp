#define TESZTELES 0
#if TESZTELES == 1

#include "gtest_lite.h"
#include "csomag.h"
#include "perccsomag.h"
#include "smscsomag.h"
#include "ugyfel.h"
#include "tarolo.hpp"
#include <sstream>


int main() {
	std::cout << "Csomag teszt:" << std::endl;
	Csomag cs("Alap", 40, 20);
	TEST(Csomag, masolo konstruktor) {
		Csomag cs2 = cs;
		EXPECT_STREQ("Alap", cs2.getNev().c_str());
		EXPECT_EQ(40, cs2.getPerc());
		EXPECT_EQ(20, cs2.getSMS());
	}END

	TEST(Csomag, operator=) {
		Csomag cs2("MobiNet", 18, 50);
		cs = cs2;
		EXPECT_STREQ("MobiNet", cs.getNev().c_str());
		EXPECT_EQ(18, cs.getPerc());
		EXPECT_EQ(50, cs.getSMS());
	}END

	TEST(Csomag, kiszamFuggvenyek) {
		Ugyfel u("Boldog Ferenc", "Dolgozo utca 12.", "06201234567", &cs, 13, 43.7);
		EXPECT_EQ(786.6, cs.kiszamPerc(u.getPerc()));
		EXPECT_EQ(650, cs.kiszamSMS(u.getSMS()));
	}END

	TEST(Csomag, print) {
		std::stringstream kimenet;
		cs.print(kimenet);
		EXPECT_EQ(std::string("cs\tMobiNet\t18\t50"), kimenet.str());
	}END

	std::cout << std::endl << "SMSCsomag teszt:" << std::endl;
	SMSCsomag scs("SMSMax", 40, 20, 10);
	TEST(SMSCsomag, Masolo konstruktor) {
		SMSCsomag scs2 = scs;
		EXPECT_STREQ("SMSMax", scs2.getNev().c_str());
		EXPECT_EQ(40, scs2.getPerc());
		EXPECT_EQ(20, scs2.getSMS());
		EXPECT_EQ(10, scs2.getIngyenSMS());
	}END

	TEST(SMSCsomag, operator=) {
		SMSCsomag scs2("MobiNetSMS", 18, 50, 30);
		scs = scs2;
		EXPECT_STREQ("MobiNetSMS", scs.getNev().c_str());
		EXPECT_EQ(18, scs.getPerc());
		EXPECT_EQ(50, scs.getSMS());
		EXPECT_EQ(30, scs.getIngyenSMS());
	}END

	TEST(SMSCsomag, kiszamFuggvenyek) {
		Ugyfel u("Boldog Ferenc", "Dolgozo utca 12.", "06201234567", &scs, 13, 43.7);
		EXPECT_EQ(786.6, scs.kiszamPerc(u.getPerc()));
		EXPECT_EQ(0, scs.kiszamSMS(u.getSMS()));
		Ugyfel u2("Boldog Ferenc", "Dolgozo utca 12.", "06201234567", &scs, 37, 43.7);
		EXPECT_EQ(350, scs.kiszamSMS(u2.getSMS()));
	}END

	TEST(SMSCsomag, print) {
		std::stringstream kimenet;
		scs.print(kimenet);
		EXPECT_EQ(std::string("scs\tMobiNetSMS\t18\t50\t30"), kimenet.str());
	}END


	std::cout << std::endl << "PercCsomag teszt:" << std::endl;
	PercCsomag pcs("PercMax", 40, 20, 10);
	TEST(PercCsomag, Masolo konstruktor) {
		PercCsomag pcs2 = pcs;
		EXPECT_STREQ("PercMax", pcs2.getNev().c_str());
		EXPECT_EQ(40, pcs2.getPerc());
		EXPECT_EQ(20, pcs2.getSMS());
		EXPECT_EQ(10, pcs2.getIngyenPerc());
	}END

		TEST(PercCsomag, operator=) {
		PercCsomag pcs2("MobiNetPerc", 18, 50, 30);
		pcs = pcs2;
		EXPECT_STREQ("MobiNetPerc", pcs.getNev().c_str());
		EXPECT_EQ(18, pcs.getPerc());
		EXPECT_EQ(50, pcs.getSMS());
		EXPECT_EQ(30, pcs.getIngyenPerc());
	}END

	TEST(PercCsomag, kiszamFuggvenyek) {
		Ugyfel u("Boldog Ferenc", "Dolgozo utca 12.", "06201234567", &pcs, 13, 23.7);
		EXPECT_EQ(0, pcs.kiszamPerc(u.getPerc()));
		EXPECT_EQ(650, pcs.kiszamSMS(u.getSMS()));
		Ugyfel u2("Boldog Ferenc", "Dolgozo utca 12.", "06201234567", &pcs, 13, 40.5);
		EXPECT_EQ(189, pcs.kiszamPerc(u2.getPerc()));
	}END

	TEST(PercCsomag, print) {
		std::stringstream kimenet;
		pcs.print(kimenet);
		EXPECT_EQ(std::string("pcs\tMobiNetPerc\t18\t50\t30"), kimenet.str());
	}END

	std::cout << std::endl << "Ugyfel teszt:" << std::endl;
	Ugyfel u("Boldog Ferenc", "Dolgozo utca 12.", "06201234567", &pcs, 13, 23.7);
	TEST(Ugyfel, masolo konstruktor) {
		Ugyfel u2 = u;
		EXPECT_STREQ("Boldog Ferenc", u2.getNev().c_str());
		EXPECT_STREQ("Dolgozo utca 12.", u2.getCim().c_str());
		EXPECT_STREQ("06201234567", u2.getTelefon().c_str());
		EXPECT_EQ(13, u2.getSMS());
		EXPECT_EQ(23.7, u2.getPerc());
	}END

	TEST(Ugyfel, operator=) {
		Ugyfel u2("Lakatos Ferenc", "Szaloki ut 3.", "06301234567", &cs, 27, 129.1);
		u = u2;
		EXPECT_STREQ("Lakatos Ferenc", u.getNev().c_str());
		EXPECT_STREQ("Szaloki ut 3.", u.getCim().c_str());
		EXPECT_STREQ("06301234567", u.getTelefon().c_str());
		EXPECT_EQ(27, u.getSMS());
		EXPECT_EQ(129, u.getPerc());
	}END

	TEST(Ugyfel, havikoltseg) {
		EXPECT_EQ(3674, u.havikoltseg());
	}END

	TEST(Ugyfel, print) {
		std::stringstream kimenet;
		u.print(kimenet);
		EXPECT_EQ(std::string("Lakatos Ferenc\tSzaloki ut 3.\t06301234567\tMobiNet\t27\t129.1"), kimenet.str());
	}END


	std::cout << std::endl << "Tarolo teszt:" << std::endl;
	Ugyfel u1("Boldog Ferenc", "Dolgozo utca 12.", "06201234567", &pcs, 13, 23.7);
	Ugyfel u2("Lakatos Ferenc", "Szaloki ut 3.", "06301234567", &cs, 27, 129.1);
	Ugyfel u3("Vicc Elek", "Vidam ut 5.", "06305555566", &cs, 27, 129.1);
	Tarolo<Ugyfel> ugyfelek;
	TEST(Tarolo, push_back) {
		ugyfelek.push_back(u1);
		ugyfelek.push_back(u2);
		EXPECT_STREQ("06201234567", ugyfelek[0].getTelefon().c_str());
		EXPECT_STREQ("06301234567", ugyfelek[1].getTelefon().c_str());
		EXPECT_STREQ("Boldog Ferenc", ugyfelek[0].getNev().c_str());
		EXPECT_STREQ("Lakatos Ferenc", ugyfelek[1].getNev().c_str());
	}END

	TEST(Tarolo, remove_at) {
		ugyfelek.push_back(u3);
		ugyfelek.remove_at(1);
		EXPECT_STREQ("06201234567", ugyfelek[0].getTelefon().c_str());
		EXPECT_STREQ("Boldog Ferenc", ugyfelek[0].getNev().c_str());
		EXPECT_STREQ("06305555566", ugyfelek[1].getTelefon().c_str());
		EXPECT_STREQ("Vicc Elek", ugyfelek[1].getNev().c_str());
		EXPECT_EQ(2, ugyfelek.size());

		//Megn�zem, hogy t�rl�s ut�n j� helyre sz�rja be az �j elemet a pushback
		ugyfelek.push_back(u2);
		EXPECT_STREQ("06301234567", ugyfelek[2].getTelefon().c_str());
		EXPECT_STREQ("Lakatos Ferenc", ugyfelek[2].getNev().c_str());

	}END


	TEST(Tarolo, masolo konstruktor) {
		Tarolo<Ugyfel> ugyfelek1 = ugyfelek;
		EXPECT_STREQ("06301234567", ugyfelek1[2].getTelefon().c_str());
		EXPECT_STREQ("Lakatos Ferenc", ugyfelek1[2].getNev().c_str());
        Csomag* pack1 = new Csomag("Alap", 15, 25);
        Csomag* pack2 = new SMSCsomag("SMSMax", 27, 30, 20);
        Csomag* pack3 = new PercCsomag("MobiNet", 36, 17, 80.4);
        //Teszt Tarolo<Csomag*>-ra
        Tarolo<Csomag*> csomagok;
        csomagok.push_back(pack1);
        csomagok.push_back(pack2);
        csomagok.push_back(pack3);
        Tarolo<Csomag*> csomagok2 = csomagok;
        EXPECT_STREQ("SMSMax", csomagok2[1]->getNev().c_str());
        EXPECT_EQ(27, csomagok2[1]->getPerc());
    }END

	TEST(Tarolo, operator=) {
        Tarolo<Ugyfel> ugyfelek2;
		Ugyfel u4("B�natos B�la", "Szeplaki utca 12.", "06204444455", &pcs, 13, 23.7);
		Ugyfel u5("Sprint Elek", "Dolgozo utca 12.", "06207777744", &cs, 13, 23.7);
		ugyfelek2.push_back(u4);
		ugyfelek2.push_back(u5);
        ugyfelek = ugyfelek2;
        EXPECT_STREQ("B�natos B�la", ugyfelek[0].getNev().c_str());
        EXPECT_STREQ("06204444455", ugyfelek[0].getTelefon().c_str());
        EXPECT_STREQ("Sprint Elek", ugyfelek[1].getNev().c_str());
        EXPECT_STREQ("06207777744", ugyfelek[1].getTelefon().c_str());
        EXPECT_EQ(2, ugyfelek.size());
        // Teszt Tarolo<Csomag*>-ra
        Tarolo<Csomag*> packages1;
        Tarolo<Csomag*> packages2;
        Csomag* p1 = new Csomag("5G", 15, 25);
        Csomag* p2 = new SMSCsomag("MobiNet", 15, 34, 70);
        packages1.push_back(p1);
        packages2.push_back(p2);
        packages1 = packages2;
        EXPECT_STREQ("MobiNet", packages1[0]->getNev().c_str());
        EXPECT_EQ(15, packages1[0]->getPerc());

	}END


	return 0;
}

#else

#include <iostream>
#include "string.h"
#include "menuvezerles.h"
#include <fstream>



int main() {
	String menu;
    int menuszam;
    Adatbazis a;
    try{
        std::ifstream file("adatok.txt");
        a.deserialize(file);
        file.close();
    }
    catch(std::exception& ex){
        std::cout << "Nem sikerult megnyitni a fajlt";
        return 0;
    }
    catch(const char* ex){
        std::cout << "Hibas formatum a fajlban";
        return 0;
    }
	do {
		fomenu_kiir();
		std::cin >> menu;
        try{
            menuszam = std::stoi(menu.c_str());
        }
        catch(std::invalid_argument const& ex){
            std::cout << std::endl << "Hibas formatum" << std::endl;
            continue;

        }
        catch(std::out_of_range const& ex){
            std::cout << std::endl << "Hibas formatum" << std::endl;
            continue;
        }
		switch (menuszam) {
		case 1:
            almenu1(a);
			break;
		case 2:
            almenu2(a);
			break;
		case 3:
            try{
                std::ofstream file("adatok.txt");
                a.serialize(file);
                file.close();
            }
            catch(std::exception& ex){
                std::cout << "Nem sikerult megnyitni a fajlt, nem sikerult a kimentes";
                return 0;
            }
			break;
		default:
			std::cout << std::endl << "Rossz menuszamot adott meg" << std::endl;
			break;

		} 
	}
	while (menuszam != 3);
	return 0;

}
#endif
