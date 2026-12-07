#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Dir {
    char name[50];
    struct Dir* parent;
    struct Dir* firstChild;
    struct Dir* nextSibling;
} Dir;

Dir* createDir(const char* name, Dir* parent) {
    Dir* newDir = (Dir*)malloc(sizeof(Dir));
    if (newDir == NULL) {
        return 0;
    }

    strcpy(newDir->name, name);
    newDir->parent = parent;
    newDir->firstChild = NULL;
    newDir->nextSibling = NULL;
    return newDir;
}

// trazi izravni poddirektorij zadanog imena unutar current direktorija
Dir* findChild(Dir* current, const char* name) {
    Dir* temp = current->firstChild; // krece od prvog poddirektorija trenutnog direktorija
    while (temp != NULL) {  //prolazi kroz vezanu listu poddirektorija na istoj razini
        if (strcmp(temp->name, name) == 0) {
            return temp; //vrati nadjeni poddirektorij
        }
        temp = temp->nextSibling;
    }
    return NULL;
}

// md dodaje novi poddirektorij u trenutni direktorij
int makeDirectory(Dir* current, const char* name) {
    if (strlen(name) == 0) {
        printf("Naziv direktorija ne moze biti prazan\n");
        return 0;
    }
    if (findChild(current, name) != NULL) {
        printf("Direktorij '%s' vec postoji\n", name);
        return 0;
    }

    Dir* newDir = createDir(name, current); // kreira novi cvor ciji je roditelj current

    if (current->firstChild == NULL) { // ako trenutni direktorij jos nema nijedan pod-direktorij
        current->firstChild = newDir;  // novi direktorij postaje prvi u listi djece
    }
    else {                           // inace prolazi do kraja liste pod-direktorija
        Dir* temp = current->firstChild;
        while (temp->nextSibling != NULL) {
            temp = temp->nextSibling;
        }
        temp->nextSibling = newDir;  // dodaje novi direktorij na kraj liste
    }

    printf("Kreiran direktorij '%s'.\n", name);
    return 1;
}

// cd dir ulazi u poddirektorij ako postoji
Dir* changeDirectory(Dir* current, const char* name) {
    Dir* target = findChild(current, name); // trazi poddirektorij name u trenutnom direktoriju
    if (target != NULL) {
        return target; //vraca pronadjeni pod-direktorij kao novi trenutni
    }
    else {
        printf("Sustav ne moze pronaci navedeni direktorij: '%s'\n", name);
        return current;  // ostaje u trenutnom direktoriju ako nije nadjen
    }
}

// cd.. vraca u roditeljski (prethodni) direktorij
Dir* goBack(Dir* current) {
    if (current->parent != NULL) {   //provjerava postoji li roditelj (nije root)
        return current->parent;      // prelazi na roditeljski direktorij
    }
    else {
        printf("Vec se nalazite u korijenskom (root) direktoriju.\n");
        return current; // root nema roditelja, ostaje na istom mjestu
    }
}

// dir ispisuje sve izravne poddirektorije trenutnog direktorija
int listDirectory(const Dir* current) {
    printf("\nSadrzaj direktorija '%s':\n", current->name);
    Dir* temp = current->firstChild; // krece od prvog pod-direktorija
    if (temp == NULL) { // ako nema pod-direktorija
        printf("  (prazan direktorij)\n");
        return 0;
    }
    while (temp != NULL) { //ispisuje svaki poddirektorij u listi
        printf("  <DIR>  %s\n", temp->name);
        temp = temp->nextSibling;    // ide na sljedeci poddirektorij na istoj razini
    }
    return 1;
}

// rekurzivno ispisuje punu putanju od korijena do trenutnog direktorija
int printPath(const Dir* current) {
    if (current->parent != NULL) {   // ako ima roditelja, prvo ispisi putanju roditelja
        printPath(current->parent);
        printf("\\%s", current->name);// zatim dodaj '\' i naziv trenutnog direktorija
    }
    else { // ako je dosao do roota
        printf("%s", current->name); // ispisi naziv roota
    }
    return 1;
}

// rekurzivno oslobadja svu dinamicki alociranu memoriju stabla (prvo djecu, pa bracu, pa sebe)
int freeTree(Dir* node) {
    if (node == NULL) return 0; // prazni cvor nema sto osloboditi
    freeTree(node->firstChild);
    freeTree(node->nextSibling); 
    free(node);   // na kraju oslobadja sam trenutni cvor
    return 1;
}

int main() {
    Dir* root = createDir("C:", NULL); // kreira korijenski direktorij bez roditelja
    Dir* current = root;
    int choice;
    char name[50];                   

    do {
        printf("\nTrenutna putanja: ");
        printPath(current);
        printf(">\n");

        printf("1 - \"md\"\n");
        printf("2 - \"cd dir\"\n");
        printf("3 - \"cd..\"\n");
        printf("4 - \"dir\"\n");
        printf("5 - izlaz\n");
        printf("Odabir: ");

        // cita cijeli broj, ako korisnik unese nesto sto nije broj, cisti ulazni spremnik
        if (scanf("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
                // odbacuje preostale znakove do kraja retka
            }
            printf("Neispravan unos.\n");
            continue;
        }

        switch (choice) {
        case 1: // md - kreiranje novog poddirektorija
            printf("Unesite naziv novog direktorija: ");
            scanf("%49s", name);
            makeDirectory(current, name);
            break;
        case 2: // cd dir - ulazak u poddirektorij
            printf("Unesite naziv pod-direktorija: ");
            scanf("%49s", name);
            current = changeDirectory(current, name); // azurira trenutni direktorij
            break;
        case 3: // cd.. - povratak u roditeljski direktorij
            current = goBack(current);
            break;
        case 4: // "dir" - ispis sadrzaja trenutnog direktorija
            listDirectory(current);
            break;
        case 5: // izlaz iz programa
            printf("Izlaz iz programa...\n");
            break;
        default:
            printf("Nepoznata opcija. Pokusajte ponovno.\n");
        }
    } while (choice != 5);

    freeTree(root);
    return 0;
}