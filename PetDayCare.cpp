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

Adr_Cage findAvailCage(List_Cage L, string jenisHewan){
    string jenis = petToCage(jenisHewan);

    Adr_Cage P = L.first;
    while (P != nullptr){
        if(P->info.jenis == jenis && P->info.kapasitas < P->info.max_kapasitas){
            return P;
        }
        P = P->next;
    }
    return P;
}

int sisaTempat(Adr_Cage P){
    if(P == nullptr){

    }
}
void printInfoParent(Adr_Cage P){
    if(P != nullptr){
        cout << "\nID Cage   : " << P->info.idCage << endl;
        cout << "Nama      : " << P->info.nama << endl;
        cout << "Jenis     : " << P->info.jenis << endl;
        cout << "Kapasitas : " << P->info.kapasitas << "/" << P->info.max_kapasitas << "\n";
    }
}
void printParent(List_Cage L){
    cout << "=== List Cage ===" << endl;
    if(L.first == nullptr){
        cout << "Belum ada cage." << endl;
        return;
    }
    for(Adr_Cage P = L.first; P != nullptr; P = P->next){
        printInfoParent(P);
    }
    cout << "\n================ \n\n";
}

//====== Function Child ======

//create child :)
adrPet addPet(pet X){
    static int idCount = 1;
    adrPet p = new elmPet;
    p->info = X;
    p->info.idPet = idCount++;
    p->next = nullptr;
    return p;
}

//insert child
void insertPet(Adr_Cage C, adrPet P){
    adrPet Q = C->nextHewan;
    if (Q == nullptr){
        C->nextHewan = P;
    }else{
        while(Q->next != nullptr){
            Q = Q->next;
        }
        Q->next = P;
    }
    C->info.kapasitas += 1;
}

//delete child
void removePet(Adr_Cage C, int idPet);

//find child
void findPetByName(List_Cage L, string namaPet){
    bool adaPet = false;
    for(Adr_Cage C = L.first; C != nullptr; C = C->next){
        for(adrPet P = C->nextHewan; P != nullptr; P = P->next){
            if(P->info.namaPet == namaPet){
                printInfoPet(P);
                cout << "CAGE           : " << C->info.nama << endl;
                adaPet = true;
            }
        }
    }
    if(!adaPet){
        cout << "Pet dengan nama " << namaPet << " tidak ditemukan." << endl;
    }
}
adrPet findPetById(Adr_Cage C, int idPet){
    adrPet Q = C->nextHewan;
    if (Q == nullptr){
        return Q;
    }else{
        while(Q->next != nullptr){
            Q = Q->next;
        }
    }
    return Q;
}

//print info child
void printInfoPet(adrPet P){
    if(P != nullptr){
        cout << "\nID Pet       : " << P->info.idPet << endl;
        cout << "Nama           : " << P->info.namaPet << endl;
        cout << "Umur           : " << P->info.umur << endl;
        cout << "Pemilik        : " << P->info.pemilik << endl;
        cout << "Jenis Hewan    : " << P->info.jenisHewan << endl;
        cout << "Sisa Hari      : " << P->info.sisaHari << " hari" << endl;
    }
}
void printPet(List_Cage L){
    cout << "=== List Pet ===\n" << endl;
    bool adaPet = false;
    for(Adr_Cage C = L.first; C != nullptr; C = C->next){
        for(adrPet P = C->nextHewan; P != nullptr; P = P->next){
            printInfoPet(P);
            cout << "CAGE           : " << C->info.nama << endl;
            adaPet = true;
        }
    }
    if(!adaPet){
        cout << "Belum ada pet." << endl;
    }
    cout << "\n================ \n\n";
}

// tambahan buat pet
string petToCage(string jenisHewan){
    if(jenisHewan == "anjing"){
        return "kennel";
    }else if(jenisHewan == "kucing"){
        return "cattery";
    }else if(jenisHewan == "burung"){
        return "aviary";
    }else if(jenisHewan == "ikan"){
        return "aquarium";
    }else if(jenisHewan == "reptil"){
        return "terrarium";
    }else if(jenisHewan == "kelinci"){
        return "hutch";
    }else if(jenisHewan == "kura-kura"){
        return "enclosure";
    }
}

// end func pet (child)

void printAll(List_Cage L);
int printByPemilik(List_Cage L, string pemilik);
void lewatHari(List_Cage &L);
void dealokasiSemua(List_Cage &L);
