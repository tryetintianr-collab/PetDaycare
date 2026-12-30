#include "PetDayCare.h"

//function parent
void createList(listCage &L){
    L.first = nullptr;
}

adrCage addCage(cage x){
    static int addId = 1;
    adrCage P = new elmCage;
    P->info = x;
    P->info.idCage = addId++;
    P->next = nullptr;
    P->nextHewan = nullptr;

    return P;
}

void insertFirstCage(listCage &L, adrCage P){
    P->next = L.first;
    L.first = P;
}

void insertLastCage(listCage &L, adrCage P){
    if(L.first == nullptr){
        insertFirstCage(L, P);
    } else {
        adrCage q = L.first;
        while (q->next != nullptr){
            q = q->next;
        }
        q->next = P;
    }
}

void deleteFirstCage(listCage &L, adrCage &P){
    P = L.first;
    if(P != nullptr){
        L.first = P->next;
        P->next = nullptr;
    }
}

void deleteLastCage(listCage &L, adrCage &P){
    if(L.first == nullptr || L.first->next == nullptr){
        deleteFirstCage(L, P);
    } else {
        adrCage q = L.first;
        while(q->next->next != nullptr){
            q = q->next;
        }
        P = q->next;
        q->next = nullptr;
    }
}

void deleteAfterCage(adrCage Prec, adrCage &P){
    P = Prec->next;
    if(P!=nullptr){
        Prec->next = P->next;
        P->next = nullptr;
    }
}

bool deleteCage(listCage *L, int idCage){
    adrCage P = findAdrCage(*L, idCage);
    //kondisi kalo cage ga ketemu / masih ada hewannya
    if(P == nullptr || P->nextHewan != nullptr){
        return false;
    }
    if (P == L->first){
        deleteFirstCage(*L, P);
    } else if (P->next == nullptr){
        deleteLastCage(*L, P);
    } else {
        adrCage Prec = L->first;
        while (Prec->next != P){
            Prec = Prec->next;
        }
        deleteAfterCage(Prec, P);
    }
    return true;
}

adrCage findAdrCage(listCage L, int idCage){
    adrCage P = L.first;
    while (P != nullptr && P->info.idCage != idCage){
        P = P->next;
    }
    return P;
}

void findCage(listCage L, int idCage){
    adrCage C = L.first;
    while (C != nullptr && C->info.idCage != idCage){
        C = C->next;
    }
    if (C != nullptr) {
        printInfoCage(C);
        for(adrPet P = C->nextHewan; P !=nullptr; P = P->next){
            if(P != nullptr){
                cout << "\n   ID Pet         : " << P->info.idPet << endl;
                cout << "   Nama           : " << P->info.namaPet << endl;
                cout << "   Umur           : " << P->info.umur << endl;
                cout << "   Pemilik        : " << P->info.pemilik << endl;
                cout << "   Nomor Pemilik  : " << P->info.nomorPemilik << endl;
                cout << "   Jenis Hewan    : " << P->info.jenisHewan << endl;
                cout << "   Sisa Hari      : " << P->info.sisaHari << " hari" << endl;
            }
        }
    } else {
        cout << "Cage dengan ID " << idCage << " tidak ditemukan." << endl;
    }
}

adrCage findAvailCage(listCage L, string jenisHewan){
    string jenis = petToCage(jenisHewan);

    adrCage P = L.first;
    while (P != nullptr){
        if(P->info.jenis == jenis && P->info.jumlahPet < P->info.maxKapasitas){
            return P;
        }
        P = P->next;
    }
    return P;
}

int sisaTempat(adrCage P){
    if(P == nullptr){
        cout << "Tidak ada tempat yang tersedia." << endl;
        return 0;
    }else{
        return P->info.maxKapasitas - P->info.jumlahPet;
    }
}
void printInfoCage(adrCage P){
    if(P != nullptr){
        cout << "\nID Cage   : " << P->info.idCage << endl;
        cout << "Nama      : " << P->info.nama << endl;
        cout << "Jenis     : " << P->info.jenis << endl;
        cout << "jumlah Pet : " << P->info.jumlahPet << "/" << P->info.maxKapasitas << "\n";
    }
}
void printCage(listCage L){
    cout << "=== List Cage ===" << endl;
    if(L.first == nullptr){
        cout << "Belum ada cage." << endl;
        return;
    }
    for(adrCage P = L.first; P != nullptr; P = P->next){
        printInfoCage(P);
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
void insertPet(adrCage C, adrPet P){
    adrPet Q = C->nextHewan;
    if (Q == nullptr){
        C->nextHewan = P;
    }else{
        while(Q->next != nullptr){
            Q = Q->next;
        }
        Q->next = P;
    }
    C->info.jumlahPet += 1;
}

//delete child
void removePet(adrCage C, int idPet){
    adrPet P = C->nextHewan;
    adrPet prec = nullptr;

    while(P != nullptr && P->info.idPet != idPet){
        prec = P;
        P = P->next;
    }

    if(P != nullptr){
        if(prec == nullptr){
            C->nextHewan = P->next;
        }else{
            prec->next = P->next;
        }
        P->next = nullptr;
        delete P;
        C->info.jumlahPet -= 1;
    }
}
// delete versi skenario xixi
void lewatHari(listCage &L){
    int hari = 0;
    bool adaPet = false;

    for(adrCage C = L.first; C != nullptr; C = C->next){
        if(C->nextHewan != nullptr){
            adaPet = true;
            break;
        }
    }

    if(!adaPet){
        cout << "Tidak ada pet yang sedang dititipkan.\n" << endl;
        return;
    }

    while(adaPet){
        adaPet = false;
        hari++;
        cout << "\n\n--- Hari ke-" << hari << " ---" << endl;

        for(adrCage C = L.first; C != nullptr; C = C->next){
            adrPet P = C->nextHewan;
            while(P != nullptr){
                adrPet nextPet = P->next;
                P->info.sisaHari -= 1;

                if(P->info.sisaHari <= 0){
                    cout << "\nPet " << P->info.namaPet << " (ID: " << P->info.idPet
                         << ") \nNama Pemilik: " << P->info.pemilik << "\nNomor Pemilik: " << P->info.nomorPemilik << "\nSelesai dititipkan & keluar dari " << C->info.nama << "." << endl;
                    removePet(C, P->info.idPet);
                }else{
                    cout << "\nPet " << P->info.namaPet << " (ID: " << P->info.idPet
                         << ") \nNama Pemilik: " << P->info.pemilik << "\nNomor Pemilik: " << P->info.nomorPemilik << "\nSisa hari dititipkan: " << P->info.sisaHari << endl;
                    adaPet = true;
                }
                P = nextPet;
            }
        }
    }
    cout << "\nSemua pet sudah keluar. Tidak ada pet tersisa.\n" << endl;
}

//find child
bool findPetByName(listCage L, string namaPet){
    bool adaPet = false;
    for(adrCage C = L.first; C != nullptr; C = C->next){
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
    return adaPet;
}
adrPet findPetById(adrCage C, int idPet){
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
        cout << "\nID Pet        : " << P->info.idPet << endl;
        cout << "Nama           : " << P->info.namaPet << endl;
        cout << "Umur           : " << P->info.umur << endl;
        cout << "Pemilik        : " << P->info.pemilik << endl;
        cout << "Nomor Pemilik  : " << P->info.nomorPemilik << endl;
        cout << "Jenis Hewan    : " << P->info.jenisHewan << endl;
        cout << "Sisa Hari      : " << P->info.sisaHari << " hari" << endl;
    }
}
void printPet(listCage L){
    cout << "=== List Pet ===\n" << endl;
    bool adaPet = false;
    for(adrCage C = L.first; C != nullptr; C = C->next){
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
    return "";
}

// end func pet (child)

void printAll(listCage L){
    for(adrCage C = L.first; C!=nullptr; C = C->next){
        printInfoCage(C);
        for(adrPet P = C->nextHewan; P !=nullptr; P = P->next){
            /* ini ga manggil uhh printInfoCage karena eh karna apa ya eh iya karna anuan apasi namanya biar bisa di'tab' gitu jadi ga nyatu sama yg parent
               jadi hasilnya kek
                cage a
                    pet a
                    pet b
                cage b
                    pet c
                    pet d

            */
            if(P != nullptr){
                cout << "\n   ID Pet         : " << P->info.idPet << endl;
                cout << "   Nama           : " << P->info.namaPet << endl;
                cout << "   Umur           : " << P->info.umur << endl;
                cout << "   Pemilik        : " << P->info.pemilik << endl;
                cout << "   Nomor Pemilik  : " << P->info.nomorPemilik << endl;
                cout << "   Jenis Hewan    : " << P->info.jenisHewan << endl;
                cout << "   Sisa Hari      : " << P->info.sisaHari << " hari" << endl;
            }
        }
    }
}
int printByPemilik(listCage L, string pemilik){
    int jumlah = 0;
    for(adrCage C = L.first; C !=nullptr; C = C->next){
        for(adrPet P = C->nextHewan; P!= nullptr; P = P->next){
            if(P->info.pemilik == pemilik){
                printInfoPet(P);
                jumlah++;
            }
        }
    }
    return jumlah;
}
void dealokasiSemua(listCage &L){
    while(L.first != nullptr){
        adrCage C = L.first;
        while (C->nextHewan != nullptr){
            removePet(C, C->nextHewan->info.idPet);
        }
        deleteFirstCage(L, C);
        delete C;
    }
}
