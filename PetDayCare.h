#ifndef PETDAYCARE_H_INCLUDED
#define PETDAYCARE_H_INCLUDED

#include <iostream>

using namespace std;

//child
struct Infotype_Hewan{
    int idHewan;
    string nama;
    int umur;
    string pemilik;
    int sisa_hari;
    string jenis_hewan;
};

typedef struct Elm_Hewan *Adr_Hewan;

struct Elm_Hewan{
    Infotype_Hewan info;
    Adr_Hewan next;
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
    Adr_Hewan nextHewan;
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
Adr_Cage findParentByJenis(List_Cage L, string jenis);
int sisaTempat(Adr_Cage P);
void printInfoParent(Adr_Cage P);
void printParent(List_Cage L);

//Function Child
Adr_Hewan creatChild(Infotype_Hewan X);
bool insertChild(Adr_Cage P, Adr_Hewan C);
bool deleteChild(Adr_Cage P, int idHewan);
Adr_Hewan findChild(Adr_Cage P, int idHewan);
void printInfoChild(Adr_Hewan C);
void printChild(Adr_Cage P);

void printAll(List_Cage L);
int printByPemilik(List_Cage L, string pemilik);
void lewatHari(List_Cage &L);
void dealokasiSemua(List_Cage &L);


#endif // PETDAYCARE_H_INCLUDED
