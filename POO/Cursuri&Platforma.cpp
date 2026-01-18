#include <iostream>
#include <map>
#include <vector>
#include <fstream>

using namespace std;

class Curs {
protected:
	int id;
	static int generatorID;
	string titlu;
	string instructor;
	int durataTotala;
	map<int, int> progresStudenti;

public:
	virtual string getTipCurs() = 0;
	virtual double getPretFinal() {
		return 0;
	}

	Curs() :id(generatorID++) {
		this->titlu = "default";
		this->instructor = "default";
		this->durataTotala = 0;
	}

	Curs(string _titlu, string _instructor, int _durataTotala) :id(generatorID++) {
		this->titlu = _titlu;
		this->instructor = _instructor;
		this->durataTotala = _durataTotala;
	}
	int getID() {
		return this->id;
	}
	virtual ~Curs() {}

	friend ostream& operator<<(ostream& out, const Curs& c) {
		out << c.id <<endl<<c.titlu << endl << c.instructor << endl << c.durataTotala << endl;
		return out;
	}
	friend class Platforma;
};
int Curs::generatorID = 0;

class CursGratuit :public Curs {
	string categorie;
public:
	CursGratuit() : Curs(), categorie("default") {}
	CursGratuit(string _titlu, string _instructor, int _durataTotala, string _cat) : Curs(_titlu, _instructor, _durataTotala) {
		this->categorie = _cat;
	}
	string getTipCurs() override {
		return "gratuit";
	}
	double getPretFinal() override {
		return 0;
	}
	bool estePopular() {
		if (progresStudenti.size() > 5)
			return true;
		else return false;
	}
	friend ostream& operator<<(ostream& out, const CursGratuit& c) {
		out << (Curs&)c;
		out << c.categorie<<endl;
		return out;
	}
};

class CursPremium : public Curs {
	double pret;
	int nivelDificultate;
public:
	CursPremium() : Curs(), pret(0), nivelDificultate(1) {}
	string getTipCurs() override {
		return "premium";
	}
	CursPremium(string _titlu, string _instructor, int _durataTotala, double _pret, int nivDif) : Curs(_titlu, _instructor, _durataTotala) {
		this->pret = _pret;
		this->nivelDificultate = nivDif;
	}
	double getPretFinal() override {
		return pret;
	}
	friend ostream& operator<<(ostream& out, const CursPremium& c) {
		out << (Curs&)c;
		out << c.pret<< endl;
		out << c.nivelDificultate<<endl;
		return out;
	}
};

class CursCertificat : public Curs {
	int notaMinima;
	double pretCertificat;
	double pret;
public:
	CursCertificat() : Curs(), notaMinima(5), pretCertificat(0), pret(0) {}
	string getTipCurs() override {
		return "certificat";
	}
	CursCertificat(string _titlu, string _instructor, int _durataTotala, int _notaMinima, double _pretCert, double _pret) :Curs(_titlu, _instructor, _durataTotala) {
		this->notaMinima = _notaMinima;
		this->pretCertificat = _pretCert;
		this->pret = _pret;
	}
	double getPretFinal() override {
		if (this->durataTotala > 30)
			return 0.8 * (this->pretCertificat + this->pret);
		else
			return (this->pretCertificat + this->pret);
	}
	friend ostream& operator<<(ostream& out, const CursCertificat& c) {
		out << (Curs&)c;
		out << c.pret << endl;
		out << c.pretCertificat << endl;
		out << c.notaMinima << endl;
		return out;
	}
};

class Platforma {
	vector<Curs*> cursuri;
	map<string, int> inscrieriInstructori;
public:
	Platforma() {
		this->cursuri = {};
		this->inscrieriInstructori = {};
	}
	
	Platforma& operator+ (Curs* c) {
		for(auto curs:this->cursuri)
			if(c->getID()==curs->getID())
				return *this;
		this->cursuri.push_back(c);
		return *this;
	}

	void inscrie(int idStudent, int idCurs) {
		bool found = false;
		for (auto curs: this->cursuri)
			if(idCurs==curs->getID()) {
				curs->progresStudenti[idStudent] = 0;
				inscrieriInstructori[curs->instructor]++;
				found = true;
			}
		if(found==false) cout<<"Cursul cu id-ul "<<idCurs<<" nu exista!"<<endl;
	}

	void actualizeazaProgres(int idCurs, int idStudent, int oreVizionate) {
		for (auto curs: this->cursuri)
			if (idCurs == curs->getID()) {
				if ((curs->progresStudenti).find(idStudent) != (curs->progresStudenti).end())
					curs->progresStudenti[idStudent] += oreVizionate;
				else cout << "Studentul cu id-ul " << idStudent << " nu este inscris la cursul cu id-ul " << idCurs << "!" << endl;
			}
	}

	map<int, double> genereazaRaportFinalizare() {
		map<int, double> cursuriProbl;
		for (auto curs : cursuri) {
			if (curs->progresStudenti.empty()) {
				continue;
			}
			int studViz = 0;
			for (auto progres : curs->progresStudenti)
				if (progres.second < 0.4 * curs->durataTotala)
					studViz++;
			if (studViz > 0.5 * curs->progresStudenti.size())
				cursuriProbl[curs->getID()] = (double)studViz / curs->progresStudenti.size() * 100;
		}
		return cursuriProbl;
	}
	friend ofstream& operator<< (ofstream& out, const Platforma& p) {
		for (auto c : p.cursuri) {
			out << *c;
		}
		return out;
	}
	friend ostream& operator<< (ostream& out, const Platforma& p) {
		for(auto c: p.cursuri) {
			out << *c;
		}
		return out;
	}
};

int main() {

	CursGratuit cg("Introducere C++", "Ion Popescu", 10, "Programare");
	CursPremium cp("Java Avansat", "Ana Ionescu", 100, 500, 5);
	CursCertificat cc("Baze de date SQL", "George Marin", 50, 5, 100, 200);

	Platforma p;
	p + &cg;
	p + &cp;
	p + &cc;

	p + &cg;

	cout << "--- Catalog Cursuri Initial ---" << endl;
	cout << p << endl;

	int idCg = cg.getID();
	int idCp = cp.getID();
	int idCc = cc.getID();

	cout << "\n--- Testare Inscrieri ---" << endl;
	p.inscrie(101, idCg); 
	p.inscrie(102, idCg); 
	p.inscrie(103, idCg); 

	p.inscrie(201, idCp); 
	p.inscrie(101, 999);  


	cout << "\n--- Actualizare Progres ---" << endl;

	p.actualizeazaProgres(idCg, 101, 1);

	p.actualizeazaProgres(idCg, 102, 2);

	p.actualizeazaProgres(idCg, 103, 10);

	p.actualizeazaProgres(idCp, 201, 60);

	p.actualizeazaProgres(idCg, 999, 5);

	map<int, double> raport = p.genereazaRaportFinalizare();

	cout << "\n--- Raport Cursuri Problematice ---" << endl;
	if (raport.empty()) {
		cout << "Toate cursurile merg bine!" << endl;
	}
	else {
		for (auto elem : raport) {
			cout << "Curs ID: " << elem.first << " | Rata Abandon: " << elem.second << "%" << endl;
		}
	}

	ofstream write("platformaCursuri.txt");
	write << p;
	write.close();
}
