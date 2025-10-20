#include "adatbazis.h"
#include "smscsomag.h"
#include "perccsomag.h"
#include <fstream>
#include "utils.h"



void Adatbazis::serialize(std::ostream& os) const
{
	if (os.fail()) {
		throw std::exception();
	}
	for (int i = 0; i < csomagok.size(); i++) {
		csomagok[i]->print(os);
		os << "\n";
		for (int j = 0; j < ugyfelek.size(); j++) {
			if (ugyfelek[j].getCsomag() == csomagok[i]) {
				ugyfelek[j].print(os);
				os << "\n";
			}
		}
		os << "------\n";

	}
	os << "!\n";
	for (int i = 0; i < ugyfelek.size(); i++) {
		if (ugyfelek[i].getCsomag() == nullptr) {
			ugyfelek[i].print(os);
			os << "\n";
		}
	}
    os << "\n";
}



void Adatbazis::deserialize(std::istream& is) {
    if (is.fail()) {
        throw std::exception();
        return;
    }
    int csomagidx = 0;
    String line = getLine(is, '\n');
    Tarolo<String> words = split(line, '\t');
    while(!(words[0] == String("!"))){
        if(words[0] == String("cs")){
            Csomag* cs = new Csomag(words[1], atoi(words[2].c_str()), atoi(words[3].c_str()));
            csomagok.push_back(cs);
        }
        else if(words[0] == String("pcs")){
            PercCsomag* pcs = new PercCsomag(words[1], atoi(words[2].c_str()), atoi(words[3].c_str()), atof(words[4].c_str()));
            csomagok.push_back(pcs);
        }
        else if(words[0] == String("scs")){
            SMSCsomag* scs = new SMSCsomag(words[1], atoi(words[2].c_str()), atoi(words[3].c_str()), atoi(words[4].c_str()));
            csomagok.push_back(scs);
        }
        else {
            throw "Hiba a fajlban";
        }
        line = getLine(is, '\n');
        words = split(line, '\t');
        while (!(words[0] == String("------"))) {
            Ugyfel u = Ugyfel(words[0], words[1], words[2], csomagok[csomagidx], atoi(words[4].c_str()),atof(words[5].c_str()));
            ugyfelek.push_back(u);
            line = getLine(is, '\n');
            words = split(line, '\t');
        }
        csomagidx++;
        line = getLine(is, '\n');
        words = split(line, '\t');
    }
    line = getLine(is, '\n');
    words = split(line, '\t');
    while(!(words[0] == String(""))){
        Ugyfel u_csomagtalan = Ugyfel(words[0], words[1], words[2], nullptr, atoi(words[4].c_str()),atof(words[5].c_str()));
        ugyfelek.push_back(u_csomagtalan);
        line = getLine(is, '\n');
        words = split(line, '\t');
    }
}
