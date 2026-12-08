#ifndef PETDAYCARE_H_INCLUDED
#define PETDAYCARE_H_INCLUDED

#include <iostream>

using namespace std;
//parent
struct Elm_Hewan;
typedef Elm_Hewan *Adr_Hewan;

struct Infotype_Cage{
    String Nama;
    int Kapasitas;
    int Max_Kapasitas;
    string Jenis;
};

struct Elm_Cage;
typedef Elm_Cage *Adr_Cage;

struct Elm_Cage{
    Infotype_Cage info;
    Adr_Cage next;
    Adr_Hewan nextHewan;
};

//child
typedef infotype infotypeHewan{
    string nama;
    int umur;
    string pemilik;
    int sisa_hari;
    string jenis_hewan;
}

typedef struct elm_hewan *adr_hewan;

struct elm_hewan{
    infotypeHewan info;
    adr_hewan next;
};

#endif // PETDAYCARE_H_INCLUDED
