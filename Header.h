#ifndef HEADER_H
#define HEADER_H

#include <iostream>
#include <vector>

using namespace std;
// Struktura reprezentujaca studenta
struct Student 
{
	string imie;	//Imie studenta
	string nazwisko;	//Nazwisko studenta
	vector<vector<int> >oceny;	//Wektor przechowujacy oceny studenta
};
// Struktura reprezentujaca grupe studentow
struct Grupa 
{
	int numer_grupy;	// Numer grupy	
	vector<Student> studenci;	// Wektor przechowujacy studentow w grupie
	vector<string> przedmioty;	// Wektor przechowujacy przedmioty w grupie	
};
// Struktura reprezentujaca raport studenta
struct studRaport
{
	float srednia;	// Srednia ocen studenta
	Student student;	// Informacje o studencie
};


/**
 * @brief Funkcja odczytujaca dane z wiersza polecen
 *
 *Funkzja prawdza rowniez, czy plik zostal poprawnie otwarty.
 *
 * @param argc Liczba argumentow wiersza polecen.
 * @param argv Tablica zawierajaca argumenty wiersza polecen.
 * @param grupy Wektor grup, do ktorego wczytane zostana dane.
 * @return true jesli wczytanie danych powiodlo sie, w przeciwnym razie false.
 */
bool odczyt(int argc, char* argv[], vector<Grupa>& grupy);

/**
 * @brief Funkcja wczytujaca dane z pliku tekstowego do struktur danych.
 *
 * Funkcja wczytuje dane z podanego pliku tekstowego i wczytuje je do struktur danych,
 * takich jak grupy i studenci. Sprawdza rowniez, czy plik zostal poprawnie otwarty.
 *
 * @param grupy Wektor grup, do ktorego wczytane zostana dane.
 * @param fileName Nazwa pliku tekstowego, z ktorego maja zostac wczytane dane.
 * @return true jesli odczytanie pliku powiodlo sie, w przeciwnym razie false.
 */
 bool wczytaj(vector<Grupa>& grupy, string fileName);
 
 /**
 * @brief Funkcja wyswietlajaca informacje o grupach i studentach.
 *
 * Funkcja wyswietla informacje o numerach grup, nazwach przedmiotow oraz imionach,
 * nazwiskach i ocenach studentow przypisanych do kazdej grupy.
 *
 * @param grupy Wektor grup, ktorych informacje zostana wyswietlone.
 */
void wyswietl(vector<Grupa>& grupy);

/**
 * @brief Funkcja generujaca raport dla danej grupy na podstawie numeru grupy.
 *
 * Funkcja generuje raport zawierajacy informacje o liczbie studentow w grupie,
 * srednich ocenach z przedmiotow w grupie, srednich ocenach studentow w grupie
 * oraz studentcie z najwyzsza srednia ocen.
 *
 * @param grupy Wektor grup, w ktorym bedzie wyszukiwana grupa do wygenerowania raportu.
 * @param numerGrupy Numer grupy, dla ktorej ma zostac wygenerowany raport.
 * @return Wartosc true, jesli raport zostal wygenerowany poprawnie, w przeciwnym razie false.
 */
bool raportGrup(vector<Grupa>& grupy, const string& numerGrupy);

/**
 * @brief Funkcja porownujaca pary (srednia ocen, student) na podstawie sredniej oceny.
 * 
 * Porownuje dwie pary na podstawie sredniej oceny.
 * 
 * @param a Pierwsza para do porownania.
 * @param b Druga para do porownania.
 * @return true jesli srednia ocena pary 'a' jest wieksza niz srednia ocena pary 'b', w przeciwnym razie false.
 */
bool porownaj(const pair<float, Student>& a, const pair<float, Student>& b);

/**
 * @brief Funkcja generujaca raport dla danego studenta na podstawie imienia i nazwiska.
 * 
 * Generuje raport zawierajacy informacje o studencie: imie, nazwisko, numer grupy, oceny z poszczegolnych przedmiotow,
 * srednia ocen studenta oraz jego pozycje w grupie pod wzgledem sredniej oceny.
 * 
 * @param grupy Wektor zawierajacy wszystkie grupy studentow.
 * @param studenci Wektor zawierajacy wszystkich studentow.
 * @param imie Imie studenta.
 * @param nazwisko Nazwisko studenta.
 * @return true jesli raport zostal wygenerowany pomyslnie, w przeciwnym razie false.
 */
bool raportStudent(vector<Grupa>& grupy, vector<Student>& studenci, string imie, string nazwisko);

/**
 * @brief Funkcja generujaca raport dla danego przedmiotu we wszystkich grupach.
 * 
 * Generuje raport zawierajacy informacje o danym przedmiocie w kazdej z grup:
 * numer grupy, srednia ocen, maksymalna ocene oraz minimalna ocene.
 * Oblicza rowniez srednia ocen ogolna z danego przedmiotu.
 * 
 * @param grupy Wektor zawierajacy wszystkie grupy studentow.
 * @param przedmiot Nazwa przedmiotu, dla ktorego ma zostac wygenerowany raport.
 * @return true jesli raport zostal wygenerowany pomyslnie, w przeciwnym razie false.
 */
bool raportPrzedmiot(vector<Grupa>& grupy, string przedmiot);

// Deklaracja funkcji dodajStudenta wraz z dokumentacja
/**
 * @brief Dodaje nowego studenta do grupy.
 *
 * Funkcja dodaje nowego studenta do grupy o podanym numerze. 
 * Sprawdza, czy grupa istnieje oraz czy nie jest pelna. 
 * Jesli student o podanym imieniu i nazwisku juz istnieje w grupie, 
 * nie zostanie dodany. 
 *
 * @param grupy Wektor grup, do ktorego dodawany bedzie student.
 * @param imie Imie dodawanego studenta.
 * @param nazwisko Nazwisko dodawanego studenta.
 * @param numerGrupy Numer grupy, do ktorej dodawany bedzie student.
 * @return true jesli dodanie studenta powiodlo sie, w przeciwnym razie false.
 */
bool dodajStudenta(vector<Grupa>& grupy, string imie, string nazwisko, const string& numerGrupy);

/**
 * @brief Funkcja usuwajaca studenta z grupy.
 * 
 * Usuwa studenta o podanym imieniu i nazwisku z grupy. 
 * Sprawdza takze, czy grupa ma wystarczajaca liczbe studentow (minimum 5).
 * 
 * @param grupy Wektor zawierajacy wszystkie grupy studentow.
 * @param imie Imie studenta do usuniecia.
 * @param nazwisko Nazwisko studenta do usuniecia.
 * @return true jesli student zostal pomyslnie usuniety, w przeciwnym razie false.
 */
 bool usunStudenta(vector<Grupa>& grupy, string imie, string nazwisko);
 
 /**
 * @brief Funkcja dodajaca ocene studentowi z danego przedmiotu.
 * 
 * Funkcja dodaje ocene studentowi o podanym imieniu i nazwisku z danego przedmiotu.
 * 
 * @param grupy Wektor zawierajacy wszystkie grupy studentow.
 * @param imie Imie studenta, ktoremu ma byc dodana ocena.
 * @param nazwisko Nazwisko studenta, ktoremu ma byc dodana ocena.
 * @param przedmiot Nazwa przedmiotu, do ktorego ma byc dodana ocena.
 * @param ocenka Ocena do dodania.
 * @return true jesli ocena zostala pomyslnie dodana, w przeciwnym razie false.
 */
bool dodajOcene(vector<Grupa>& grupy, const string& imie, const string& nazwisko, const string& przedmiot, const string& ocenka);

/**
 * @brief Funkcja usuwajaca ocene studentowi z danego przedmiotu.
 * 
 * Funkcja usuwa ocene studentowi o podanym imieniu i nazwisku z danego przedmiotu.
 * 
 * @param grupy Wektor zawierajacy wszystkie grupy studentow.
 * @param imie Imie studenta, ktorego ocena ma byc usunieta.
 * @param nazwisko Nazwisko studenta, ktorego ocena ma byc usunieta.
 * @param przedmiot Nazwa przedmiotu, z ktorego ma byc usunieta ocena.
 * @param ocenka Ocena do usuniecia.
 * @return true jesli ocena zostala pomyslnie usunieta, w przeciwnym razie false.
 */
bool usunOcene(vector<Grupa>& grupy, string imie, string nazwisko, string przedmiot, const string& ocenka);

/**
 * @brief Funkcja edytujaca ocene studenta z danego przedmiotu.
 * 
 * Funkcja zmienia ocene studenta o podanym imieniu i nazwisku z danego przedmiotu
 * z wartosci starej na wartosc nowa.
 * 
 * @param grupy Wektor zawierajacy wszystkie grupy studentow.
 * @param imie Imie studenta, ktorego ocena ma byc zmieniona.
 * @param nazwisko Nazwisko studenta, ktorego ocena ma byc zmieniona.
 * @param przedmiot Nazwa przedmiotu, z ktorego ma byc zmieniona ocena.
 * @param staraOcenaStr Ocena do zmiany.
 * @param nowaOcenaStr Nowa wartosc oceny.
 * @return true jesli ocena zostala pomyslnie zmieniona, w przeciwnym razie false.
 */
bool edytujOcene(vector<Grupa>& grupy, const string& imie, const string& nazwisko, const string& przedmiot, const string& staraOcenaStr, const string& nowaOcenaStr);

/**
 * @brief Funkcja przenoszaca studenta z jednej grupy do drugiej.
 * 
 * Funkcja przenosi studenta o podanym imieniu i nazwisku z jednej grupy o numerze `nrGrupyZ`
 * do drugiej grupy o numerze `nrGrupyDo`.
 * 
 * @param grupy Wektor zawierajacy wszystkie grupy studentow.
 * @param nrGrupyZ Numer grupy, z ktorej ma byc przeniesiony student.
 * @param nrGrupyDo Numer grupy, do ktorej ma byc przeniesiony student.
 * @param imie Imie studenta do przeniesienia.
 * @param nazwisko Nazwisko studenta do przeniesienia.
 */
void przeniesStudenta(vector<Grupa>& grupy, int nrGrupyZ, int nrGrupyDo, const string& imie, const string& nazwisko);

/**
 * @brief Funkcja dodajaca nowa grupe, przedmioty oraz studenta.
 * 
 * Funkcja dodaje nowa grupe o numerze kolejnym po ostatniej istniejacej grupie, 
 * jesli takowa istnieje, lub o numerze 1, jesli nie ma zadnych grup. Do nowej grupy 
 * zostaja skopiowane przedmioty z istniejacej grupy o numerze `numerGrupy`. Nastepnie 
 * dodawany jest nowy student o podanym imieniu i nazwisku.
 * 
 * @param grupy Wektor zawierajacy wszystkie grupy studentow.
 * @param imie Imie nowego studenta.
 * @param nazwisko Nazwisko nowego studenta.
 * @param numerGrupy Numer grupy, z ktorej maja byc skopiowane przedmioty do nowej grupy.
 * @return true jesli operacja dodawania zakonczyla sie sukcesem, w przeciwnym razie false.
 */
bool dodajGrupe(vector<Grupa>& grupy, const string& imie, const string& nazwisko, const string& numerGrupyZ);

/**
 * @brief Funkcja usuwajaca grupe z listy grup oraz przenoszaca studentow do innych grup.
 * 
 * Funkcja usuwa grupe o numerze podanym przez uzytkownika z listy grup. Nastepnie przenosi
 * wszystkich studentow z usunietej grupy do innych grup, ktore maja dostepne miejsca.
 * 
 * @param grupy Wektor zawierajacy wszystkie grupy studentow.
 * @param numerGrupy Numer grupy, ktora uzytkownik chce usunac.
 * @return true jesli operacja usuwania zakonczyla sie sukcesem, w przeciwnym razie false.
 */
bool usunGrupe(vector<Grupa>& grupy, const string& numerGrupy);

/**
 * @brief Funkcja porownujaca dwa obiekty Student.
 * 
 * Funkcja porownuje dwa obiekty Student pod katem rownosci ich pol imie i nazwisko.
 * 
 * @param s1 Pierwszy obiekt Student do porownania.
 * @param s2 Drugi obiekt Student do porownania.
 * @return true jesli obiekty sa identyczne pod wzgledem imienia i nazwiska, w przeciwnym razie false.
 */
bool operator==(const Student& s1, const Student& s2);

/**
 * @brief Funkcja podsumowujaca semestr, usuwajaca studentow z grupy na podstawie kryteriow.
 * 
 * Funkcja iteruje przez wszystkie grupy w wektorze grup, analizujac oceny studentow.
 * Jesli student nie ma ocen z danego przedmiotu lub jego srednia ocen jest mniejsza niz 3.0,
 * zostaje usuniety z grupy.
 * 
 * @param grupy Wektor grup, ktorych semestr ma zostac podsumowany.
 * @return Zwraca true, jesli operacja zakonczyla sie sukcesem, w przeciwnym razie false.
 */
 bool podsumowanieSemestru(vector<Grupa>& grupy);
 
 /**
 * @brief Funkcja wyrowujaca liczbe grup w zaleznosci od liczby studentow.
 * 
 * Funkcja sprawdza, czy liczba grup jest rowna maksymalnej liczbie grup, ktora moze pomiescic
 * wszystkich studentow, czyli liczbie studentow podzielonej przez maksymalna liczbe studentow w grupie (20).
 * Jesli liczba grup jest wieksza od maksymalnej, usuwa nadmiarowe grupy i przenosi studentow do innych grup.
 * Jesli liczba grup jest mniejsza od maksymalnej, dodaje nowe grupy i przenosi studentow do nich lub tworzy nowe grupy,
 * jesli wszystkie grupy sa pelne.
 * 
 * @param grupy Wektor grup, na ktorych przeprowadzane sa dzialania.
 * @return true, jesli operacja wyrownania liczby grup zakonczyla sie pomyslnie, w przeciwnym razie false.
 */
bool wyrownajLiczbeGrup(vector<Grupa>& grupy);

/**
 * @brief Funkcja zapisujaca zmiany w grupach do pliku.
 * 
 * Funkcja zapisuje informacje o grupach, przedmiotach i studentach do wskazanego pliku.
 * 
 * @param grupy Wektor grup, ktorych dane maja byc zapisane.
 * @param nazwaPliku Nazwa pliku, do ktorego maja byc zapisane dane.
 * @return true, jesli zapis danych zakonczyl sie pomyslnie, w przeciwnym razie false.
 */
bool zapis(vector<Grupa>& grupy, string nazwaPliku);

/**
*@brief Funkcja main zawierajaca menu
*
* Funkcja po prawidlowym odczytaniu pliku wyswietla opcje wyboru do roznych opcji i wywoluje wybrana funkcje
* @return true jesli odczyt powiodl sie, w przeciwnym razie false.
*/
int main(int argc, char* argv[]);

#endif // HEADER_H
