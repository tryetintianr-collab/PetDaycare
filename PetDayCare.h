#ifndef PETDAYCARE_H_INCLUDED
#define PETDAYCARE_H_INCLUDED

#include <iostream>

using namespace std;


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
