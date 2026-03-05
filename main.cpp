/**
@file main.cpp
*/

#include "Header.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <iostream>
#include <list>
#include <iterator>
#include <cctype>
#include <stdexcept>
#include <cmath>
#include <numeric>

using namespace std;

/* Tylko prototypy funkcji */
bool odczyt(int argc, char* argv[], vector<Grupa>& grupy);
bool wczytaj(vector<Grupa>& grupy, string fileName);
void wyswietl(vector <Grupa>& grupy);


/* Definicje funkcji */
bool odczyt(int argc, char* argv[], vector<Grupa>& grupy)
{
    string fileName = "";
    string fileGroup = "";
    string nrGrupy = "";
    string fileStudent = "";
    string imie;
    string nazwisko;
    string filePrzedmiot = "";
    string nazwaPrzedmiotu = "";

    int i;
    for (i = 0; i < argc; ++i)
    {
        string a = argv[i];
        if (a == "-i")
        {
            if(argc > i + 1)
            fileName = argv[i + 1];
        }
       
    }
    if (fileName == "")
    {
        cout << "Brak definicji pliku bazowego" << endl;
        return 0;
	}
    else
    {
        if (!wczytaj(grupy, fileName))
        {
            cout << "Otwarcie pliku bazowego nie powiodlo sie" << endl;
            return 0;
        }
        else
        {
            // jesli udalo sie wczytac dane z pliku bazowego 
           
            // obsluga wyswietlania konsolowego 
            for (i = 0; i < argc; ++i)
            {
                string a = argv[i];
                if (a == "-c")
                {
                    wyswietl(grupy);
                }
            }   
        }
    }
}
// Funkcja wczytujaca dane z pliku tekstowego do struktur danych
bool wczytaj(vector<Grupa>& grupy, string fileName) 
{
	// Otwarcie pliku do odczytu
    ifstream plik(fileName);
    if (!plik) {
        cerr << "Nie udalo sie otworzyc pliku." << endl;// Wyswietlenie komunikatu o bledzie
        return false;// Zwrocenie wartosci false w przypadku niepowodzenia otwarcia pliku
    }

    string line;
    // Petla wczytujaca dane z pliku linia po linii
    while (getline(plik, line)) {
    	// Sprawdzenie, czy linia zawiera informacje o grupie
        if (line.find("Grupa") != string::npos) {
            Grupa grupa;
            // Wczytanie numeru grupy
            grupa.numer_grupy = stoi(line.substr(line.find(" ") + 1));

            // Wczytanie przedmiotow dla danej grupy
            getline(plik, line);
            stringstream ss(line);
            string przedmiot;
            while (ss >> przedmiot) {
                grupa.przedmioty.push_back(przedmiot);// Dodanie przedmiotu do wektora przedmiotow grupy
            }

            // Wczytanie danych studentow
            while (getline(plik, line) && !line.empty()) {
                Student student;
                stringstream ss(line);
                ss >> student.imie >> student.nazwisko;

                // Wczytanie ocen dla kazdego przedmiotu
                for (const auto& przedmiot : grupa.przedmioty) {
                    getline(plik, line);
                    stringstream ss_oceny(line);
                    vector<int> oceny;
                    int ocena;
                    while (ss_oceny >> ocena) {
                        oceny.push_back(ocena);// Dodanie oceny do wektora ocen studenta
                    }
                    student.oceny.push_back(oceny);// Dodanie wektora ocen do wektora ocen dla danego studenta
                }

                // Dodanie studenta do grupy
                grupa.studenci.push_back(student);
            }

            // Dodanie grupy do wektora grup
            grupy.push_back(grupa);
        }
    }

    plik.close();
    return true;
}
// Funkcja wyswietlajaca informacje o grupach i studentach
void wyswietl(vector <Grupa>& grupy)
{
    // Przechodzenie przez wszystkie grupy w wektorze grup
    for (int i = 0; i < grupy.size(); i++)
    {   
	// Wyswietlenie numeru grupy    
        cout << "Nr grupy = " << grupy[i].numer_grupy << endl;
       // Przechodzenie przez wszystkie przedmioty w danej grupie
        for (int k = 0; k < grupy[i].przedmioty.size(); k++)
        {
        	// Wyswietlenie nazwy przedmiotu
            cout << "Przedmiot = " << grupy[i].przedmioty[k] << endl;
        }
       // Przechodzenie przez wszystkich studentow w danej grupie
        for (int j = 0; j < grupy[i].studenci.size(); j++)
        {
        	// Wyswietlenie imienia i nazwiska studenta
            cout << "Imie = " << grupy[i].studenci[j].imie << " Nazwisko = " << grupy[i].studenci[j].nazwisko << endl;

           // Przechodzenie przez wszystkie oceny danego studenta
            for (int m = 0; m < grupy[i].studenci[j].oceny.size(); m++)
            {
                for (int p = 0; p < grupy[i].studenci[j].oceny[m].size(); p++)
                {
                	// Wyswietlenie oceny
                    cout << "Ocena = " << grupy[i].studenci[j].oceny[m][p] << ", ";
                }
                cout << endl; // Nowa linia po wyswietleniu wszystkich ocen danego studenta
            }
        }
    }
}
// Funkcja generujaca raport dla danej grupy na podstawie numeru grupy
bool raportGrup(vector<Grupa>& grupy, const string& numerGrupy) {
    try {
        int nrGrupy = stoi(numerGrupy);// Konwersja numeru grupy na liczbe calkowita
		// Przeszukiwanie grup w poszukiwaniu podanej grupy
        for (auto& grupa : grupy) {
            if (nrGrupy == grupa.numer_grupy) {
                cout << "Liczba studentow w grupie : " << grupa.studenci.size() << endl;// Wyswietlenie liczby studentow w grupie

                // Obliczenie srednich ocen z przedmiotow dla kazdego studenta
                vector<float> sredniePrzedmiotow(grupa.przedmioty.size(), 0.0f);// Wektor przechowujacy srednie ocen z przedmiotow dla kazdego studenta
                vector<int> liczbaOcenPrzedmiotow(grupa.przedmioty.size(), 0);// Wektor przechowujacy liczbe ocen dla kazdego przedmiotu
                for (auto& student : grupa.studenci) {
                    for (size_t i = 0; i < grupa.przedmioty.size(); ++i) {
                        float sumaOcen = accumulate(student.oceny[i].begin(), student.oceny[i].end(), 0.0f);// Sumowanie ocen z danego przedmiotu
                        int liczbaOcen = student.oceny[i].size();// Liczba ocen z danego przedmiotu
                        if (liczbaOcen > 0) {
                            sredniePrzedmiotow[i] += sumaOcen / liczbaOcen;// Dodanie sredniej oceny z przedmiotu do wektora
                            liczbaOcenPrzedmiotow[i]++;// Zwiekszenie licznika ocen dla danego przedmiotu
                        }
                    }
                }

                // Obliczenie srednich ocen z przedmiotow w grupie
                cout << "Srednie oceny z przedmiotow w grupie:" << endl;
                for (size_t i = 0; i < grupa.przedmioty.size(); ++i) {
                    if (liczbaOcenPrzedmiotow[i] > 0) {
                        float sredniaPrzedmiotu = sredniePrzedmiotow[i] / liczbaOcenPrzedmiotow[i];// Obliczenie sredniej oceny z przedmiotu
                        cout << grupa.przedmioty[i] << ": " << setprecision(3) << sredniaPrzedmiotu << endl;
                    } else {
                        cout << grupa.przedmioty[i] << ": Brak ocen" << endl;
                    }
                }

                // Obliczenie srednich ocen studentow w grupie
                cout << "Srednie oceny studentow w grupie:" << endl;
                for (auto& student : grupa.studenci) {
                    float sumaSrednich = 0.0f;// Suma srednich ocen studenta
                    int liczbaSrednich = 0;// Liczba srednich ocen studenta
                    for (const auto& oceny : student.oceny) {
                        float sredniaPrzedmiotu = (oceny.size() > 0) ? (accumulate(oceny.begin(), oceny.end(), 0.0f) / oceny.size()) : 0.0f;// Obliczenie sredniej oceny z przedmiotu
                        sumaSrednich += sredniaPrzedmiotu;
                        liczbaSrednich++;
                    }
                    if (liczbaSrednich > 0) {
                        float sredniaStudenta = sumaSrednich / liczbaSrednich;
                        cout << student.imie << " " << student.nazwisko << ": " << setprecision(3) << sredniaStudenta << endl;
                    } else {
                        cout << student.imie << " " << student.nazwisko << ": Brak ocen" << endl;
                    }
                }

                // Znalezienie i wypisanie studenta z najwyzsza srednia
                float maxSrednia = -1;
                Student studentZMaxSrednia;
                for (const auto& student : grupa.studenci) {
                    float sumaOcen = 0;
                    int liczbaPrzedmiotow = 0;
                    for (const auto& przedmiot : student.oceny) {
                        sumaOcen += accumulate(przedmiot.begin(), przedmiot.end(), 0);// Sumowanie ocen
                        liczbaPrzedmiotow += przedmiot.size();// Zliczanie przedmiotow
                    }
                    float srednia = (liczbaPrzedmiotow > 0) ? (sumaOcen / liczbaPrzedmiotow) : 0;// Obliczenie sredniej ocen
                    if (srednia > maxSrednia) {
                        maxSrednia = srednia;
                        studentZMaxSrednia = student;// Aktualizacja studenta z najwyzsza srednia
                    }
                }

                cout << "Student z najwyzsza srednia: " << studentZMaxSrednia.imie << " " << studentZMaxSrednia.nazwisko << " - " << maxSrednia << endl;

                return true;// Zwrocenie wartosci true w przypadku poprawnego wygenerowania raportu dla grupy
            }
        }
        cerr << "Grupa o podanym numerze nie istnieje." << endl;
        return false;
    } catch (const std::invalid_argument& e) {
        cerr << "Blad: Numer grupy musi byc liczba." << endl;
        return false;
    } catch (const exception& e) {
        cerr << "Wystapil blad: " << e.what() << endl;
        return false;
    }
}

// Funkcja porownujaca pare (srednia ocen, student) na podstawie sredniej oceny
bool porownaj(const pair<float, Student>& a, const pair<float, Student>& b) {
    return a.first > b.first; // Porownanie po pierwszym elemencie pary (czyli po sredniej ocen)
}
// Funkcja generujaca raport dla danego studenta na podstawie imienia i nazwiska
bool raportStudent(vector<Grupa>& grupy, vector<Student>& studenci, string imie, string nazwisko)
{
    for (auto grupa : grupy)
    {
        // Znalezienie studenta o podanym imieniu i nazwisku w danej grupie
        for (auto student : grupa.studenci)
        {
            if (student.imie == imie && student.nazwisko == nazwisko)
            {
                cout << "Imie: " << student.imie << endl;
                cout << "Nazwisko: " << student.nazwisko << endl;
                cout << "Numer grupy: " << grupa.numer_grupy << endl;

                // Wypisanie ocen studenta z kazdego przedmiotu
                cout << "Oceny studenta: " << endl;
                for (int i = 0; i < grupa.przedmioty.size(); ++i)
                {
                    cout << grupa.przedmioty[i] << ": ";
                    for (int j = 0; j < student.oceny[i].size(); ++j)
                    {
                        cout << student.oceny[i][j] << " ";
                    }
                    cout << endl;
                }

                // Obliczenie sredniej ocen studenta na podstawie srednich ocen z przedmiotow
                float sumaSrednichOcen = 0.0;
                int liczbaPrzedmiotow = 0;

                for (int i = 0; i < student.oceny.size(); ++i)
                {
                    float sumaOcenPrzedmiotu = 0.0;
                    int liczbaOcenPrzedmiotu = 0;

                    for (int j = 0; j < student.oceny[i].size(); ++j)
                    {
                        sumaOcenPrzedmiotu += student.oceny[i][j];
                        liczbaOcenPrzedmiotu++;
                    }

                    if (liczbaOcenPrzedmiotu > 0)
                    {
                        float sredniaOcenaPrzedmiotu = sumaOcenPrzedmiotu / liczbaOcenPrzedmiotu;
                        sumaSrednichOcen += sredniaOcenaPrzedmiotu;
                        liczbaPrzedmiotow++;
                    }
                }

                // Obliczenie sredniej ocen studenta na podstawie srednich ocen z przedmiotow
                float sredniaOcenStudenta = (liczbaPrzedmiotow > 0) ? (sumaSrednichOcen / liczbaPrzedmiotow) : 0;

                // Wypisanie sredniej ocen studenta
                cout << "Srednia ocen studenta: " << setprecision(3) << sredniaOcenStudenta << endl;

                // Wyszukanie pozycji studenta w grupie pod wzgledem sredniej oceny
                int pozycja = 1;
                for (auto& s : grupa.studenci)
                {
                    float sredniaOcenaPorownywana = 0.0;
                    int liczbaPrzedmiotowPorownywana = 0;

                    for (int i = 0; i < s.oceny.size(); ++i)
                    {
                        float sumaOcenPrzedmiotu = 0.0;
                        int liczbaOcenPrzedmiotu = 0;

                        for (int j = 0; j < s.oceny[i].size(); ++j)
                        {
                            sumaOcenPrzedmiotu += s.oceny[i][j];
                            liczbaOcenPrzedmiotu++;
                        }

                        if (liczbaOcenPrzedmiotu > 0)
                        {
                            float sredniaOcenaPrzedmiotu = sumaOcenPrzedmiotu / liczbaOcenPrzedmiotu;
                            sredniaOcenaPorownywana += sredniaOcenaPrzedmiotu;
                            liczbaPrzedmiotowPorownywana++;
                        }
                    }

                    float sredniaOcenaStudentaPorownywana = (liczbaPrzedmiotowPorownywana > 0) ? (sredniaOcenaPorownywana / liczbaPrzedmiotowPorownywana) : 0;

                    if (sredniaOcenaStudentaPorownywana > sredniaOcenStudenta)
                        pozycja++;
                }

                // Wypisanie pozycji studenta w grupie pod wzgledem sredniej ocen
                cout << "Pozycja w grupie (pod wzgledem sredniej ocen): " << pozycja << "/" << grupa.studenci.size() << endl;

                // Zakonczenie po znalezieniu studenta
                break;
            }
        }
    }

    return true;
}

// Funkcja generujaca raport dla danego przedmiotu we wszystkich grupach
bool raportPrzedmiot(vector<Grupa>& grupy, string przedmiot) {
    // Zmienna do przechowywania sumy ocen z danego przedmiotu we wszystkich grupach
    float sumaOcenPrzedmiotu = 0.0;

    // Zmienna do przechowywania liczby ocen z danego przedmiotu we wszystkich grupach
    int iloscOcenPrzedmiotu = 0;

    // Zmienna do przechowywania maksymalnej oceny z danego przedmiotu we wszystkich grupach
    int maksOcenaPrzedmiotu = 0;

    // Zmienna do przechowywania minimalnej oceny z danego przedmiotu we wszystkich grupach
    int minOcenaPrzedmiotu = 6;

    // Iteracja przez wszystkie grupy
    for(auto& grupa : grupy) {
        // Znalezienie indeksu przedmiotu w danej grupie
        auto it = find(grupa.przedmioty.begin(), grupa.przedmioty.end(), przedmiot);
        if (it != grupa.przedmioty.end()) {
            int indeksPrzedmiotu = distance(grupa.przedmioty.begin(), it);

            // Zerowanie sumy ocen i liczby ocen dla kazdej grupy
            float sumaOcenGrupy = 0.0;
            int iloscOcenGrupy = 0;

            // Iteracja przez wszystkich studentow w grupie
            for (const auto& student : grupa.studenci) {
                // Zmienna do przechowywania sumy ocen z danego przedmiotu dla danego studenta
                float sumaOcenStudenta = 0.0;

                // Zmienna do przechowywania liczby ocen z danego przedmiotu dla danego studenta
                int iloscOcenStudenta = 0;

                // Iteracja przez oceny danego studenta z danego przedmiotu
                for (auto ocena : student.oceny[indeksPrzedmiotu]) {
                    // Dodanie oceny do sumy ocen dla danego studenta
                    sumaOcenStudenta += ocena;

                    // Inkrementacja liczby ocen dla danego studenta
                    iloscOcenStudenta++;

                    // Aktualizacja maksymalnej oceny z danego przedmiotu dla danej grupy
                    if (ocena > maksOcenaPrzedmiotu)
                        maksOcenaPrzedmiotu = ocena;

                    // Aktualizacja minimalnej oceny z danego przedmiotu dla danej grupy
                    if (ocena < minOcenaPrzedmiotu)
                        minOcenaPrzedmiotu = ocena;
                }

                // Jesli student ma jakiekolwiek oceny z danego przedmiotu
                if (iloscOcenStudenta > 0) {
                    // Dodanie sredniej oceny studenta do sumy ocen z danego przedmiotu dla danej grupy
                    sumaOcenGrupy += sumaOcenStudenta / iloscOcenStudenta;

                    // Inkrementacja liczby ocen z danego przedmiotu dla danej grupy
                    iloscOcenGrupy++;
                }
            }

            // Obliczenie sredniej ocen z danego przedmiotu dla danej grupy
            float sredniaOcenaGrupy = iloscOcenGrupy > 0 ? sumaOcenGrupy / iloscOcenGrupy : 0;

            // Dodanie sredniej oceny z danego przedmiotu dla danej grupy do sumy ocen z danego przedmiotu we wszystkich grupach
            sumaOcenPrzedmiotu += sredniaOcenaGrupy;

            // Inkrementacja liczby ocen z danego przedmiotu we wszystkich grupach
            iloscOcenPrzedmiotu++;
            

            // Wyswietlenie raportu dla danego przedmiotu w danej grupie
            cout << "Przedmiot: " << przedmiot << endl;
            cout << "Numer grupy: " << grupa.numer_grupy << endl;
            cout << "Srednia ocen: " << setprecision(3) << sredniaOcenaGrupy << endl;
            cout << "Maksymalna ocena: " << maksOcenaPrzedmiotu << endl;
            cout << "Minimalna ocena: " << minOcenaPrzedmiotu << endl;
            cout << endl;
        }
        else
        {
            cout << "Przedmiot " << przedmiot << " nie istnieje w grupie " << grupa.numer_grupy << endl;
        }
    }
    // Obliczenie sredniej oceny ogolnej ocen z danego przedmiotu
    		float sredniaOcenaPrzedmiotu = iloscOcenPrzedmiotu > 0 ? sumaOcenPrzedmiotu / iloscOcenPrzedmiotu : 0;
    		cout << "Srednia ocen ogolna z przedmiotu: " << setprecision(3) << sredniaOcenaPrzedmiotu << endl;
    return true;
}

// Funkcja dodajaca studenta do grupy
bool dodajStudenta(vector<Grupa>& grupy, string imie, string nazwisko, const string& numerGrupy)
{
    try {
        int nrGrupy = stoi(numerGrupy);	

        // Sprawdzenie istnienia grupy o podanym numerze
        auto itGrupa = find_if(grupy.begin(), grupy.end(), [nrGrupy](const Grupa& g) {
            return g.numer_grupy == nrGrupy;
        });

        if (itGrupa != grupy.end()) {
            // Znaleziono grupe, sprawdzamy, czy ma wolne miejsce
            if (itGrupa->studenci.size() >= 20) {
                cout << "Grupa jest pelna, nie mozna dodac wiecej studentow." << endl;
                return false;
            }

            // Sprawdzamy, czy student o podanym imieniu i nazwisku juz istnieje w grupie
            auto itStudent = find_if(itGrupa->studenci.begin(), itGrupa->studenci.end(), [imie, nazwisko](const Student& s) {
                return s.imie == imie && s.nazwisko == nazwisko;
            });

            if (itStudent != itGrupa->studenci.end()) {
                cout << "Student o podanym imieniu i nazwisku juz istnieje w grupie." << endl;
                return false;
            }
            // Tworzymy nowego studenta i dodajemy go do grupy
            Student nowyStudent;
            nowyStudent.imie = imie;
            nowyStudent.nazwisko = nazwisko;

            // Inicjalizacja struktury ocen dla nowego studenta
            nowyStudent.oceny.resize(itGrupa->przedmioty.size());

            itGrupa->studenci.push_back(nowyStudent);
            cout << "Dodano studenta " << imie << " " << nazwisko << " do grupy " << nrGrupy << endl;
            return true;
        } else {
            cout << "Grupa o numerze " << nrGrupy << " nie istnieje." << endl;
            return false;
        }
    } catch (const std::invalid_argument& e) {
        cerr << "Blad: Numer grupy musi byc liczba." << endl;
        return false;
    } catch (const exception& e) {
        cerr << "Wystapil blad: " << e.what() << endl;
        return false;
    }
}

// Funkcja usuwajaca studenta z grupy
bool usunStudenta(vector<Grupa>& grupy, string imie, string nazwisko)
{
    for (auto& grupa : grupy)
    {
    	// Sprawdzenie minimalnej liczby studentow
            if (grupa.studenci.size() <= 5)
            {
                cout << "Grupa wymaga minimum 5 studentow." << endl;
                return false;
            }
        for (auto student = grupa.studenci.begin(); student != grupa.studenci.end(); ++student)
        {
            if (student->imie == imie && student->nazwisko == nazwisko)
            {
                grupa.studenci.erase(student);
                cout << "Studenta " << imie << " " << nazwisko << " usunieto" << endl;
                return true;
            }
        }
    }
    cout << "Nie znaleziono studenta o imieniu " << imie << " i nazwisku " << nazwisko << endl;
    return false;
}
// Funkcja dodajaca ocene studentowi z danego przedmiotu
bool dodajOcene(vector<Grupa>& grupy, const string& imie, const string& nazwisko, const string& przedmiot, const string& ocenka)
{
	try
    {
        int ocena = stoi(ocenka);
        // Iteracja przez wszystkie grupy
    for (auto& grupa : grupy) {
    	// Iteracja przez wszystkich studentow w danej grupie
        for (auto& student : grupa.studenci) {
            if (student.imie == imie && student.nazwisko == nazwisko) {
                // Znaleziono studenta, sprawdzamy, czy przedmiot istnieje w grupie
                auto itPrzedmiot = find(grupa.przedmioty.begin(), grupa.przedmioty.end(), przedmiot);
                if (itPrzedmiot != grupa.przedmioty.end()) {
                    // Przedmiot istnieje, dodajemy ocene do aktualnie sprawdzanego przedmiotu dzieki roznicy iteratora i wektora przedmiotow
                    student.oceny[itPrzedmiot - grupa.przedmioty.begin()].push_back(ocena);
                    cout << "Dodano ocene " << ocena << " z przedmiotu " << przedmiot << " studentowi " << imie << " " << nazwisko << endl;
                    return true;
                } else {
                    cout << "Przedmiot " << przedmiot << " nie istnieje w grupie" << endl;
                    return false;
                }
            }
        }
    }
    cout << "Nie znaleziono studenta o imieniu " << imie << " i nazwisku " << nazwisko << endl;
    return false;
     }
        catch (const exception& e)
{
    // Blad ogolny - wypisz komunikat
    cout << "Blad ocena musi byc liczba: " << e.what() << endl;
    return false;
}
}
// Funkcja usuwajaca ocene studentowi z danego przedmiotu
bool usunOcene(vector<Grupa>& grupy, string imie, string nazwisko, string przedmiot, const string& ocenka)
{
	try
    {
        int ocena = stoi(ocenka);
	
    for (auto& grupa : grupy) {
        for (auto& student : grupa.studenci) {
        	// Sprawdzenie, czy aktualny student ma podane imie i nazwisko
            if (student.imie == imie && student.nazwisko == nazwisko) {
                // Znaleziono studenta, sprawdzamy, czy przedmiot istnieje w grupie
                auto itPrzedmiot = find(grupa.przedmioty.begin(), grupa.przedmioty.end(), przedmiot);
                if (itPrzedmiot != grupa.przedmioty.end()) {
                    // Przedmiot istnieje, szukamy oceny i usuwamy ja
                    auto& ocenyPrzedmiotu = student.oceny[itPrzedmiot - grupa.przedmioty.begin()];
                    auto itOcena = find(ocenyPrzedmiotu.begin(), ocenyPrzedmiotu.end(), ocena);
                    if (itOcena != ocenyPrzedmiotu.end()) {
                        ocenyPrzedmiotu.erase(itOcena);
                        cout << "Usunieto ocene " << ocena << " z przedmiotu " << przedmiot << " studentowi " << imie << " " << nazwisko << endl;
                        return true;
                    } else {
                        cout << "Ocena " << ocena << " nie istnieje w przedmiocie " << przedmiot << " dla studenta " << imie << " " << nazwisko << endl;
                        return false;
                    }
                } else {
                    cout << "Przedmiot " << przedmiot << " nie istnieje w grupie dla studenta " << imie << " " << nazwisko << endl;
                    return false;
                }
            }
        }
    }
    cout << "Nie znaleziono studenta o imieniu " << imie << " i nazwisku " << nazwisko << std::endl;
    return false;
}
        catch (const exception& e)
{
    // Blad ogolny - wypisz komunikat
    cout << "Blad ocena musi byc liczba: " << e.what() << endl;
    return false;
}
    
}

//Funkcja edytujaca ocene
bool edytujOcene(vector<Grupa>& grupy, const string& imie, const string& nazwisko, const string& przedmiot, const string& staraOcenaStr, const string& nowaOcenaStr)
{
    try
    {
        int staraOcena = stoi(staraOcenaStr); // zmieniamy zmienne z string na int aby wyrzucic blad kiedy uzytkownik wpisze cos innego
        int nowaOcena = stoi(nowaOcenaStr);

        for (auto& grupa : grupy)
        {
            for (auto& student : grupa.studenci)
            {
            	// Sprawdzenie, czy aktualny student ma podane imie i nazwisko
                if (student.imie == imie && student.nazwisko == nazwisko)
                {
                	// Znaleziono studenta, sprawdzamy, czy przedmiot istnieje w grupie
                    auto itPrzedmiot = find(grupa.przedmioty.begin(), grupa.przedmioty.end(), przedmiot);

                    if (itPrzedmiot != grupa.przedmioty.end())
                    {
                        size_t indexPrzedmiotu = distance(grupa.przedmioty.begin(), itPrzedmiot); //Obliczenie indeksu przedmiotu

                        for (auto& ocena : student.oceny[indexPrzedmiotu])
                        {
                            // Znaleziono ocene, sprawdz czy jest rowna starej
                            if (ocena == staraOcena)
                            {
                                cout << "Zmieniono ocene studenta " << imie << " " << nazwisko << " z przedmiotu " << przedmiot << endl;
                                ocena = nowaOcena;
                                return true;
                            }
                        }

                        // Nie znaleziono oceny o podanej wartosci
                        cout << "Brak oceny " << staraOcena << " dla studenta " << imie << " " << nazwisko << " z przedmiotu " << przedmiot << endl;
                        return false;
                    }
                    else
                    {
                        // Przedmiot nie istnieje w grupie
                        cout << "Przedmiot " << przedmiot << " nie istnieje w grupie" << endl;
                        return false;
                    }
                }
            }
        }

        // Nie znaleziono studenta o podanych imieniu i nazwisku
        cout << "Nie znaleziono studenta o imieniu " << imie << " i nazwisku " << nazwisko << endl;
        return false;
    }
    catch (const exception& e)
{
    // Blad ogolny - wypisz komunikat
    cout << "Blad ocena musi byc liczba: " << e.what() << endl;
    return false;
}
}
//Funkcja przenoszaca studenta z jednej grupy do drugiej
void przeniesStudenta(vector<Grupa>& grupy, int nrGrupyZ, int nrGrupyDo, const string& imie, const string& nazwisko) {
    try {
        if (cin.fail()) {
            cin.clear();  // Resetujemy stan bledu cin
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Oczyszczamy bufor klawiatury
            throw invalid_argument("Numer grupy powinien byc liczba");
        }

        // Szukamy grupy, z ktorej chcemy przeniesc studenta
        auto itGrupaZ = find_if(grupy.begin(), grupy.end(), [nrGrupyZ](const Grupa& g) { return g.numer_grupy == nrGrupyZ; });

        // Szukamy grupy, do ktorej chcemy przeniesc studenta
        auto itGrupaDo = find_if(grupy.begin(), grupy.end(), [nrGrupyDo](const Grupa& g) { return g.numer_grupy == nrGrupyDo; });

        if (itGrupaZ != grupy.end() && itGrupaDo != grupy.end()) {
        	// //Znaleziono obie grupy, sprawdzamy, czy grupa zrodlowa ma co najmniej 5 studentow 
        	if (itGrupaZ->studenci.size() <= 5) {
                throw invalid_argument("Grupa zrodlowa musi miec co najmniej 5 studentow");
            }
            // Znaleziono obie grupy, sprawdzamy, czy grupa docelowa nie jest pelna
            if (itGrupaDo->studenci.size() >= 20) {
                throw overflow_error("Grupa docelowa jest pelna");
            }

            // Szukamy studenta w grupie, z ktorej chcemy przeniesc
            auto itStudent = find_if(itGrupaZ->studenci.begin(), itGrupaZ->studenci.end(),
                                      [imie, nazwisko](const Student& s) { return s.imie == imie && s.nazwisko == nazwisko; });

            if (itStudent != itGrupaZ->studenci.end()) {
                // Student znaleziony, przenosimy do grupy docelowej
                itGrupaDo->studenci.push_back(*itStudent);
                itGrupaZ->studenci.erase(itStudent);
                cout << "Student " << imie << " " << nazwisko << " przeniesiony z grupy " << nrGrupyZ << " do grupy " << nrGrupyDo << endl;
            } else {
                throw invalid_argument("Nie znaleziono studenta w grupie zrodlowej");
            }
        } else {
            throw invalid_argument("Nie znaleziono jednej z grup");
        }

    } catch (const invalid_argument& e) {
        cerr << "Blad: " << e.what() << endl;
    } catch (const overflow_error& e) {
        cerr << "Blad: " << e.what() << endl;
    } catch (const exception& e) {
        cerr << "Wystapil blad: " << e.what() << endl;
    }
}


// Funkcja dodajaca nowa grupe,przedmioty oraz studenta 
bool dodajGrupe(vector<Grupa>& grupy, const string& imie, const string& nazwisko, const string& numerGrupyZ) {
    try {
        int numerGrupy = stoi(numerGrupyZ);  // Konwersja numeru grupy na liczbe

        Grupa nowaGrupa;
        nowaGrupa.numer_grupy = grupy.empty() ? 1 : grupy.back().numer_grupy + 1;  // Numer nowej grupy sprawdzamy bo jak nie ma grup to ma ona nr 1 jezeli istnieja to to numer ostaniej +1

        // Szukanie grupy o podanym numerze
        auto itGrupaZ = find_if(grupy.begin(), grupy.end(), [numerGrupy](const Grupa& g) {
            return g.numer_grupy == numerGrupy;
        });

        if (itGrupaZ != grupy.end()) {
            // Skopiowanie przedmiotow z istniejacej grupy do nowej grupy
            nowaGrupa.przedmioty = itGrupaZ->przedmioty;

            // Dodawanie nowej grupy do wektora grup
            grupy.push_back(nowaGrupa);

            // Dodawanie studenta do nowej grupy
            Student nowyStudent;
            nowyStudent.imie = imie;
            nowyStudent.nazwisko = nazwisko;

            // Dodawanie pustych ocen do nowego studenta
            for (size_t i = 0; i < nowaGrupa.przedmioty.size(); ++i) {
                nowyStudent.oceny.push_back(vector<int>());
            }

            grupy.back().studenci.push_back(nowyStudent);

            cout << "Dodano nowa grupe o numerze: " << nowaGrupa.numer_grupy << ", studenta " << imie << " " << nazwisko << " oraz przedmioty z grupy " << numerGrupy << endl;

            return true;
        } else {
            cout << "Grupa o numerze " << numerGrupy << " nie istnieje." << endl;
            return false;
        }

    } catch (const std::invalid_argument& e) {
        cerr << "Blad: Numer grupy musi byc liczba." << endl;
        return false;
    } catch (const exception& e) {
        cerr << "Wystapil blad: " << e.what() << endl;
        return false;
    }
}
// Funkcja usuwajaca grupe z listy grup oraz przenoszaca studentow do innych grup
bool usunGrupe(vector<Grupa>& grupy, const string& numerGrupy) 
{
	try {
        int nrGrupy = stoi(numerGrupy);  // Konwersja numeru grupy na liczbe
    auto itGrupa = find_if(grupy.begin(), grupy.end(), [nrGrupy](const Grupa& g) {
        return g.numer_grupy == nrGrupy;
    });

    if (itGrupa != grupy.end()) {
        Grupa grupaDoUsuniecia = *itGrupa;
        grupy.erase(itGrupa);

        cout << "Usunieto grupe " << nrGrupy << endl;

        // Przeniesienie studentow do innych grup
        for (auto& student : grupaDoUsuniecia.studenci) {
            // Sprawdzenie, czy liczba miejsc w innych grupach pozwala na przyjecie studenta
            for (auto& grupa : grupy) {
                if (grupa.numer_grupy != nrGrupy && grupa.studenci.size() <= 20) {
                    grupa.studenci.push_back(student);
                    cout << "Przeniesiono studenta " << student.imie << " " << student.nazwisko << " do grupy " << grupa.numer_grupy << endl;
                    break;
                }
            }
        }

        return true;
    } else {
        cout << "Grupa o numerze " << nrGrupy << " nie istnieje." << endl;
        return false;
    }
    } catch (const std::invalid_argument& e) {
        cerr << "Blad: Numer grupy musi byc liczba." << endl;
        return false;
    } catch (const exception& e) {
        cerr << "Wystapil blad: " << e.what() << endl;
        return false;
    }
}

//Funkcja porownujaca dwa obiekty Student
bool operator==(const Student& s1, const Student& s2)
{
    return s1.imie == s2.imie && s1.nazwisko == s2.nazwisko;
}
// Funkcja podsumowujaca semestr, usuwajaca studentow z grupy na podstawie kryteriow
bool podsumowanieSemestru(vector<Grupa>& grupy) {
    for (auto& grupa : grupy) {
        auto it = grupa.studenci.begin(); // Iterator na poczatek listy studentow w grupie
        while (it != grupa.studenci.end()) { // Iteracja przez studentow w grupie
            auto& student = *it; // Aktualnie rozpatrywany student
            bool usunacStudenta = false; // Flaga okreslajaca, czy usunac studenta z grupy
            
            for (int i = 0; i < student.oceny.size(); ++i) { // Przechodzimy przez oceny z wszystkich przedmiotow studenta
                float sumaOcen = 0.0;
                int iloscOcen = 0;

                for (auto ocena : student.oceny[i]) { // Przechodzimy przez oceny danego przedmiotu
                    sumaOcen += ocena;
                    iloscOcen++;
                }

                if (iloscOcen == 0) { // Jezeli student nie ma ocen z danego przedmiotu, ustawiamy flage na true i przerywamy petle
                    usunacStudenta = true;
                    cout << "Usuwam studenta " << student.imie << " " << student.nazwisko << " z grupy " << grupa.numer_grupy << " z powodu braku ocen z przedmiotu " << grupa.przedmioty[i] << endl;
                    break;
                }

                float sredniaOcen = sumaOcen / iloscOcen;

                // Jesli srednia ocen z danego przedmiotu jest mniejsza niz 3.0, ustawiamy flage na true
                if (sredniaOcen < 3.0) {
                    usunacStudenta = true;
                    cout << "Usuwam studenta " << student.imie << " " << student.nazwisko << " z grupy " << grupa.numer_grupy << " z powodu niskiej sredniej ocen z przedmiotu " << grupa.przedmioty[i] << endl;
                    break;
                }
            }

            // Jesli flaga usunacStudenta jest ustawiona na true, usuwamy studenta z grupy i przesuwamy iterator na nastepnego studenta
            if (usunacStudenta) {
                it = grupa.studenci.erase(it);
            } else {
                ++it; // Przesuwamy iterator na nastepnego studenta w grupie
            }
        }
    }

    return true;
}
// Funkcja wyrownujaca liczbe grup w zaleznosci od liczby studentow
bool wyrownajLiczbeGrup(vector<Grupa>& grupy) {
    // Obliczamy sumaryczna liczbe studentow
    int liczbaStudentow = 0;
    for (const auto& grupa : grupy) {
        liczbaStudentow += grupa.studenci.size();
    }

    // Obliczamy maksymalna liczbe grup
    int maxGrupy = ceil(static_cast<float>(liczbaStudentow) / 20.0f);

    // Jezeli liczba grup jest rowna maksymalnej, to nie ma potrzeby nic zmieniac
    if (grupy.size() == maxGrupy) {
        cout << "Liczba grup jest juz rowna maksymalnej liczbie." << endl;
        return false;
    }

    // Jezeli liczba grup jest wieksza od maksymalnej, to usuwamy nadmiar grup
    if (grupy.size() > maxGrupy) {
        // Przenosimy studentow z nadmiarowych grup do innych grup
        auto itGrupa = grupy.begin() + maxGrupy;
        for (; itGrupa != grupy.end(); ++itGrupa) {
            grupy.front().studenci.insert(grupy.front().studenci.end(), itGrupa->studenci.begin(), itGrupa->studenci.end());
        }

        // Usuwamy nadmiarowe grupy
        grupy.erase(grupy.begin() + maxGrupy, grupy.end());
    }

    // Jezeli liczba grup jest mniejsza od maksymalnej, to dodajemy brakujace grupy
    if (grupy.size() < maxGrupy) {
        // Obliczamy ile nowych grup musimy dodac
        int brakujaceGrupy = maxGrupy - grupy.size();

        // Przenosimy studentow z grup do nowych grup lub tworzymy nowa grupe, jesli wszystkie grupy sa pelne
        for (int i = 0; i < brakujaceGrupy; ++i) {
            // Szukamy pelnej grupy, z ktorej mozemy przeniesc studentow
            auto itGrupa = find_if(grupy.begin(), grupy.end(), [](const Grupa& grupa) {
                return grupa.studenci.size() < 20;
            });

            // Jezeli nie znaleziono grupy z wolnymi miejscami, tworzymy nowa grupe
            if (itGrupa == grupy.end()) {
                Grupa nowaGrupa;
                grupy.push_back(nowaGrupa);
                itGrupa = grupy.end() - 1;
            }

            // Przenosimy studentow do nowej grupy
            itGrupa->studenci.insert(itGrupa->studenci.end(), itGrupa->studenci.begin(), itGrupa->studenci.end());
            itGrupa->studenci.clear(); // Usuwamy studentow z pierwotnej grupy
        }
    }

    cout << "Liczba grup zostala wyrownana." << endl;
    return true;
}
// Funkcja zapisujaca zmiany w grupach do pliku
bool zapis(vector<Grupa>& grupy, string nazwaPliku) {
    ofstream plik(nazwaPliku);
    if (!plik) {
        cout << "Blad podczas otwierania pliku do zapisu." << endl;
        return false;
    }

    // Zapisanie danych do pliku
    for (const auto& grupa : grupy) {
        plik << "Grupa " << grupa.numer_grupy << endl;
        for (const auto& przedmiot : grupa.przedmioty) {
            plik << przedmiot << " ";
        }
        plik << endl;

        for (const auto& student : grupa.studenci) {
            plik << student.imie << " " << student.nazwisko << endl;
            for (const auto& ocenyPrzedmiotu : student.oceny) {
                for (const auto& ocena : ocenyPrzedmiotu) {
                    plik << ocena << " ";
                }
                plik << endl;
            }
        }
        plik << endl; // Nowa linia oddzielajaca kolejne grupy
    }

    plik.close();
    return true;
}


int main(int argc, char* argv[])
{
    vector<Grupa>grupy;//Wektor grup
    vector<Student>studenci;//Wektor studentow
    // Odczyt danych z pliku i zapisanie ich do wektorow grup i studentow
    if(odczyt(argc, argv, grupy) == 1)
    {
    string temp = "";
    string imie = "", nazwisko = "", przedmiot = "";
    int nrGrupy;
    int nrGrupyZ;
    int nrGrupyDo;
    int maxGrupy = 5;
    string numerGrupyZ = "";
    string numerGrupy = "";
    float ocena;
    string nowaOcenaStr = "";
    string staraOcenaStr = "";
    string ocenka = "";
    string nazwaPliku = "";

    while (temp != "q")
    {
        cout << "WYBIERZ JEDNA Z OPCJI: "<< endl;
        cout << "Wcisnij d aby dodac studenta "<< endl;
        cout << "Wcisnij u aby usunac studenta "<< endl;
        cout << "Wcisnij c aby wyswietlic liste studentow "<< endl;
        cout << "Wcisnij g aby wyswietlic raport grupy "<< endl;
        cout << "Wcisnij s aby wyswietlic raport studenta "<< endl;
        cout << "Wcisnij p aby wyswietlic raport przedmiotu "<< endl;
        cout << "Wcisnij o aby dodac ocene "<< endl;
        cout << "Wcisnij k aby usunac ocene "<< endl;
        cout << "Wcisnij e aby edytowac ocene "<< endl;
        cout << "Wcisnij r aby przeniesc studenta"<< endl;
        cout << "Wcisnij j aby dodac nowa grupe" << endl;
        cout << "Wcisnij z aby usunac grupe" << endl;
        cout << "Wcisnij n aby podsumowac semestr" << endl;
        cout << "Wcisnij w aby wyrownac grupy" << endl;
        cout << "Wcisnij q aby wyjsc i zapisac zmiany "<< endl;
        
        cin >> temp;
        if (temp == "d")
        {
            cout << "Podaj imie i nazwisko studenta: ";
            cin >> imie >> nazwisko;
            cout << "Podaj numer grupy: ";
            cin >> numerGrupy;
            dodajStudenta(grupy, imie, nazwisko, numerGrupy);
        }
        else if (temp == "u")
        {
            cout << "Podaj imie i nazwisko studenta: ";
            cin >> imie >> nazwisko;
            usunStudenta(grupy, imie, nazwisko);
        }
        else if (temp == "c")
        {
            wyswietl(grupy);
    	}
    	else if(temp == "g")
    	{
    		cout << "Podaj numer grupy" << endl;
    		cin >> numerGrupy;
    		cout << "Raport grupy zostal wykonany" << endl;
    		raportGrup(grupy, numerGrupy);	
		}
		else if(temp == "s")
		{
			cout << "Podaj imie i nazwisko studenta" << endl;
			cin >> imie >> nazwisko;
			raportStudent(grupy, studenci, imie, nazwisko);
		}
		else if(temp == "p")
		{
			cout << "Podaj nazwe przedmiotu" << endl;
			cin >> przedmiot;
			raportPrzedmiot(grupy, przedmiot);
		}
		else if (temp == "o") {
            cout << "Podaj imie i nazwisko studenta: ";
            cin >> imie >> nazwisko;
            cout << "Podaj przedmiot: ";
            cin >> przedmiot;
            cout << "Podaj ocene: ";
            cin >> ocenka;
            dodajOcene(grupy, imie, nazwisko, przedmiot, ocenka);
        }
        else if (temp == "k")
        {
        	cout << "Podaj imie i nazwisko studenta: ";
            cin >> imie >> nazwisko;
            cout << "Podaj przedmiot: ";
            cin >> przedmiot;
            cout << "Podaj ocene: ";
            cin >> ocenka;	
            usunOcene(grupy, imie, nazwisko, przedmiot, ocenka);
		}
		else if (temp == "e")
		{
			cout << "Podaj imie i nazwisko studenta: ";
            cin >> imie >> nazwisko;
            cout << "Podaj przedmiot: ";
            cin >> przedmiot;
            cout << "Podaj ocene ktora chcesz edytowac: ";
            cin >> staraOcenaStr;
			cout << "Podaj ocene na ktora chcesz zmienic ta stara: ";
			cin >> nowaOcenaStr;	
			edytujOcene( grupy, imie, nazwisko, przedmiot, staraOcenaStr, nowaOcenaStr);
		}
		else if (temp == "r")
		{
			cout << "Podaj nr grupy z ktorej chcesz przeniesc studenta: ";
			cin >> nrGrupyZ;
			cout << "Podaj imie i nazwisko studenta: ";
			cin >> imie >> nazwisko;
			cout << "Podaj numer grupy do ktorej chcesz przeniesc studenta: ";
			cin >> nrGrupyDo;
			przeniesStudenta(grupy, nrGrupyZ, nrGrupyDo, imie, nazwisko);
		} 
		else if (temp == "j")
		{
			cout << "Podaj imie i nazwisko studenta ktory bedzie znajdowal sie w tej grupie: ";
			cin >> imie >> nazwisko;
			cout << "Podaj numer grupy z jakiej beda przedmioty: ";
			cin >> numerGrupyZ;
			dodajGrupe(grupy, imie, nazwisko, numerGrupyZ);
		}
		else if (temp == "z")
		{
			cout << "Podaj numer grupy ktora chcesz usunac" << endl;
			cin >> numerGrupy;
			usunGrupe(grupy, numerGrupy);
		}
		else if (temp == "n")
		{
			podsumowanieSemestru(grupy);
		}
		else if(temp == "w")
		{
			wyrownajLiczbeGrup(grupy);	
		}
		else if(temp == "q")
		{
			cout << "Wpisz nazwe pliku" << endl;
			cin >> nazwaPliku;
			zapis(grupy, nazwaPliku);
		}
    }
}
	else
	{
		return 0;
	}
}

