
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;


class Ingredient {
private:
	string name;
	double quantity;
	double pricePerKg;
public:
	Ingredient(string n = "", double q = 0, double p = 0) :name(n), quantity(q), pricePerKg(p) {}
	string getName() const { return name; }
	double getQuantity() const { return quantity; }
	double getPrice() const { return pricePerKg; }
	void increase(double q) { quantity += q; }
	bool decrease(double q) { if (quantity >= q) { quantity -= q; return true; } return false; }
	void show() const { cout << "Ingredient: " << name << " | Quantity: " << quantity << " | Price/kg: " << pricePerKg << "\n"; }
	string toFileString() const { return name + " " + to_string(quantity) + " " + to_string(pricePerKg); }
};


class Dish {
private:
	string name;
	double price;
	vector<pair<string, double>> ingredients;
public:
	Dish(string n = "", double p = 0) :name(n), price(p) {}
	string getName() const { return name; }
	double getPrice() const { return price; }
	void addIngredient(string n, double q) { ingredients.push_back({ n,q }); }
	vector<pair<string, double>> getIngredients() const { return ingredients; }
	void show() const {
		cout << "Dish: " << name << " (" << price << " AZN)\nIngredients:\n";
		for (auto& i : ingredients) cout << "  " << i.first << " - " << i.second << " kg\n";
	}
	string toFileString() const {
		string s = name + " " + to_string(price);
		for (auto& i : ingredients) s += " " + i.first + ":" + to_string(i.second);
		return s;
	}
};


class User {
private:
	string username;
	string password;
	vector<string> history;
public:
	User(string u = " ", string p = " ") :username(u), password(p) {}
	string getUsername() const { return username; }
	void addHistory(string h) { history.push_back(h); }
	void saveHistory() {
		ofstream f("user_history.txt", ios::app);
		for (auto& h : history) f << username << ": " << h << "\n";
	}
	void showHistory() {
		cout << "\n-- " << username << " order history --\n";
		ifstream f("user_history.txt"); string line;
		while (getline(f, line)) if (line.find(username + ":") != string::npos) cout << line << "\n";
	}
};


struct CartItem {
	Dish dish;
	vector<pair<string, double>> customIngredients;
};


class Restaurant {
private:
	vector<Ingredient> sklad;
	vector<Dish> menu;
	double budget;
public:
	vector<Dish>& getMenu() { return menu; }
	Restaurant(double b = 1000) :budget(b) { loadIngredients(); loadDishes(); loadBudget(); }

	void saveIngredients() { ofstream f("ingredients.txt"); for (auto& i : sklad) f << i.toFileString() << "\n"; }
	void loadIngredients() { sklad.clear(); ifstream f("ingredients.txt"); string n; double q, p; while (f >> n >> q >> p) sklad.push_back(Ingredient(n, q, p)); }
	void saveDishes() { ofstream f("menu.txt"); for (auto& d : menu) f << d.toFileString() << "\n"; }
	void loadDishes() {
		menu.clear();
		ifstream f("menu.txt");
		string name;
		double price;
		while (f >> name >> price) {
			Dish d(name, price);
			string iname;
			double qty;
			while (f >> iname >> qty) {
				if (isalpha(iname[0]) && f.peek() == '\n') break;
				d.addIngredient(iname, qty);
			}
			menu.push_back(d);
			f.ignore(10000, '\n');
		}
	}
	void saveBudget() { ofstream f("budget.txt"); f << budget; }
	void loadBudget() { ifstream f("budget.txt"); f >> budget; }

	void addIngredient() {
		string n; double q, p;
		cout << "Ingredient adi: "; cin >> n;
		cout << "Miqdari (kg): "; cin >> q;
		cout << "Qiymet/kg: "; cin >> p;
		if (budget < q * p) { cout << "Budce kifayet deyil!\n"; return; }
		sklad.push_back(Ingredient(n, q, p)); budget -= q * p;
		saveIngredients(); saveBudget(); cout << "Ingredient elave olundu!\n";
	}

	void addDish() {
		string n; double p; int count;
		cin.ignore();
		cout << "Yemek adi: "; getline(cin, n);
		cout << "Qiymet: "; cin >> p;
		Dish d(n, p);
		cout << "Nece ingredient? "; cin >> count;
		for (int i = 0; i < count; i++) {
			string iname; double qty;
			cout << "Ingredient adi: "; cin >> iname;
			cout << "Miqdari: "; cin >> qty;
			d.addIngredient(iname, qty);
		}
		menu.push_back(d);
		saveDishes();
		cout << "Yemek elave olundu!\n";
	}

	void showMenu() { for (auto& d : menu) d.show(); }
	void showSklad() { for (auto& i : sklad) i.show(); }
	void showBudget() { cout << "Budce: " << budget << " AZN\n"; }

	bool checkAndDeductIngredients(vector<pair<string, double>>& ingredients) {
		for (auto& ing : ingredients) {
			bool found = false;
			for (auto& s : sklad) {
				if (s.getName() == ing.first && s.getQuantity() >= ing.second) {
					found = true;
					break;
				}
			}
			if (!found) { cout << "Ingredient kifayet deyil: " << ing.first << "\n"; return false; }
		}
		for (auto& ing : ingredients) {
			for (auto& s : sklad) {
				if (s.getName() == ing.first) s.decrease(ing.second);
			}
		}
		return true;
	}

	void checkout(User& u, vector<CartItem>& cart) {
		double total = 0;
		for (auto& item : cart) {
			if (!checkAndDeductIngredients(item.customIngredients)) {
				cout << "Sifaris tamamile ala bilinmedi!\n"; return;
			}
			total += item.dish.getPrice();
			u.addHistory(item.dish.getName() + " sifaris edildi (" + to_string(item.dish.getPrice()) + " AZN)");
		}
		budget += total;
		saveBudget(); saveIngredients(); u.saveHistory();
		cart.clear();
		cout << "Sifaris ugurla tamamlandi! Total: " << total << " AZN\n";
	}
};


bool registerUser() {
	string userr, pass;
	cout << "Yeni username daxil edin: "; cin >> userr;
	cout << "Yeni password daxil edin: "; cin >> pass;
	ifstream f("users.txt"); string name, pass;
	while (f >> name >> pass)
		if (name == userr) { cout << "Username artiq movcuddur!\n"; return false; }
	f.close();
	ofstream f2("users.txt", ios::app); f2 << userr << " " << pass << "\n"; f2.close();
	cout << "Qeydiyyat ugurla bas tutdu!\n"; return true;
}

bool loginUser(User& u) {
	string uName, uPass;
	cout << "Username: "; cin >> uName;
	cout << "Password: "; cin >> uPass;
	ifstream f("users.txt"); string name, pass;
	while (f >> name >> pass)
		if (name == uName && pass == uPass) { u = User(uName, uPass); return true; }
	cout << "Sehv username veya password!\n"; return false;
}


int main() {
	Restaurant r(2000);
	User currentUser;
	vector<CartItem> cart;
	int choice;

	while (true) {
		cout << "\n==== ESAS MENYU ====\n1.Admin\n2.User\n0.Cixis\nSeciminizi daxil edin: ";
		cin >> choice;
		if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Xeta: Reqem daxil edin!\n"; continue; }

		if (choice == 0) break;

		if (choice == 1) {
			int a;
			while (true) {
				cout << "\n--- ADMIN PANEL ---\n1.Menu goster\n2.Sklad goster\n3.Yeni ingredient elave et\n4.Yeni yemek elave et\n5.Budce goster\n0.Geri\nSeciminizi daxil edin: ";
				cin >> a;
				if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Xeta: Reqem daxil edin!\n"; continue; }

				if (a == 0) break;
				else if (a == 1) r.showMenu();
				else if (a == 2) r.showSklad();
				else if (a == 3) r.addIngredient();
				else if (a == 4) r.addDish();
				else if (a == 5) r.showBudget();
				else cout << "Sehv secim!\n";
			}
		}
		else if (choice == 2) {
			int uChoice;
			cout << "\n1.Login\n2.Qeydiyyat\nSeciminizi daxil edin: ";
			cin >> uChoice;
			if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Xeta: Reqem daxil edin!\n"; continue; }

			if (uChoice == 1) {
				if (loginUser(currentUser)) {
					int op;
					while (true) {
						cout << "\n--- USER PANEL ---\n1.Menu goster\n2.Yemek sifaris et\n3.Sebete bax\n4.Sifaris tamamla\n5.Tarixi goster\n0.Geri\nSeciminizi daxil edin: ";
						cin >> op;
						if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Xeta: Reqem daxil edin!\n"; continue; }

						if (op == 0) break;
						else if (op == 1) r.showMenu();
						else if (op == 2) {
							string dishName; cout << "Sifaris etmek istediyiniz yemek: "; cin >> dishName;
							for (auto& d : r.getMenu()) {
								if (d.getName() == dishName) {
									CartItem ci; ci.dish = d; ci.customIngredients = d.getIngredients();
									char ch; cout << "Ingredientleri deyismek isteyirsinizmi? (y/n): "; cin >> ch;
									if (ch == 'y' || ch == 'Y') {
										for (auto& ing : ci.customIngredients) {
											double newQty; cout << "Yeni miqdari " << ing.first << ": "; cin >> newQty; ing.second = newQty;
										}
									}
									cart.push_back(ci);
									cout << "Yemek sebete elave olundu!\n";
									break;
								}
							}
						}
						else if (op == 3) {
							cout << "\n--- Sebet ---\n";
							for (int i = 0; i < cart.size(); i++) {
								cout << i + 1 << ". " << cart[i].dish.getName() << " (" << cart[i].dish.getPrice() << " AZN)\n";
								cout << "Ingredients:\n";
								for (auto& ing : cart[i].customIngredients) cout << "  " << ing.first << " - " << ing.second << " kg\n";
							}
							int remove;
							cout << "Yemeyi sebetten silmek isteyirsinizmi? \n0 = hec biri:\n1 = silmek:\nSeciminizi Daxil Edin: "; cin >> remove;
							if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Xeta: Reqem daxil edin!\n"; continue; }
							if (remove > 0 && remove <= cart.size()) { cart.erase(cart.begin() + remove - 1); cout << "Silindi.\n"; }
						}
						else if (op == 4) {
							r.checkout(currentUser, cart);
						}
						else if (op == 5) currentUser.showHistory();
						else cout << "Sehv secim!\n";
					}
				}
			}
			else if (uChoice == 2) registerUser();
			else cout << "Sehv secim!\n";
		}
		else cout << "Sehv secim!\n";
	}

	cout << "Proqram baglandi, fayllar yadda saxlandi.\n";
	return 0;
}
