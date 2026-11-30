#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

typedef struct Artikl {
	char naziv[100];
	double cijena;
	int kolicina;
	struct Artikl* next; //pokazivac na sljedeci artikl
} Artikl;

typedef struct Racun {
	char datum[11];
	Artikl artiklhead; //pocetak liste artikala
	struct Racun* next; //pokazivac na sljedeci racun
} Racun;

//uklanja razmake, tabove i znakove novog reda
void trim_newline(char* str) {
	size_t len = strlen(str);
	while (len > 0 && isspace((unsigned char)str[len - 1])) {
		str[--len] = '\0';
	}
}

//usporeduje dva naziva artikla
int samename(const char* a, const char* b) {
	while (*a != '\0' && *b != '\0') {
		if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) { //pretvara oba znaka u mala slova
			return 0;
		}
		a++;
		b++;
	}
	return *a == *b;
}

//umecemo artikl u vezanu listu zadanog racuna sortirano abecedno
int dodajArtikl(Racun* racun, const char* naziv, int kolicina, double cijena) {
	Artikl* novi = (Artikl*)malloc(sizeof(Artikl));
	if (novi == NULL) return -1;

	strncpy(novi->naziv, naziv, sizeof(novi->naziv) - 1);  //pazimo na kapacitet polja naziv (100)
	novi->naziv[sizeof(novi->naziv) - 1] = '\0';
	novi->kolicina = kolicina;
	novi->cijena = cijena;
	novi->next = NULL;

	Artikl* curr = &racun->artiklhead;
	while (curr->next != NULL && strcmp(curr->next->naziv, naziv) < 0) { //idemo od dummy elementa do iduceg sve dok je manji abecedno
		curr = curr->next;
	}
	novi->next = curr->next;
	curr->next = novi;
	return 0;
}

void dodajRacun(Racun* head, Racun* novi) { //umecemo cvor racuna u glavnu vezanu listu sortiranu po datumu
	Racun* curr = head;
	while (curr->next != NULL && strcmp(curr->next->datum, novi->datum) <= 0) { //zbog formata pazimo na poredak
		curr = curr->next;
	}
	novi->next = curr->next; //ubacujemo novi racun na nadjeno mjesto
	curr->next = novi;
}

//brise i oslobada dinamicki alocirane elemente iz liste
void obrisiArtikle(Artikl* head) {
	Artikl* curr = head->next; //prvi stvarni element iza dummya
	while (curr != NULL) {
		Artikl* next = curr->next; //pamtimo sljedeci prije neg izbrisemo ovaj element
		free(curr);
		curr = next;
	}
	head->next = NULL;
}

//brise sve racune i oslobada svu zauzetu memoriju
void oslobodiMemoriju(Racun* head) {
	Racun* curr = head->next; //prvi stvarni element
	while (curr != NULL) {
		Racun* next = curr->next; //pamtimo sljedeci
		obrisiArtikle(&curr->artiklhead); //prvo brisemo podlistu artikala tog racuna
		free(curr);
		curr = next;
	}
	head->next = NULL;
}

//cita datoteku racuna i gradi cvor, pa dodaje racun u listu
int ucitajRacun(const char* putanja_datoteke, Racun* head) {
	FILE* fp = fopen(putanja_datoteke, "r");
	if (fp == NULL) return -1;

	Racun* novi = (Racun*)malloc(sizeof(Racun));
	if (novi == NULL) {
		fclose(fp);
		return -1;
	}
	novi->artiklhead.next = NULL;
	novi->next = NULL;

	char linija[256];
	//prvi redak u datoteci je datum
	if (fgets(linija, sizeof(linija), fp) == NULL) {
		fclose(fp);
		free(novi);
		return -1;
	}
	strncpy(novi->datum, linija, sizeof(novi->datum) - 1);
	novi->datum[sizeof(novi->datum) - 1] = '\0';
	//svaki iduci redak je artikl: naziv, kolicina, cijena
	while (fgets(linija, sizeof(linija), fp) != NULL) {
		trim_newline(linija); //
		if (linija[0] == '\0') continue;

		char naziv[100];
		int kolicina;
		double cijena;
		if (sscanf(linija, " %99[^,], %d, %lf", naziv, &kolicina, &cijena) != 3) {
			obrisiArtikle(&novi->artiklhead);
			fclose(fp);
			free(novi);
			return -1;
		}

		trim_newline(naziv); //micemo razmake na kraju naziva
		if (dodajArtikl(novi, naziv, kolicina, cijena) != 0) {
			obrisiArtikle(&novi->artiklhead);
			fclose(fp);
			free(novi);
			return -1;
		}
	}
	if (ferror(fp)) {
		obrisiArtikle(&novi->artiklhead);
		fclose(fp);
		free(novi);
		return -1;
	}
	fclose(fp);
	dodajRacun(head, novi); // ubacujemo racun u sortiranu listu 
	return 0;
}

int ucitajRacune(const char* popis_datoteka, Racun* head) { //cita popis imena racuna iz datoteke racuni.txt i ucitava ih
	FILE* fp = fopen(popis_datoteka, "r");
	if (fp == NULL) return -1;

	char nazivdatoteke[100];
	while (fgets(nazivdatoteke, sizeof(nazivdatoteke), fp) != NULL) {
		trim_newline(nazivdatoteke);
		if (nazivdatoteke[0] == '\0') continue;

		if (ucitajRacun(nazivdatoteke, head) != 0) {
			fclose(fp);
			return -1;
		}
	}
	if (ferror(fp)) {
		fclose(fp);
		return -1;
	}
	fclose(fp);
	return 0;
}

//ispisujemo sve ucitane racune i njihove artikle
void ispisiRacune(const Racun* head) {
	printf("\n--- Sortirani racuni i artikli ---\n");
	const Racun* r = head->next;
	while (r != NULL) {
		printf("Datum: %s\n", r->datum);
		const Artikl* a = r->artiklhead.next;
		if (a == NULL) {
			printf("Nema artikala\n");
		} 
		while (a != NULL) {
			printf(" -%-20s | kolicina: %3d | cijena: %.2f\n", a->naziv, a->kolicina, a->cijena);
			a = a->next;
		}
		r = r->next;
	}
	printf("----------\n");
}

//racuna ukupnu kolicinu i potroseni novac na odredeni artikl iz racuna u zadanom periodu
void upitArtikl(const Racun* head, const char* trazeni_artikl, const char* od_datum, const char* do_datum) {
	int ukupnakolicina = 0;
	double ukupnopotroseno = 0.0;

	for (const Racun* r = head->next; r != NULL; r = r->next) {
		if (strcmp(r->datum, od_datum) < 0) continue;
		if (strcmp(r->datum, do_datum) > 0) break;

		for (const Artikl* a =r->artiklhead.next; a != NULL; a = a->next) {
			if (samename(a->naziv, trazeni_artikl)) {
				ukupnakolicina += a->kolicina;
				ukupnopotroseno += a->kolicina * a->cijena;
			}
		}
	}
	printf("\nRezultat upita za artikl '%s' u razdoblju [%s...%s]:\n", trazeni_artikl, od_datum, do_datum);
	printf("Ukupna kupljena kolicina: %d\n", ukupnakolicina);
	printf("Ukupno potroseno novca: %.2f\n", ukupnopotroseno);
}

int main(void) {
	Racun head = { 0 };
	if (ucitajRacune("racuni.txt", &head) != 0) { //ucitavanje racuna
		printf("Greska pri ucitavanju racuna\n");
		oslobodiMemoriju(&head);
		return -1;
	}

	ispisiRacune(&head); //ispis sortiranih racuna
	char nazivartikla[100];
	char od_datum[11];
	char do_datum[11];

	printf("\nUnesite naziv artikla: "); //unos trazenog artikla
	if (fgets(nazivartikla, sizeof(nazivartikla), stdin) == NULL) {
		oslobodiMemoriju(&head);
		return -1;
	}
	trim_newline(nazivartikla);

	printf("Unesite pocetni datum (YYYY-MM-DD): "); //unos pocetnog datuma
	if (scanf("%10s", od_datum) != 1) {
		oslobodiMemoriju(&head);
		return -1;
	}
	printf("Unesite zavrsni datum (YYYY-MM-DD): "); //unos krajnjeg datuma
	if (scanf("%10s", do_datum) != 1) {
		oslobodiMemoriju(&head);
		return -1;
	}
	if (strcmp(od_datum, do_datum) > 0) { //u slucaju da se zamijeni redoslijed datuma
		char tmp[11];
		strcpy(tmp, od_datum);
		strcpy(od_datum, do_datum);
		strcpy(do_datum, tmp);
	}
	upitArtikl(&head, nazivartikla, od_datum, do_datum); //ispis rezultata
	oslobodiMemoriju(&head); //oslobadanje kompletne memorije
	return 0;
}
