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
struct infotype_Cage{
    int idCage;
    string nama;
    int kapasitas;
    int max_kapasitas;
    string jenis;
};

typedef struct Elm_Cage *Adr_Cage;

struct Elm_Cage{
    infotype_Cage info;
    Adr_Cage next;
    adrPet nextHewan;
};

struct List_Cage{
    Adr_Cage first;
};

//function parent
void createList(List_Cage &L);
Adr_Cage createParent(infotype_Cage x);
void insertFirstParent(List_Cage &L, Adr_Cage P);
void insertLastParent(List_Cage &L, Adr_Cage P);
void deleteFirstParent(List_Cage &L, Adr_Cage &P);
void deleteLastParent(List_Cage &L, Adr_Cage &P);
void deleteAfterParent(Adr_Cage Prec, Adr_Cage &P);
bool deleteParent(List_Cage *L, int idCage);
Adr_Cage findParent(List_Cage L, int idCage);
string jenisCage(string jenisHewan);

//findParentByJenis
Adr_Cage findAvailCage(List_Cage L, string jenis); //nyari ada cage buat pet atau ga

int sisaTempat(Adr_Cage P);
void printInfoParent(Adr_Cage P);
void printParent(List_Cage L);

//Function PET (Child)
adrPet addPet(pet X);
void insertPet(Adr_Cage C, adrPet P);
void removePet(Adr_Cage C, int idPet);
adrPet findPet(Adr_Cage C, int idPet);
void printInfoPet(adrPet P);
void printPet(List_Cage L);
void findPetByName(List_Cage L, string namaPet);
string petToCage(string jenisHewan);

// buat beduaaa
void printAll(List_Cage L);
int printByPemilik(List_Cage L, string pemilik);
void lewatHari(List_Cage &L);
void dealokasiSemua(List_Cage &L);


#endif // PETDAYCARE_H_INCLUDED
