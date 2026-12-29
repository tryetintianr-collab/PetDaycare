#include <iostream>
#include <limits>
#include "PetDayCare.h"

int main()
{
    listCage L;
    createList(L);

    //dummy data cage
    cage C1, C2;
    C1.idCage = 1;
    C1.nama = "Paw Cave";
    C1.jenis = "kennel";
    C1.kapasitas = 0;
    C1.maxKapasitas = 5;

    C2.idCage = 2;
    C2.nama = "jurrasic park";
    C2.jenis = "terrarium";
    C2.kapasitas = 0;
    C2.maxKapasitas = 3;
    insertFirstCage(L, addCage(C1));
    insertFirstCage(L, addCage(C2));

    // dummy data pet
    pet P1, P2, P3;
    P1.namaPet = "Anndo";
    P1.umur = 2;
    P1.pemilik = "Devi";
    P1.jenisHewan = "anjing";
    P1.sisaHari = 4;

    P2.namaPet = "Biscuit";
    P2.umur = 2;
    P2.pemilik = "Taissa";
    P2.jenisHewan = "anjing";
    P2.sisaHari = 2;

    P3.namaPet = "Hannibal";
    P3.umur = 1;
    P3.pemilik = "Shauna";
    P3.jenisHewan = "reptil";
    P3.sisaHari = 5;

    insertPet(findAvailCage(L, P1.jenisHewan), addPet(P1));
    insertPet(findAvailCage(L, P2.jenisHewan), addPet(P2));
    insertPet(findAvailCage(L, P3.jenisHewan), addPet(P3));
    //end of dummy data

    char inputMenu;
    do{
        cout << "===== Menu ======"  << endl;
        cout << "# Cage #" << endl;
        cout << "1. show cage" << endl;
        cout << "2. add cage" << endl;
        cout << "3. remove cage" << endl;
        cout << "4. find cage" << endl;

        cout << "\n# Pet #\n";
        cout << "5. show all pet" << endl;
        cout << "6. add pet" << endl;
        cout << "7. remove pet" << endl;
        cout << "8. find pet by PET NAME" << endl;
        cout << "9. find pet by OWNER" << endl;

        cout << "\n#Else#" << endl;
        cout << "a. Print All" << endl;

        cout << "\n# Studi Kasus #" << endl;
        cout << "z. simulasi lewat hari" << endl;
        cout << "0. bye" << endl;

        cout << "pilih: ";
        cin >> inputMenu;
        cout << "========== \n"  << endl;

        switch (inputMenu){
            case '1':
                printCage(L);
            break;
            case '2':{
                string jenis;
                int pilihCage;
                cage X;

                cout << "\n--- ADD NEW CAGE ---" << endl;
                cout << "\nPilih jenis cage:" << endl;
                cout << "1. Kennel (anjing) \n";
                cout << "2. Cattery (kucing) \n";
                cout << "3. Aviary (burung) \n";
                cout << "4. Aquarium (ikan) \n";
                cout << "5. Terrarium (reptil) \n";
                cout << "6. Hutch (kelinci) \n";
                cout << "7. Turtle Enclosure(kura-kura) \n";
                cout << "pilih (1-7): ";
                cin >> pilihCage;
                switch(pilihCage){
                    case 1: jenis = "kennel"; break;
                    case 2: jenis = "cattery"; break;
                    case 3: jenis = "aviary"; break;
                    case 4: jenis = "aquarium"; break;
                    case 5: jenis = "terrarium"; break;
                    case 6: jenis = "hutch"; break;
                    case 7: jenis = "turtle enclosure"; break;
                    default: cout << "tolong input nomor yang tertera pada menu.";
                }
                cout << "\nMasukkan nama cage: ";
                cin >> X.nama;
                cout << "\nMasukkan max kapasitas cage: ";
                cin >> X.maxKapasitas;
                X.kapasitas = 0;
                X.jenis = jenis;

                insertLastCage(L, addCage(X));
            break;}
            case '3': {
                int idHapus;
                cout << "\n--- Remove Cage ---" << endl;
                printCage(L); // Menampilkan daftar cage supaya user tahu ID-nya

                cout << "Masukkan ID Cage yang mau dihapus: ";
                cin >> idHapus;

                adrCage C = findCage(L, idHapus);
                if (C == nullptr) {
                    cout << "Cage dengan ID " << idHapus << " tidak ditemukan." << endl;
                } else if (C->nextHewan != nullptr) {
                    cout << "Cage tidak bisa dihapus karena masih ada pet di dalamnya." << endl;
                } else {
                    char konfirmasi;
                    printInfoCage(C);
                    cout << "\nYakin ingin menghapus cage dengan ID " << idHapus << "? (y/n): ";
                    cin >> konfirmasi;

                    if (konfirmasi == 'y' || konfirmasi == 'Y') {
                        if (deleteCage(&L, idHapus)) {
                            cout << "Cage berhasil dihapus." << endl;
                        } else {
                            cout << "Gagal menghapus cage." << endl;
                        }
                    } else {
                        cout << "Penghapusan dibatalkan." << endl;
                    }
                }
                cout << "\n------------------\n" << endl;
                break;
            }
            case '4': {
                int idCari;
                cout << "\n--- Find Cage ---" << endl;
                cout << "Masukkan ID Cage: ";
                cin >> idCari;

                cout << "\nHasil pencarian: " << endl;
                adrCage C = findCage(L, idCari);
                if (C != nullptr) {
                    printInfoCage(C);
                } else {
                    cout << "Cage dengan ID " << idCari << " tidak ditemukan." << endl;
                }
                cout << "\n----------------\n" << endl;
                break;
            }
            case '5':
                printPet(L);
            break;
            case '6': {
                int menu3;
                do {
                    menu3 = 0;
                    string jenisHewan;
                    int pilihHewan;
                    pet X;

                    cout << "\n--- ADD NEW PET ---" << endl;

                    cout << "Pilih jenis hewan" << endl;
                    cout << "1. anjing \n";
                    cout << "2. kucing \n";
                    cout << "3. burung \n";
                    cout << "4. ikan \n";
                    cout << "5. reptil \n";
                    cout << "6. kelinci \n";
                    cout << "7. kura-kura \n";
                    cout << "pilih: ";
                    cin >> pilihHewan;
                    switch(pilihHewan){
                        case 1: jenisHewan = "anjing"; break;
                        case 2: jenisHewan = "kucing"; break;
                        case 3: jenisHewan = "burung"; break;
                        case 4: jenisHewan = "ikan"; break;
                        case 5: jenisHewan = "reptil"; break;
                        case 6: jenisHewan = "kelinci"; break;
                        case 7: jenisHewan = "kura-kura"; break;
                        default: cout << "tolong input nomor yang tertera pada menu.";
                    }
                    adrCage aC = findAvailCage(L, jenisHewan);

                    if(aC == nullptr){
                        cout << "\nTidak ada kandang tersedia." << endl;
                        cout << "1. Tambah Pet lain" << endl;
                        cout << "2. Kembali ke menu" << endl;
                        cout << "Pilih: ";
                        cin >> menu3;
                    }else{
                        cout << "\n\n--- Menu tambah pet ---\n";
                        cout << "Nama: ";
                        cin >> X.namaPet;
                        cout << "Umur: ";
                        cin >> X.umur;
                        cout << "Pemilik: ";
                        cin >> X.pemilik;
                        cout << "Mau dititipin berapa lama (hari): ";
                        cin >> X.sisaHari;
                        X.jenisHewan = jenisHewan;

                        insertPet(aC, addPet(X));

                        cout << "\n";
                    }
                } while(menu3 == 1);

                break;
            }
            case '7': {
                string namaPet;
                cout << "\n--- Remove Pet ---" << endl;
                cout << "Masukkan nama pet: ";
                cin >> namaPet;
                cout << "\nHasil pencarian: " << endl;

                if(findPetByName(L, namaPet)){
                    int idHapus;
                    char konfirmasi;
                    cout << "\nMasukkan ID Pet yang mau dihapus: ";
                    cin >> idHapus;
                    cout << "Yakin ingin menghapus pet dengan ID " << idHapus << "? (y/n): ";
                    cin >> konfirmasi;

                    if(konfirmasi == 'y' || konfirmasi == 'Y'){
                        bool terhapus = false;
                        for(adrCage C = L.first; C != nullptr; C = C->next){
                            for(adrPet P = C->nextHewan; P != nullptr; P = P->next){
                                if(P->info.idPet == idHapus){
                                    removePet(C, idHapus);
                                    terhapus = true;
                                    break;
                                }
                            }
                            if(terhapus) break;
                        }

                        if(terhapus){
                            cout << "Pet berhasil dihapus." << endl;
                        }else{
                            cout << "ID Pet tidak ditemukan." << endl;
                        }
                    }else{
                        cout << "Penghapusan dibatalkan." << endl;
                    }
                }
                cout << "\n------------------\n" << endl;
                break;
            }
            case '8': {
                string namaPet;
                cout << "\n--- Find Pet by PET NAME ---" << endl;
                cout << "Masukkan nama pet: ";
                cin >> namaPet;
                cout << "\nHasil pencarian: " << endl;
                findPetByName(L, namaPet);
                cout << "\n----------------\n" << endl;
            break;
            }
            case '9':{
                string namaOwner;
                cout << "\n--- Find Pet by OWNER ---" << endl;
                cout << "Masukkan nama owner/pemilik: ";
                cin >> namaOwner;
                cout << "\nHasil pencarian: " << endl;
                printByPemilik(L, namaOwner);
                cout << "\n----------------\n" << endl;
            break;}
            case 'a':{
                cout << "\n--- List of All Cage and Pet ---" << endl;
                printAll(L);
                cout << "\n--------------------------------\n" << endl;
            break;}
            case 'z':
                lewatHari(L);
            break;
            case '0': cout << "terima kasih, silahkan datang kembali ^W^" << endl; break;
            default: cout << "Mohon memasukkan pilihan angka yang tertera o_O\n" << endl;
        }
    }while(inputMenu != '0');

    return 0;
}
