#pragma once
#include <iostream>
#include "csomag.h"
#include "memtrace.h"

template<typename T>
class Tarolo {
	T* adat;
	int meret;
public:
    /*
     * Tarolo osztály default konstruktora.
    */
    Tarolo() : adat(nullptr), meret(0) {}

	/*
	* Tarolo osztály egyparaméteres konstruktora.
	*/
	Tarolo(int meret) : meret(meret) {
		adat = new T[meret];
	}

	/*
	* Tarolo osztály másoló konstruktora.
	*/
    Tarolo(const Tarolo& lista) {
		adat = new T[lista.meret];
		meret = lista.meret;
		for (int i = 0; i < meret; i++)
		{
			adat[i] = lista.adat[i];
		}
	}

	/*
	* Visszadja a Tarolo meretét.
	*/
	int size() const { return meret; }

	/*
	* "=" operátor túlterhelése az osztálynak.
	* Bemeneti argumentum: konstans referencia a jobb oldali Tarolora
	* Visszatérési érték: Tarolo&, azért hogy láncolható legyen az operátor
	*/
	Tarolo& operator=(const Tarolo& rhs_t) {
		if (this != &rhs_t) {
			meret = rhs_t.meret;
			delete[] adat;
            adat = new T[meret];
			for (int i = 0; i < meret; i++) {
				adat[i] = rhs_t.adat[i];
			}
		}
		return *this;
	}

	/*
	* "[]" operátor túlterhelése.
	* Bemeneti argumentum: a keresett elem indexe
	* Visszatérési értek: a keresett elem referenciája
	*/
	T& operator[](int idx) const {
		if (idx < 0 || idx >= meret) {
			throw std::out_of_range("Tulindexeles");
		}
		return adat[idx];
	}

	/*
	* Beszúr a Tarolo végére egy új elemet.
	* Bemeneti argumentum: a beszúrandó érték referenciája
	* Visszatérési érték: nincs
	*/
	void push_back(const T& uj_ertek) {
		T* ujadat = new T[meret + 1];
		for (int i = 0; i < meret; i++)
		{
			ujadat[i] = adat[i];
		}
		ujadat[meret++] = uj_ertek;
		delete[] adat;
		adat = ujadat;
	}




	/*
	* Kitöröl egy adott indexû elemet a Taroloból.
	* Bemeneti argumentum: a törölni kívánt elem indexe
	* Visszatérési érték: nincs
	*/
	void remove_at(int idx) {
		if (idx < 0 || idx >= meret) {
			throw std::out_of_range("Tulindexeles");
		}
		T* ujadat = new T[meret - 1];
		int i = 0;
		int newidx = 0;
		for (i = 0; i < idx; i++)
		{
			ujadat[newidx++] = adat[i];
		}
		for (i = idx + 1; i < meret; i++) {
			ujadat[newidx++] = adat[i];
		}
		meret--;
		delete[] adat;
		adat = ujadat;
	}


	/*
	* Tarolo osztály destruktora.
	*/
	~Tarolo() {
		delete[] adat;
	}

};


template<>
class Tarolo<Csomag*>{
    Csomag** adat;
    int meret;

    /// Felszabaditja a dinamikusan tarolt teruletet
    void felszabadit(){
        for (int i = 0; i < meret; ++i) {
            delete adat[i];
        }
        delete[] adat;
    }
public:
    /*
    * Tarolo osztály default konstruktora.
   */
    Tarolo() : adat(nullptr), meret(0) {}

    /*
    * Tarolo osztály egyparaméteres konstruktora.
    */
    Tarolo(int meret) : meret(meret) {
        adat = new Csomag*[meret];
    }

    /*
    * Tarolo osztály másoló konstruktora.
    */
    Tarolo(const Tarolo<Csomag *> &lista) {
        adat = new Csomag*[lista.meret];
        meret = lista.meret;
        for (int i = 0; i < meret; ++i) {
            adat[i] = lista.adat[i]->clone(); // Deep copy
        }
    }

    /*
    * Visszadja a Tarolo meretét.
    */
    int size() const { return meret; }

    /*
    * "=" operátor túlterhelése az osztálynak.
    * Bemeneti argumentum: konstans referencia a jobb oldali Tarolora
    * Visszatérési érték: Tarolo&, azért hogy láncolható legyen az operátor
    */
    Tarolo<Csomag*>& operator=(const Tarolo<Csomag*>& rhs_t) {
        if (this != &rhs_t) {
            Csomag** newdata = new Csomag*[rhs_t.meret];
            for (int i = 0; i < rhs_t.meret; ++i) {
                newdata[i] = rhs_t.adat[i]->clone(); // Deep copy
            }
            felszabadit();
            adat = newdata;
            meret = rhs_t.meret;
        }
        return *this;
    }


    /*
    * "[]" operátor túlterhelése.
    * Bemeneti argumentum: a keresett elem indexe
    * Visszatérési értek: a keresett elem referenciája
    */
    Csomag* operator[](int idx) const {
        if (idx < 0 || idx >= meret) {
            throw std::out_of_range("Tulindexeles");
        }
        return adat[idx];
    }

    /*
    * Beszúr a Tarolo végére egy új elemet.
    * Bemeneti argumentum: a beszúrandó érték referenciája
    * Visszatérési érték: nincs
    */
    void push_back(Csomag* uj_ertek) {
        Csomag** ujadat = new Csomag*[meret + 1];
        for (int i = 0; i < meret; i++)
        {
            ujadat[i] = adat[i]->clone();
        }
        ujadat[meret] = uj_ertek;
        felszabadit();
        adat = ujadat;
        meret++;
    }



    /*
    * Kitöröl egy adott indexû elemet a Taroloból.
    * Bemeneti argumentum: a törölni kívánt elem indexe
    * Visszatérési érték: nincs
    */
    void remove_at(int idx) {
        if (idx < 0 || idx >= meret) {
            throw std::out_of_range("Tulindexeles");
        }
        Csomag** ujadat = new Csomag*[meret - 1];
        int i;
        int newidx = 0;
        for (i = 0; i < idx; i++)
        {
            ujadat[newidx++] = adat[i]->clone();
        }
        for (i = idx + 1; i < meret; i++) {
            ujadat[newidx++] = adat[i]->clone();
        }
        felszabadit();
        adat = ujadat;
        meret--;

    }


    /*
    * Tarolo osztály destruktora.
    */
    ~Tarolo() {
        felszabadit();
    }

};
