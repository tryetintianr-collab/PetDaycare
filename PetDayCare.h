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
    string nomorPemilik;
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
    int jumlahPet;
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
adrCage addCage(cage x);
void insertFirstCage(listCage &L, adrCage P);
void insertLastCage(listCage &L, adrCage P);
void deleteFirstCage(listCage &L, adrCage &P);
void deleteLastCage(listCage &L, adrCage &P);
void deleteAfterCage(adrCage Prec, adrCage &P);
bool deleteCage(listCage *L, int idCage);
adrCage findAdrCage(listCage L, int idCage);
void findCage(listCage L, int idCage);

//findParentByJenis
adrCage findAvailCage(listCage L, string jenis); //nyari ada cage buat pet atau ga

int sisaTempat(adrCage P);
void printInfoCage(adrCage P);
void printCage(listCage L);

//Function PET (Child)
adrPet addPet(pet X);
void insertPet(adrCage C, adrPet P);
void removePet(adrCage C, int idPet);
adrPet findPetById(adrCage C, int idPet);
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
