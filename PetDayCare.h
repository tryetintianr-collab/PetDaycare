#ifndef PETDAYCARE_H_INCLUDED
#define PETDAYCARE_H_INCLUDED

#include <iostream>

using namespace std;

//child
struct pet{
    int idPet;
    string namaPet;
    int umur;
    string pemilik;
    int sisaHari;
    string jenisHewan;
};

typedef struct elmPet *adrPet;

struct elmPet{
    pet info;
    adrPet next;
};

//parent
struct cage{
    int idCage;
    string nama;
    int kapasitas;
    int maxKapasitas;
    string jenis;
};

typedef struct elmCage *adrCage;

struct elmCage{
    cage info;
    adrCage next;
    adrPet nextHewan;
};

struct listCage{
    adrCage first;
};

//function parent
void createList(listCage &L);
adrCage createParent(cage x);
void insertFirstParent(listCage &L, adrCage P);
void insertLastParent(listCage &L, adrCage P);
void deleteFirstParent(listCage &L, adrCage &P);
void deleteLastParent(listCage &L, adrCage &P);
void deleteAfterParent(adrCage Prec, adrCage &P);
bool deleteParent(listCage *L, int idCage);
adrCage findParent(listCage L, int idCage);
string jenisCage(string jenisHewan);

//findParentByJenis
adrCage findAvailCage(listCage L, string jenis); //nyari ada cage buat pet atau ga

int sisaTempat(adrCage P);
void printInfoParent(adrCage P);
void printParent(listCage L);

//Function PET (Child)
adrPet addPet(pet X);
void insertPet(adrCage C, adrPet P);
void removePet(adrCage C, int idPet);
adrPet findPet(adrCage C, int idPet);
void printInfoPet(adrPet P);
void printPet(listCage L);
bool findPetByName(listCage L, string namaPet);
string petToCage(string jenisHewan);

// buat beduaaa
void printAll(listCage L);
int printByPemilik(listCage L, string pemilik);
void lewatHari(listCage &L);
void dealokasiSemua(listCage &L);


#endif // PETDAYCARE_H_INCLUDED
