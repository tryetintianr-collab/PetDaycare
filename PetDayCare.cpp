#include "PetDayCare.h"

//function parent
void createList(List_Cage &L){
    L.first = nullptr;
}

Adr_Cage createParent(infotype_Cage x){
    Adr_Cage P = new Elm_Cage;
    P->info = x;
    P->next = nullptr;
    P->nextHewan = nullptr;

    return P;
}

void insertFirstParent(List_Cage &L, Adr_Cage P){
    P->next = L.first;
    L.first = P;
}

void insertLastParent(List_Cage &L, Adr_Cage P){
    if(L.first == nullptr){
        insertFirstParent(L, P);
    } else {
        Adr_Cage q = L.first;
        while (q->next != nullptr){
            q = q->next;
        }
        q->next = P;
    }
}
void deleteFirstParent(List_Cage &L, Adr_Cage &P){
    P = L.first;
    if(P != nullptr){
        L.first = P->next;
        P->next = nullptr;
    }
}
void deleteLastParent(List_Cage &L, Adr_Cage &P){
    if(L.first == nullptr || L.first->next == nullptr){
        deleteFirstParent(L, P);
    } else {
        Adr_Cage q = L.first;
        while(q->next->next != nullptr){
            q = q->next;
        }
        P = q->next;
        q->next = nullptr;
    }
}
void deleteAfterParent(Adr_Cage Prec, Adr_Cage &P){
    P = Prec->next;
    if(P!=nullptr){
        Prec->next = P->next;
        P->next = nullptr;

    }
}
bool deleteParent(List_Cage *L, int idCage){
    Adr_Cage P = findParent(*L, idCage);
    if(P == nullptr || P->nextHewan != nullptr){
        return false;
    }
    if (P == L->first){
        deleteFirstParent(*L, P);
    } else if (P->next == nullptr){
        deleteLastParent(*L, P);
    } else {
        Adr_Cage Prec = L->first;
        while (Prec->next != P){
            Prec = Prec->next;
        }
        deleteAfterParent(Prec, P);
    }
    return true;
}
Adr_Cage findParent(List_Cage L, int idCage){
    Adr_Cage P = L.first;
    while (P != nullptr && P->info.idCage != idCage){
        P = P->next;
    }
    return P;
}
string jenisCage(string jenisHewan){

}
Adr_Cage findParentByJenis(List_Cage L, string jenis){

}
int sisaTempat(Adr_Cage P){
    if(P == nullptr){

    }
}
void printInfoParent(Adr_Cage P);
void printParent(List_Cage L){
    if(L.first == nullptr){
        cout << "Belum ada cage." << endl;
        return;
    }
    for(Adr_Cage P = L.first; P != nullptr; P = P->next){
        printInfoParent(P);
    }
}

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
