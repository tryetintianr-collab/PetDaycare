#include <iostream>
#include <limits>
#include "PetDayCare.h"

int main()
{
    listCage L;
    createList(L);

    //dummy data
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
    insertFirstParent(L, createParent(C1));
    insertFirstParent(L, createParent(C2));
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
                printParent(L);
            break;
            case '2':
                cout << "add cage." << endl;
            break;
            case '3':
                cout << "remove cage." << endl;
            break;
            case '4':
                cout << "find cage." << endl;
            break;
            case '5':
                printPet(L);
            break;
            case '6': {
                int menu3;
                do {
                    menu3 = 0;
                    string jenisHewan, nama, umur, pemilik;
                    int sisaHari, pilihHewan;
                    pet X;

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
                        default: cout << "tolong input no dari menu";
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
                        cin >> X.jenisHewan;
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
