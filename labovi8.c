#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct Cvor {
	int vrijednost;
	struct Cvor* lijevi;
	struct Cvor* desni;
} Cvor;

typedef struct RedCvor {
	Cvor* stabloCvor;
	struct RedCvor* next;
} RedCvor;

typedef struct Red {
	RedCvor* pocetak;
	RedCvor* kraj;
} Red;

Red* kreirajRed() { //stvara prazan red
	Red* r = (Red*)malloc(sizeof(Red));
	if (r != NULL) {
		r->pocetak = NULL;
		r->kraj = NULL;
	}
	return r;
}

int prazanRed(Red* r) { //vraca 1 ako je red prazan, 0 ako nije
	return(r->pocetak == NULL);
}

int DodajURed(Red* r, Cvor* stabloCvor) {   //dodaje cvor stabla na kraj reda
	RedCvor* new = (RedCvor*)malloc(sizeof(RedCvor));
	if (new == NULL) return 0;
	new->stabloCvor = stabloCvor;
	new->next = NULL;

	if (r->kraj == NULL) {
		r->pocetak = r->kraj = new;
		return 1;
	}
	r->kraj->next = new;
	r->kraj = new;
	return 1;
}

Cvor* skiniIzReda(Red* r) { //skida i vraca prvi element s pocetka reda te oslobadja memoriju cvora reda
	if (prazanRed(r)) return NULL;
	RedCvor* temp = r->pocetak;
	Cvor* stabloCvor = temp->stabloCvor;
	r->pocetak = r->pocetak->next;

	if (r->pocetak == NULL) {
		r->kraj = NULL;
	}
	free(temp);
	return stabloCvor;
}

int oslobodiRed(Red* r) {
	while (!prazanRed(r)) {
		skiniIzReda(r);
	}
	free(r);
	return 1;
}

Cvor* kreirajCvor(int vrijednost) {  //stvara novi cvor stabla sa zadanom vrijednoscu
	Cvor* new = (Cvor*)malloc(sizeof(Cvor));
	if (new == NULL) {
		printf("Greska pri alokaciji memorije\n");
		return -1;
	}
	new->vrijednost = vrijednost; 
	new->lijevi = NULL;
	new->desni = NULL;
	return new;
}

Cvor* umetni(Cvor* korijen, int vrijednost) {  //unosenje novog elementa
	if (korijen == NULL) {
		return kreirajCvor(vrijednost);
	}
	if (vrijednost < korijen->vrijednost) {  //manje vrijednosti lijevo, vece desno
		korijen->lijevi = umetni(korijen->lijevi, vrijednost);
	}
	else if (vrijednost > korijen->vrijednost) {
		korijen->desni = umetni(korijen->desni, vrijednost);
	}
	return korijen;
}

int pronadji(Cvor* korijen, int vrijednost) { //pronalazenje elementa
	if (korijen == NULL) {
		return 0;
	}
	if (korijen->vrijednost == vrijednost) {
		return 1;
	}
	if (vrijednost < korijen->vrijednost) {
		return pronadji(korijen->lijevi, vrijednost);
	}
	return pronadji(korijen->desni, vrijednost);
}

Cvor* pronadjiMin(Cvor* cvor) { //pronalazi cvor s najmanjom vrijednoscu
	while (cvor != NULL && cvor->lijevi != NULL) {
		cvor = cvor->lijevi;
	}
	return cvor;
}

Cvor* obrisi(Cvor* korijen, int vrijednost) {  //brisanje elementa, vraca novi korijen podstabla nakon brisanja
	if (korijen == NULL) {
		return NULL;
	}
	if (vrijednost < korijen->vrijednost) {  //prvo rekurzivno trazimo cvor za brisanje
		korijen->lijevi = obrisi(korijen->lijevi, vrijednost);
	}
	else if (vrijednost > korijen->vrijednost) {
		korijen->desni = obrisi(korijen->desni, vrijednost);
		} else {
		if (korijen->lijevi == NULL) {  //slucaj kad nema lijevog djeteta
			Cvor* temp = korijen->desni;
			free(korijen);
			return temp;
		}
		else if (korijen->desni == NULL) { //slucaj kad nema desnog djeteta
			Cvor* temp = korijen->lijevi;
			free(korijen);
			return temp;
		}
		Cvor* nasljednik = pronadjiMin(korijen->desni); //slucaj kad ima oba djeteta
		korijen->vrijednost = nasljednik->vrijednost;
		korijen->desni = obrisi(korijen->desni, nasljednik->vrijednost);
	}
	return korijen;
}

int ispisInorder(Cvor* korijen) { //inorder ispis: lijevo, korijen, desno
	if (korijen == NULL) return 0;
	ispisInorder(korijen->lijevi);
	printf("%d ", korijen->vrijednost);
	ispisInorder(korijen->desni);
	return 1;
}

int ispisPreorder(Cvor* korijen) {  //preorder ispis: korijen, lijevo, desno
	if (korijen == NULL) return 0;
	printf("%d ", korijen->vrijednost);
	ispisPreorder(korijen->lijevi);
	ispisPreorder(korijen->desni);
	return 1;
}

int ispisPostorder(Cvor* korijen) { //postorder ispis: lijevo, desno, korijen
	if (korijen == NULL) return 0;
	ispisPostorder(korijen->lijevi);
	ispisPostorder(korijen->desni);
	printf("%d ", korijen->vrijednost);
	return 1;
}

int ispisLevelOrder(Cvor* korijen) { //po razinama, s lijeva na desno 
	if (korijen == NULL) return 0;
	Red* red = kreirajRed();
	DodajURed(red, korijen);
	while (!prazanRed(red)) {
		Cvor* curr = skiniIzReda(red);
		printf("%d ", curr->vrijednost);
		if (curr->lijevi != NULL) {
			DodajURed(red, curr->lijevi);
		}
		if (curr->desni != NULL) {
			DodajURed(red, curr->desni);
		}
	}
	oslobodiRed(red);
	return 1;
}

int obrisiStablo(Cvor* korijen) {
	if (korijen == NULL) return 0;
	obrisiStablo(korijen->lijevi);
	obrisiStablo(korijen->desni);
	free(korijen);
	return 1;
}

int prikaziIzbornik() {
	printf("1. Unesi element\n");
	printf("2. Pronadji element\n");
	printf("3. Obrisi element\n");
	printf("4. Ispis (inorder, preorder, postorder, level order)\n");
	printf("0. Izlaz\n");
	printf("Odabir: ");
	return 1;
}

int main() {
	Cvor* korijen = NULL;
	int izbor, x;
	do {
		prikaziIzbornik();
		if (scanf("%d", &izbor != 1)) {
			while (getchar() != '\n');
			izbor = -1;
		}

		switch (izbor) {
		case 1:
			printf("Unesite vrijednost: ");
			scanf("%d", &x);
			korijen = umetni(korijen, x);
			break;
		case 2:
			printf("Unesite vrijednost za pretragu: ");
			scanf("%d", &x);
			if (pronadji(korijen, x)) {
				printf("Element %d postoji u stablu\n");
			}
			else {
				printf("Element %d ne postoji u stablu\n");
			}
			break;
		case 3:
			printf("Unesite vrijednost za brisanje: ");
			scanf("%d", &x);
			if (!pronadji(korijen, x)) {
				printf("Element nije pronadjen u stablu\n", x);
			} else {
				korijen = obrisi(korijen, x);
				printf("Element %d je obrisan\n", x);
			}
			break;
		case 4:
			if (korijen == NULL) {
				printf("Stablo je prazno\n");
			}
			else {
				printf("Inorder: ");
				ispisInorder(korijen);
				printf("\nPreorder: ");
				ispisPreorder(korijen);
				printf("\nPostorder: ");
				ispisPostorder(korijen);
				printf("\nLevelOrder: ");
				ispisLevelOrder(korijen);
				printf("\n");
			}
			break;
		case 0:
			printf("Izlazak iz programa\n");
			break;
		default:
			printf("Nevazeci odabir\n");
		}
	} while (izbor != 0);
	obrisiStablo(korijen);
	return 0;
}
