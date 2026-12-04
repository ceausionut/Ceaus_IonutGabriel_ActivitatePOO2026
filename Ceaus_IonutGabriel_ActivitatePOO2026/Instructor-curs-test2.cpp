#include <iostream>
#include <string>
#include <fstream>
#include <exception>

using namespace std;

class ExceptieCurs : public exception
{
public:
	ExceptieCurs(const char* mesaj) : exception(mesaj) {}
};

class Instructor {
private:
	string nume;
	string specializare;

public:
	Instructor(string nume = "N/A", string specializare = "General")
		: nume(nume), specializare(specializare) {
	}

	string getNume() const
	{
		return this->nume;
	}

	string getSpecializare() const
	{
		return this->specializare;
	}

	void setNume(string nume)
	{
		this->nume = nume;
	}

	void setSpecializare(string specializare)
	{
		this->specializare = specializare;
	}
};

class Curs {
protected:
	const int cod;
	string titlu;
	float pret;
public:
	static const float PRET_MINIM;
	Curs() : cod(0), titlu("Introducere C++"), pret(100) {}

	Curs(int codC, string titluC, float pretC) : cod(codC), titlu(titluC), pret(pretC) {
		if (pret < PRET_MINIM) {
			throw ExceptieCurs("Pretul cursului este prea mic!");
		}
	}

	virtual void afisare() {
		cout << endl << "Cod: " << this->cod;
		cout << endl << "Titlu: " << this->titlu;
		cout << endl << "Pret: " << this->pret;
	}

	~Curs() {}

	virtual float getDurataOre() = 0;
};

const float Curs::PRET_MINIM = 10;

class CursVideo : public Curs {
private:
	float durataOre;
	Instructor instructor;

public:
	CursVideo() : Curs(), durataOre(12.5f), instructor() {}

	CursVideo(int cod, string titlu, float pret, float durataOre, string numeInstructor, string specializareInstructor)
		: Curs(cod, titlu, pret), durataOre(durataOre), instructor(numeInstructor, specializareInstructor) {
	}

	void afisare() override {
		this->Curs::afisare();
		cout << endl << "Durata (ore): " << this->durataOre;
		cout << endl << "Nume instructor: " << this->instructor.getNume();
		cout << endl << "Specializare instructor: " << this->instructor.getSpecializare();
	}

	float getDurataOre() {
		return this->durataOre;
	}

	CursVideo& operator=(const CursVideo& altul)
	{
		if (this != &altul)
		{
			this->titlu = altul.titlu;
			this->pret = altul.pret;
			this->durataOre = altul.durataOre;
			this->instructor.setNume(altul.instructor.getNume());
			this->instructor.setSpecializare(altul.instructor.getSpecializare());
		}
		return *this;
	}

	friend ofstream& operator<<(ofstream& fout, const CursVideo& cv)
	{
		fout << cv.cod << " " << cv.titlu << " " << cv.pret
			<< " " << cv.durataOre << " " << cv.instructor.getNume()
			<< " " << cv.instructor.getSpecializare() << endl;

		return fout;
	}

	friend ifstream& operator>>(ifstream& fin, CursVideo& cv)
	{
		int cod;
		string titlu;
		float pret;
		float durataOre;
		string numeInstructor;
		string specializareInstructor;

		if (fin >> cod >> titlu >> pret >> durataOre >> numeInstructor >> specializareInstructor)
		{
			CursVideo copieCursVideo(cod, titlu, pret, durataOre, numeInstructor, specializareInstructor);
			cv = copieCursVideo;
		}
		return fin;
	}
};

template<typename T, typename Q>
class CalculatorInterface {
public:
	virtual T adunare(T a, Q b) = 0;
	virtual T scadere(T a, T b) = 0;
	virtual T inmultire(T a, T b) = 0;
	virtual T impartire(T a, T b) = 0;
};

template<typename T, typename Q>
class CalculatorOperatii : public CalculatorInterface<T, Q> {
public:
	T adunare(T a, Q b) {
		return a + b;
	}

	T scadere(T a, T b) {
		return a - b;
	}

	T inmultire(T a, T b) {
		return a * b;
	}

	T impartire(T a, T b) {
		if (b != 0) {
			return a / b;
		}
		throw ExceptieCurs("Nu putem avea impartire la 0!");
	}
};

int main() {
	CursVideo c1(1, "POO_Avansat", 250, 18.5f, "Popescu_Ion", "CPP");
	CursVideo c2(2, "Baze_Date", 200, 14.0f, "Ionescu_Ana", "SQL");
	CursVideo c3(3, "Structuri_Date", 180, 16.0f, "Marin_Dan", "Algoritmi");

	ofstream fout("cursuri.txt");
	if (!fout.is_open())
	{
		throw ExceptieCurs("Nu s-a putut deschide fisierul pentru scriere.");
	}
	fout << c1 << c2 << c3;
	fout.close();

	ifstream fin("cursuri.txt");
	if (!fin.is_open()) {
		throw ExceptieCurs("Nu s-a putut deschide fisierul pentru citire.");
	}

	CursVideo cursCitit;
	cout << endl << endl << "Citite din fisier:";
	while (fin >> cursCitit) {
		cursCitit.afisare();
		cout << endl;
	}
	fin.close();

	CalculatorInterface<int, int>* calcInt = new CalculatorOperatii<int, int>();
	cout << endl << calcInt->adunare(4, 6);
	delete calcInt;

	CalculatorInterface<double, double>* calcDouble = new CalculatorOperatii<double, double>();
	cout << endl << calcDouble->inmultire(2.50, 3.00);
	delete calcDouble;

	CalculatorInterface<double, int>* calcDoubleInt = new CalculatorOperatii<double, int>();
	cout << endl << calcDoubleInt->adunare(4.75, 3);
	delete calcDoubleInt;

	return 0;
}