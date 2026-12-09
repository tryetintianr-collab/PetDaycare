#ifndef PETDAYCARE_H_INCLUDED
#define PETDAYCARE_H_INCLUDED

#include <iostream>

using namespace std;

//parent
struct infotypeCage{
    int idCage
    string nama;
    int kapasitas;
    int maxKapasitas;
    string jenis;
};

typedef elmCage *adrCage;

struct elmCage{
    infotypeCage info;
    adrCage next;
    adrHewan nextHewan;
};

struct listCage{
    adrCage first;
    adrHewan hewan;
};

//child
typedef infotype infotypeHewan{
    int idHewan;
    string nama;
    int umur;
    string pemilik;
    int sisa_hari;
    string jenis_hewan;
}

typedef elmHewan *adrHewan;

struct elmHewan{
    infotypeHewan info;
    adrHewan next;
};

struct listHewan{
    adrHewan first;
};

//function parent
void createNewCageList(listCage &C);
adrCage addNewCage(infotypeCage info);
void insertNewCage(listCage &C, adrCage p);
adrCage findCage (listCage C, string id);
void deleteCage (listCage &C, string id);

#endif // PETDAYCARE_H_INCLUDED
